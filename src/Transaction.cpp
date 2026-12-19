#include "Transaction.h"
#include "Income.h"
#include "Expense.h" 
#include <sstream>
#include <stdexcept>
#include <memory>
using namespace std;

Transaction::Transaction(const string& Id, double Amount, const string& Date, bool isExpense, const string& Category, const string& Description)
    : Id(Id), Amount(Amount), Date(Date), isExpense(isExpense), Category(Category), Description(Description) {}
    string Transaction::getId() const { return Id; }
    double Transaction::getAmount() const { return Amount; }
    string Transaction::getDate() const { return Date; }
    bool Transaction::getExpense() const { return isExpense; }
    string Transaction::getCategory() const { return Category; }
    string Transaction::getDescription() const { return Description; }
    string Transaction::toLine() const {
        return Id + ";" + to_string(Amount) + ";" + Date + ";" + (isExpense ? "1" : "0") + ";" + Category + ";" + Description;
    }
    unique_ptr<Transaction> Transaction::fromLine(const string& line) {
        stringstream ss(line);
        string Id, AmountStr, Date, isExpenseStr, Category, Description;
        getline(ss, Id, ';');
        getline(ss, AmountStr, ';');
        getline(ss, Date, ';');
        getline(ss, isExpenseStr, ';');
        getline(ss, Category, ';');
        getline(ss, Description);
        if (Id.empty() || AmountStr.empty() || Date.empty() || isExpenseStr.empty() || Category.empty()) {
            throw invalid_argument("Invalid line format");
        }
        double Amount = stod(AmountStr);
        if (isExpenseStr == "1") {
            return make_unique<Expense>(Id, Amount, Date, Category, Description);
        }
        return make_unique<Income>(Id, Amount, Date, Category, Description);
    }
double Transaction::getSignedAmount() const { return Amount; }

