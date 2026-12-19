#pragma once
#include "Transaction.h"

class Expense : public Transaction {
public:
    Expense(const string& id, double amount, const string& date,
           const string& category, const string& description);
    double getSignedAmount() const override;
};