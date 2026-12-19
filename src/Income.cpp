#include "Income.h"

Income::Income(const string& id, double amount, const string& date,
               const string& category, const string& description)
    : Transaction(id, amount, date, false, category, description) {}
double Income::getSignedAmount() const { return getAmount(); }