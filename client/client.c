#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#include <fcntl.h>
#include <unistd.h>
#include <strings.h>
#include <stdbool.h>
#include <time.h>

#include "src/transaction.h"

#define MAX_LINE 256

//helper function to create a transaction
void complete_transaction(Transaction *txn, const char *card_number, double amount, const char *merchant_name, const char *country){
    
    //fill in card number
    strncpy(txn->card_number, card_number, CARD_LENGTH - 1);
    txn->card_number[CARD_LENGTH-1] = '\0';

    //fill in amount
    txn->amount = amount;

    //fill in merchant_name
    strncpy(txn->merchant_name, merchant_name, MERCHANT_LEN-1);
    txn->merchant_name[MERCHANT_LEN-1]='\0';

    //fill in country code
    strncpy(txn->country_code, country, 3);
    txn->country_code[3]='\0';

    //fill in current timestamp
    txn->timestamp = time(NULL);
}

//helper function to create a transaction without filling in the card number
void complete_transaction2(Transaction *txn, double amount, const char *merchant_name, const char *country){
    
    //fill in amount
    txn->amount = amount;

    //fill in merchant_name
    strncpy(txn->merchant_name, merchant_name, MERCHANT_LEN-1);
    txn->merchant_name[MERCHANT_LEN-1]='\0';

    //fill in country code
    strncpy(txn->country_code, country, 3);
    txn->country_code[3]='\0';

    //fill in current timestamp
    txn->timestamp = time(NULL);
}

//helper function to generate a random card number
void generate_random_card_number(char *card_num, size_t length){
    
    //check if buffer is big enough for the card number
    if(length<17){
        printf("Error: buffer is not large enough for card number\n");
    }

    for (int i = 0; i < 16; i++) {
        card_num[i] = '0' + (rand() % 10);
    }

    card_num[16] = '\0';
}

//list of country codes
const char *countries[] = {"USA", "CAN", "GBR", "FRA", "JPN", "AUS"};
const int totalCountries = 6;

//list of merchant names
const char *merchants[] = {"Amazon", "Popeye's", "Netflix", "McDonald's", "Walmart"};
const int totalMerchants = 5;

const char *possibleClientIPs[50] = {
        "192.168.10.11", "192.168.10.12", "192.168.10.13", "192.168.10.14", "192.168.10.15",
        "192.168.10.16", "192.168.10.17", "192.168.10.18", "192.168.10.19", "192.168.10.20",
        "192.168.10.21", "192.168.10.22", "192.168.10.23", "192.168.10.24", "192.168.10.25",
        "192.168.10.26", "192.168.10.27", "192.168.10.28", "192.168.10.29", "192.168.10.30",
        "192.168.10.31", "192.168.10.32", "192.168.10.33", "192.168.10.34", "192.168.10.35",
        "192.168.10.36", "192.168.10.37", "192.168.10.38", "192.168.10.39", "192.168.10.40",
        "192.168.10.41", "192.168.10.42", "192.168.10.43", "192.168.10.44", "192.168.10.45",
        "192.168.10.46", "192.168.10.47", "192.168.10.48", "192.168.10.49", "192.168.10.50",
        "192.168.10.51", "192.168.10.52", "192.168.10.53", "192.168.10.54", "192.168.10.55",
        "192.168.10.56", "192.168.10.57", "192.168.10.58", "192.168.10.59", "192.168.10.60"
};

