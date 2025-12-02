#ifndef SUSPICIOUS_HANDLER_LOGIC_HEADER
#define SUSPICIOUS_HANDLER_LOGIC_HEADER

#include <time.h>
#include "transaction.h"

#define CARD_STOLEN_FLAG 400
#define HIGH_FREQUENCY_FLAG 401
#define HIGH_AMOUNT_FLAG 402
#define HIGH_CONNECTION_COUNT_FLAG 403
#define TRANSACTION_OK 200
#define TRANSACTION_BLOCKED 500

#define CARD_STOLEN_TIME_LIMIT_S 5
#define HIGH_FREQUENCY_TXN_LIMIT 10
#define HIGH_FREQUENCY_TIME_LIMIT_S 2
#define HIGH_CONNECTION_COUNT_LIMIT 25

#define MAX_ALERT_ATTEMPTS 3


typedef struct HistoryNode {
    time_t timestamp;
    char country_code[4];
    double amount;
    struct HistoryNode *next;
} HistoryNode;

typedef struct CardHistory {
    char card_number[CARD_LENGTH];
    int alert_attempts;
    HistoryNode *head;
    struct CardHistory *next;
} CardHistory;

int is_suspicious(const Transaction *txn, const int numberOfConnections);

void freeHistory();

#endif