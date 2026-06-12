#pragma once

struct Transaction {
    int id;
    double amount;
    bool isIncome; 
    char date[20]; 
    int categoryId;
    int accountId;
};