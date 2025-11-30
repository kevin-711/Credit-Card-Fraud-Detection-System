#include "suspiciousHandlerLogic.h"

//test function for example
int is_suspicious(const Transaction *txn){

    //for example we'll say an amount more than $1000 is suspicious
    if(txn->amount > 1000.0){
        return 1;
    }
    return 0;
}