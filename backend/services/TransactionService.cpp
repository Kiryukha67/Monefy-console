#include "TransactionService.h"
#include <cstring>

int TransactionService::generateNewTransactionId() {
    Transaction transactions[100];
    int count = 0;
    transactionStorage.getAllTransactions(transactions, count, 100);
    
    int maxId = 0;
    for (int i = 0; i < count; ++i) {
        if (transactions[i].id > maxId) {
            maxId = transactions[i].id;
        }
    }
    return maxId + 1;
}

bool TransactionService::addTransaction(double amount, bool isIncome, const char* date, int categoryId, int accountId) {
    if (amount <= 0) return false;

    Account account;
    if (!accountStorage.getAccountById(accountId, account)) {
        return false;
    }

    Category category;
    if (!categoryStorage.getCategoryById(categoryId, category)) {
        return false;
    }

    if (!isIncome && account.balance < amount) {
        return false;
    }

    if (isIncome) {
        account.balance += amount;
    } else {
        account.balance -= amount;
    }

    if (!accountStorage.updateAccount(account)) {
        return false;
    }

    Transaction tx;
    tx.id = generateNewTransactionId();
    tx.amount = amount;
    tx.isIncome = isIncome;
    tx.categoryId = categoryId;
    tx.accountId = accountId;
    
    std::strncpy(tx.date, date, sizeof(tx.date) - 1);
    tx.date[sizeof(tx.date) - 1] = '\0';

    transactionStorage.addTransaction(tx);

    return true;
    
}
void TransactionService::getAnalytics(bool isIncome, CategoryTotal* outTotals, int& count, int maxCount) {
    count = 0;
    Transaction transactions[100];
    int txCount = 0;
    
    transactionStorage.getAllTransactions(transactions, txCount, 100);

    for (int i = 0; i < txCount; ++i) {
        if (transactions[i].isIncome == isIncome) {
            
            bool found = false;
            for (int j = 0; j < count; ++j) {
                if (outTotals[j].categoryId == transactions[i].categoryId) {
                    outTotals[j].totalAmount += transactions[i].amount;
                    found = true;
                    break;
                }
            }
            
            if (!found && count < maxCount) {
                outTotals[count].categoryId = transactions[i].categoryId;
                outTotals[count].totalAmount = transactions[i].amount;
                count++;
            }
        }
    }
}

void TransactionService::getTransactionHistory(Transaction* outList, int& count, int maxCount) {
    transactionStorage.getAllTransactions(outList, count, maxCount);
}