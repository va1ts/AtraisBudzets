#pragma once
#include <string>
using namespace std;

class Transaction {
private:
    string Id;
    double Amount;
    string Date;
    bool Expense;
    string Category;
    string Description;
public:
    virtual ~Transaction() = default;
    Transaction(const string& Id, double Amount, const string& Date, bool Expense, const string& Category, const string& Description);
    string getId() const;
    double getAmount() const;
    string getDate() const;
    bool getExpense() const;
    string getCategory() const;
    string getDescription() const;
    string toLine() const;
    static Transaction fromLine(const string& line);
    virtual double getSignedAmount() const;

};