int main(int argc, char * argv[]){
	struct sockaddr_in sin;
    struct sockaddr_in src;
	char buf[MAX_LINE];
	int connectionSocket;
	int len;
    int port;
    const char *serverIP = "192.168.10.10";
    const char *clientIP = "192.168.10.11";
    bool cardStolen = false;
    bool highFrequency = false;
    bool random = false;
    bool safe = false;
    bool disableRandomIps = false;
    bool localRun = false;

    //seed the random number generator
    srand(time(NULL));

    //check if proper command line arguments were passed
	if (argc == 3 || argc == 4) {
        port = atoi(argv[1]);

        //check if port number passed is valid
        if(port < 2000 || port>9000){
            printf("Error: provide a port number between 2000-9000 as the second command line argument\n");
            exit(1);
        }

        //check if the suspicious action to be taken is valid
        if(strcmp(argv[2], "cardStolen") == 0){
            cardStolen = true;
        }
        else if(strcmp(argv[2], "highFrequency") == 0){
            highFrequency = true;
        }
        else if(strcmp(argv[2], "random") == 0){
            random = true;
        }
        else if(strcmp(argv[2], "safe") == 0){
            safe = true;
        }
        else{
            printf("%s is not a valid input for the third command line argument: [suspicious action]\n", argv[2]);
            printf("Valid inputs are: [cardStolen] or [highFrequency] or [random] or [safe]\n");
            exit(1);
        }

        /**
         * Optional flags (only 1 flag allowed)
         * Disable Random IPs: -disable_random_ip
         * Use when running client/server locally: -local
         */
        if (argc == 4) {
            if (strcmp(argv[3], "-disable_random_ip") == 0) {
                disableRandomIps = true;
            } else if (strcmp(argv[3], "-local") == 0) {
                localRun = true;
            } else {
                printf("%s is not a valid flag\n", argv[3]);
                exit(1);
            }
        }
	}
	else {
		fprintf(stderr, "Incorrect usage: %s [port number] [suspicious action] [-disable_random_ip OR -local]\n", argv[0]);
	    exit(1);
	}

    //set the port number
    int SERVER_PORT = port;

    //main loop: get and send lines of text
    while (1) {
        //active open
        if ((connectionSocket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            perror("Error: socket");
            exit(1);
        }
        
        if (localRun) {
            serverIP = "127.0.0.1";
        } else {
            // Choose static or random IP for client to use
            char cmd[128];
            if (!disableRandomIps) {
                clientIP = possibleClientIPs[rand() % 50];
                
                snprintf(cmd, sizeof(cmd),
                         "ip addr add %s/24 dev eth0 2>/dev/null", clientIP);
                system(cmd);
                
            } else {
                snprintf(cmd, sizeof(cmd), "ip addr add 192.168.10.11/24 dev eth0 2>/dev/null");
                system(cmd);
            }
            
            bzero((char *)&src, sizeof(src));
            src.sin_family = AF_INET;
            src.sin_port = 0;
            if (inet_pton(AF_INET, clientIP, &src.sin_addr) <= 0) {
                perror("Error: Invalid client IP");
                exit(1);
            }
            
            if (bind(connectionSocket, (struct sockaddr *)&src, sizeof(src)) < 0) {
                perror("Error: Bind");
                exit(1);
            }
        }

        //build address data structure 
        bzero((char *)&sin, sizeof(sin));
        sin.sin_family = AF_INET;
        sin.sin_port = htons(SERVER_PORT);

        if (inet_pton(AF_INET, serverIP, &sin.sin_addr) <= 0) {
            perror("Error: Invalid IP");
            exit(1);
        }

        if (connect(connectionSocket, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
            perror("Error: connect");
            close(connectionSocket);
            exit(1);
        }

        //create transaction variable
        Transaction txn;
    
        //need to store across iterations
        static int stolen_index = 0;

        //simulate card stolen transaction by having same card make different purchases in different countries
        if(cardStolen){
            
            //make some random transaction detaails
            const char *card_num = "4444333322221119";
            const char *country_code = countries[stolen_index % totalCountries];
            const char *merchant_name = merchants[stolen_index % totalMerchants];
            int minC = 50000;
            int maxC = 200000;
            int finalC = minC + (rand() % (maxC - minC + 1));
            double amount = finalC/100.0;

            //use helper function to create that transaction
            complete_transaction(&txn, card_num, amount, merchant_name, country_code);

            //update counter
            stolen_index++;

            //simulate "close" transactions
            sleep(1);
        }

        //simulate suspicious transactions from the same card at a high frequency
        if(highFrequency){
            
            //make some random transaction details
            const char *card_num1 = "4444333322221114";
            const char *country_code1 = "CAN";
            const char *merchant_name1 = "QuickMart";
            double amount1 = 2.0 + (rand() % 1000) / 100.0;  //this will give a value between 2.00–11.00

            //use helper function to create that transaction
            complete_transaction(&txn, card_num1, amount1, merchant_name1, country_code1);

            //high frequency: 10 transactions per second (0.1s gap)
            usleep(100000);
        }

        //make safe (unsuspicious) transactions
        if(safe){

            int type = (rand() % 2);

            //safe transaction from a fixed card number
            if(type==0){
                
                //make same safe card number per iteration
                const char *card_num1 = "0000000000000000";

                //make different country code per iteration
                const char *country_code = countries[1 % totalCountries];

                //make different merchant each time
                const char *merchant_name = merchants[stolen_index % totalMerchants];

                //make a random amount each time --> [1,999]
                int minC = 100;
                int maxC = 99900;
                int finalC = minC + (rand() % (maxC - minC + 1));
                double amount = finalC/100.0;

                //use helper function to create that transaction
                complete_transaction(&txn, card_num1, amount, merchant_name, country_code);

                //update counter
                stolen_index++;

                //wait one second before next transaction
                sleep(1);
            }

            //safe transaction from a random card number
            else{
                
                //make different safe card number per iteration
                generate_random_card_number(txn.card_number, CARD_LENGTH);

                //make different country code per iteration
                const char *country_code = countries[stolen_index % totalCountries];

                //make different merchant each time
                const char *merchant_name = merchants[stolen_index % totalMerchants];

                //make a random amount each time --> [1,999]
                int minC = 100;
                int maxC = 99900;
                int finalC = minC + (rand() % (maxC - minC + 1));
                double amount = finalC/100.0;

                //use helper function to create that transaction
                complete_transaction2(&txn, amount, merchant_name, country_code);

                //update counter
                stolen_index++;

                //wait one second before next transaction
                sleep(1);
            }
        }

        //make a purely random transaction each time
        if(random){

            //make random card number
            generate_random_card_number(txn.card_number, CARD_LENGTH);

            //make different country code per iteration
            const char *country_code = countries[stolen_index % totalCountries];

            //make different merchant each time
            const char *merchant_name = merchants[stolen_index % totalMerchants];

            //make a random amount each time --> [500,2000]
            int minC = 50000;
            int maxC = 200000;
            int finalC = minC + (rand() % (maxC - minC + 1));
            double amount = finalC/100.0;

            //use helper function to create that transaction
            complete_transaction2(&txn, amount, merchant_name, country_code);

            //update counter
            stolen_index++;

            //wait one second before next transaction
            sleep(1);

        }

        //send the transaction struct to the server
        ssize_t b_toSend = sizeof(Transaction);
        if (send(connectionSocket, &txn, b_toSend, 0) < 0){
            perror("client: send");
            break;
        }

        //read server's reply
        len = recv(connectionSocket, buf, sizeof(buf) - 1, 0);
        if (len == 0) {
            printf("Server closed connection\n");
            break;
        } else if (len < 0) {
            perror("client: recv");
            break;
        } else {
            buf[len] = '\0';
            printf("Server replied: %s\n", buf);
        }
        
        close(connectionSocket);
    }




    return 0;
    //final update

}