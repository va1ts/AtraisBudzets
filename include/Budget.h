#pragma once
#include <string>
#include <vector>
#include "FileManager.h"
#include "Transaction.h"
using namespace std;

class Budget {
private:
    vector<Transaction> transactions;
    FileManager fileManager;

public:
    explicit Budget(const string& filePath);

    void addTransaction(const Transaction& transaction);
    double getTotalIncome() const;
    double getTotalExpenses() const;
    double getBalance() const;
    const vector<Transaction>& getTransactions() const;
    void loadTransactions();
    void saveTransactions() const;
};
