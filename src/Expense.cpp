#include "Expense.h"

Expense::Expense(const string& id, double amount, const string& date,
               const string& category, const string& description)
    : Transaction(id, amount, date, true, category, description) {}
double Expense::getSignedAmount() const { return -getAmount(); }