#ifndef TRANSACTION_HEADER
#define TRANSACTION_HEADER

#define CARD_LENGTH   16
#define MERCHANT_LEN   50

typedef struct {
    char card_number[CARD_LENGTH];
    double amount;
    char merchant_name[MERCHANT_LEN];
} Transaction;

#endif