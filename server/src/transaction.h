#ifndef TRANSACTION_HEADER
#define TRANSACTION_HEADER

#include <time.h> 

#define CARD_LENGTH   17
#define MERCHANT_LEN   50

typedef struct {
    char card_number[CARD_LENGTH];
    double amount;
    char merchant_name[MERCHANT_LEN];
    time_t timestamp;
    char country_code[4];

} Transaction;

#endif