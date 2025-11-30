#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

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
const char *merchants[] = {"Amazon", "Uber", "Netflix", "McDonald's", "Walmart"};
const int totalMerchants = 5;

int main(int argc, char * argv[]){
	struct hostent *hp;
	struct sockaddr_in sin;
	char *host;
	char buf[MAX_LINE];
	int connectionSocket;
	int len;
    int port;
    bool cardStolen = false;
    bool highFrequency = false;
    bool random = false;
    bool safe = false;

    //seed the random number generator
    srand(time(NULL));

    //check if proper command line arguments were passed
	if (argc==4) {
		host = argv[1];
        port = atoi(argv[2]);

        //check if port number passed is valid
        if(port < 2000 || port>9000){
            printf("Error: provide a port number between 2000-9000 as the second command line argument\n");
            exit(1);
        }

        //check if the suspicious action to be taken is valid
        if(strcmp(argv[3], "cardStolen") == 0){
            cardStolen = true;
        }
        else if(strcmp(argv[3], "highFrequency") == 0){
            highFrequency = true;
        }
        else if(strcmp(argv[3], "random") == 0){
            random = true;
        }
        else if(strcmp(argv[3], "safe") == 0){
            safe = true;
        }
        else{
            printf("%s is not a valid input for the third command line argument: [suspicious action]\n", argv[3]);
            printf("Valid inputs are: [cardStolen] or [highFrequency] or [random] or [safe]\n");
            exit(1);
        }
	}
	else {
		fprintf(stderr, "Please provide only three command line arguments [hostname/IPv4 Address] [port number] [suspicious action]\n");
	    exit(1);
	}

    //set the port number
    int SERVER_PORT = port;

	//translate host name into peer's IP address
	hp = gethostbyname(host);
	if (!hp) {
        printf("Error: unknown host: %s\n", host);
		exit(1);
	}

	//build address data structure 
	bzero((char *)&sin, sizeof(sin));
	sin.sin_family = AF_INET;
	bcopy(hp->h_addr, (char *)&sin.sin_addr, hp->h_length);
	sin.sin_port = htons(SERVER_PORT);

	//active open
	if ((connectionSocket = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
		perror("Error: socket");
		exit(1);
	}

	if (connect(connectionSocket, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
		perror("Error: connect");
		close(connectionSocket);
		exit(1);
	}

    //create transaction variable
    Transaction txn;

	//main loop: get and send lines of text
    while (1){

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
                const char *country_code = countries[stolen_index % totalCountries];

                //make different merchant each time
                const char *merchant_name = merchants[stolen_index % totalMerchants];

                //make a random amount each time --> [500,2000]     **CHANGE TO SAFE RANGE**
                int minC = 50000;
                int maxC = 200000;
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

                //make a random amount each time --> [500,2000]     **CHANGE TO SAFE RANGE**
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
        }

        //make a purely random transaction each time
        if(random){

            //make random card number
            generate_random_card_number(txn.card_number, CARD_LENGTH);

            //make different country code per iteration
            const char *country_code = countries[stolen_index % totalCountries];

            //make different merchant each time
            const char *merchant_name = merchants[stolen_index % totalMerchants];

            //make a random amount each time --> [500,2000]     **CHANGE TO SAFE RANGE**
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
    }

    close(connectionSocket);
    return 0;
    //final update

}