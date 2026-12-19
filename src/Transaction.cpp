#include "Transaction.h"
#include <sstream>
#include <stdexcept>
using namespace std;

Transaction::Transaction(const string& Id, double Amount, const string& Date, bool Expense, const string& Category, const string& Description)
    : Id(Id), Amount(Amount), Date(Date), Expense(Expense), Category(Category), Description(Description) {}
    string Transaction::getId() const { return Id; }
    double Transaction::getAmount() const { return Amount; }
    string Transaction::getDate() const { return Date; }
    bool Transaction::getExpense() const { return Expense; }
    string Transaction::getCategory() const { return Category; }
    string Transaction::getDescription() const { return Description; }
    string Transaction::toLine() const {
        return Id + ";" + to_string(Amount) + ";" + Date + ";" + (Expense ? "1" : "0") + ";" + Category + ";" + Description;
    }
    Transaction Transaction::fromLine(const string& line) {
        stringstream ss(line);
        string Id, AmountStr, Date, ExpenseStr, Category, Description;
        getline(ss, Id, ';');
        getline(ss, AmountStr, ';');
        getline(ss, Date, ';');
        getline(ss, ExpenseStr, ';');
        getline(ss, Category, ';');
        getline(ss, Description);
        if (Id.empty() || AmountStr.empty() || Date.empty() || ExpenseStr.empty() || Category.empty()) {
            throw invalid_argument("Invalid line format");
        }
        double Amount = stod(AmountStr);
        bool Expense = (ExpenseStr == "1");
        return Transaction(Id, Amount, Date, Expense, Category, Description);
    }
double Transaction::getSignedAmount() const { return Amount; }

