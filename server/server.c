#include <stdio.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#include <fcntl.h>
#include <unistd.h>
#include <strings.h>
#include <string.h>

#include "src/transaction.h"
#include "src/suspiciousHandlerLogic.h"

#define MAX_PENDING 5
#define MAX_LINE 256

int main(int argc, char * argv[]){
	struct sockaddr_in sin;
	int len;
	int listeningSocket;
    int connectionSocket;
    int port;

    //check if command line argument was given
    if(argc == 1){
        printf("Error: provide a port number between 2000-9000 as the first command line argument\n");
        exit(1);
    }

    //parse the command line argument and validate the port number
    port = atoi(argv[1]);
    if(port<2000 || port>9000){
        printf("Error: provide a port number between 2000-9000 as the first command line argument\n");
        exit(1);
    }

    //set the port number
    int SERVER_PORT = port;

	//build address data structure
	bzero((char *)&sin, sizeof(sin));
	sin.sin_family = AF_INET;
	sin.sin_addr.s_addr = INADDR_ANY;
	sin.sin_port = htons(SERVER_PORT);

	//setup passive open
	if ((listeningSocket = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
		perror("simplex-talk: socket");
		exit(1);
	}

	if ((bind(listeningSocket, (struct sockaddr *)&sin, sizeof(sin))) < 0) {
		perror("simplex-talk: bind");
		exit(1);
	}
	listen(listeningSocket, MAX_PENDING);
    socklen_t addr_len = sizeof(sin);

	//wait for connection, then receive and print text
	while(1) {
		if ((connectionSocket = accept(listeningSocket, (struct sockaddr *)&sin, &addr_len)) < 0) {
			perror("simplex-talk: accept");
			exit(1);
		}
		//recieve the transaction
        Transaction txn;
        while((len = recv(connectionSocket, &txn, sizeof(Transaction), 0)) > 0){

            //incomplete transaction struct received
            if(len < sizeof(Transaction)){
                printf("Warning: received partial transaction (%d bytes)\n", len);
                continue;
            }

            //print transaction contents
            printf("Received transaction:\n");
            printf("  Card: %s\n", txn.card_number);
            printf("  Amount: %.2f\n", txn.amount);
            printf("  Merchant: %s\n", txn.merchant_name);
			printf("  Country: %s\n", txn.country_code);
            printf("\n");

            //call the suspiciousness logic functions
            int sus = is_suspicious(&txn);

            //print to user if transaction wa suspicious or not
            const char *reply;
            if(sus == CARD_STOLEN_FLAG){
                reply = "[FRAUD ALERT]: possible stolen credit card\n";
            } else if (sus == HIGH_AMOUNT_FLAG) {
				reply = "[FRAUD ALERT]: large transaction amount\n";
			} else if (sus == HIGH_FREQUENCY_FLAG) {
				reply = "[FRAUD ALERT]: large transaction frequency\n";
			} else if (sus == TRANSACTION_OK){
                reply = "Transaction OK\n";
            } else if (sus == TRANSACTION_BLOCKED) {
				reply = "[FRAUD ALERT]: Transaction attempt blocked, max attempts reached\n";
			}

            int repLen = strlen(reply) + 1;
            if(send(connectionSocket, reply, repLen, 0) < 0){
                perror("Error: send");
                break;
            }
        }

		freeHistory();
		
		close(connectionSocket);
        
	}
}