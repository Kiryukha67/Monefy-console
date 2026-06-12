#pragma once
#include "../models/Transaction.h"
#include "../storage/TransactionStorage.h"
#include "../storage/AccountStorage.h"
#include "../storage/CategoryStorage.h"
struct CategoryTotal {
    int categoryId;
    double totalAmount;
};

class TransactionService {
private:
    TransactionStorage transactionStorage;
    AccountStorage accountStorage;
    CategoryStorage categoryStorage;

    int generateNewTransactionId();

public:
    bool addTransaction(double amount, bool isIncome, const char* date, int categoryId, int accountId);
    void getAnalytics(bool isIncome, CategoryTotal* outTotals, int& count, int maxCount);
    
    void getTransactionHistory(Transaction* outList, int& count, int maxCount);
};
