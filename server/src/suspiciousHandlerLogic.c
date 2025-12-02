#include "suspiciousHandlerLogic.h"
#include "transaction.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static CardHistory *history = NULL;

CardHistory *getCardHistory(const char *card_number) {
    CardHistory *current = history;
    while (current != NULL) {
        if (strcmp(current->card_number, card_number) == 0) {
            return current;
        }
        current = current-> next;
    }
    CardHistory *newCardHistory = (CardHistory *)malloc(sizeof(CardHistory));
    if( newCardHistory == NULL ) {
        printf("Error allocating memory in getCardHistory\n");
        exit(1);
    }
    strncpy(newCardHistory->card_number, card_number, CARD_LENGTH);
    newCardHistory->alert_attempts = 0;
    newCardHistory->next = history;
    newCardHistory->head = NULL;
    history = newCardHistory;
    return newCardHistory;
}

void freeHistory() {
    CardHistory *current = history;
    while (current != NULL) {
        HistoryNode *txn = current->head;
        while(txn != NULL){
            HistoryNode *nxt = txn->next;
            free(txn);
            txn = nxt;
        }
        CardHistory *nxt = current->next;
        free(current);
        current = nxt;
    }
    history = NULL;
}

int is_suspicious(const Transaction *txn, int numberOfConnections){
    CardHistory *cardHistory = getCardHistory(txn->card_number);
    HistoryNode *node = cardHistory->head;
    int code = 0;

    if (node != NULL){
        if(cardHistory->alert_attempts >= MAX_ALERT_ATTEMPTS){
            code = TRANSACTION_BLOCKED;
        }
        if(code == 0 && strcmp(txn->country_code, node->country_code) != 0 ){
            time_t diff = txn->timestamp - node->timestamp;
            if(diff < CARD_STOLEN_TIME_LIMIT_S && diff> 0){
                code = CARD_STOLEN_FLAG;
                cardHistory->alert_attempts++;
            }
        }
        if( code == 0 ){
            int txnCount = 0;
            int start = txn->timestamp - HIGH_FREQUENCY_TIME_LIMIT_S;
            HistoryNode *cur = node;
            while( cur != NULL && cur->timestamp >= start){
                txnCount++;
                cur = cur->next;
            }
            if (txnCount + 1 >= HIGH_FREQUENCY_TXN_LIMIT){
                code = HIGH_FREQUENCY_FLAG;
                cardHistory->alert_attempts++;
            }
        }
        if(code == 0 && txn->amount > 1000.0) {
            code = HIGH_AMOUNT_FLAG;
            cardHistory->alert_attempts++;
        }
    }

    if (code != TRANSACTION_BLOCKED) {
        HistoryNode *newNode = (HistoryNode *)malloc(sizeof(HistoryNode));
        if (newNode == NULL) {
            printf("Error allocating memory in is_suspicious\n");
            exit(1);
        }
        newNode->timestamp=txn->timestamp;
        strncpy(newNode->country_code, txn->country_code, 4);
        newNode->amount = txn->amount;
        newNode->next = cardHistory->head;
        cardHistory->head = newNode;
    }


    // Attatch HIGH_CONNECTION_COUNT_FLAG in case of high numbers of transactions from the same IP
    if (numberOfConnections > HIGH_CONNECTION_COUNT_LIMIT) {
        code = HIGH_CONNECTION_COUNT_FLAG;
    }

    if(code == 0) {
        code = TRANSACTION_OK;
        cardHistory->alert_attempts = 0;
    }
    return code;
}