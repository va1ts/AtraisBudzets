#include "Transaction.h"
using namespace std;

Transaction::Transaction(const string& Id, double Amount, const string& Date, bool Expense, const string& Category, const string& Description)
    : Id(Id), Amount(Amount), Date(Date), Expense(Expense), Category(Category), Description(Description) {}