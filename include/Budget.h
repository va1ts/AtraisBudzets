#pragma once
#include <string>
#include <vector>
#include "FileManager.h"
#include "Transaction.h"
using namespace std;

class Budget {
private:
    vector<unique_ptr<Transaction>> transactions;
    FileManager fileManager;

public:
    explicit Budget(const string& filePath);

    void addTransaction(unique_ptr<Transaction> transaction);
    double getTotalIncome() const;
    double getTotalExpenses() const;
    double getBalance() const;
    const vector<unique_ptr<Transaction>>& getTransactions() const;
    void loadTransactions();
    void saveTransactions() const;
};
