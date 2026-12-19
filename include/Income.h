#pragma once
#include "Transaction.h"

class Income : public Transaction {
public:
    Income(const string& id, double amount, const string& date,
           const string& category, const string& description);
    double getSignedAmount() const override;
};
