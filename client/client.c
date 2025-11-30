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

#include "src/transaction.h"

#define MAX_LINE 256

int main(int argc, char * argv[]){
	struct hostent *hp;
	struct sockaddr_in sin;
	char *host;
	char buf[MAX_LINE];
	int connectionSocket;
	int len;
    int port;

    //check if proper command line arguments were passed
	if (argc==3) {
		host = argv[1];
        port = atoi(argv[2]);

        //check if port number passed is valid
        if(port < 2000 || port>9000){
            printf("Error: provide a port number between 2000-9000 as the second command line argument\n");
            exit(1);
        }
	}
	else {
		fprintf(stderr, "Please provide only two command line arguments [hostname/IPv4 Address] [port number]\n");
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
		perror("simplex-talk: socket");
		exit(1);
	}

	if (connect(connectionSocket, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
		perror("simplex-talk: connect");
		close(connectionSocket);
		exit(1);
	}

    //create transaction variable
    Transaction txn;

	//main loop: get and send lines of text
    while (1){

        //Get transaction data from user
        printf("Enter card number (or 'quit' to exit): ");
        if(!fgets(buf, sizeof(buf), stdin)){
            break;
        }

        //user wants to quit
        if(strncmp(buf, "quit", 4) == 0){
            break;
        }

        buf[strcspn(buf, "\n")] = '\0';

        //store card number
        strncpy(txn.card_number, buf, CARD_LENGTH);
        txn.card_number[CARD_LENGTH - 1] = '\0';

        //store transaction amount
        printf("Enter amount: ");
        if(!fgets(buf, sizeof(buf), stdin)){
            break;
        }
        txn.amount = atof(buf);

        //store merchant name for transaction
        printf("Enter merchant: ");
        if(!fgets(buf, sizeof(buf), stdin)){
            break;
        }
        buf[strcspn(buf, "\n")] = '\0';
        strncpy(txn.merchant_name, buf, MERCHANT_LEN);
        txn.merchant_name[MERCHANT_LEN - 1] = '\0';

        //send the transaction struct to the server
        ssize_t b_toSend = sizeof(Transaction);
        if (send(connectionSocket, &txn, b_toSend, 0) < 0) {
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
}