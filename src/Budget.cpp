#include "Budget.h"
#include <stdexcept>
#include <vector>
using namespace std;

Budget::Budget(const string& filePath) : fileManager(filePath) {}

void Budget::addTransaction(unique_ptr<Transaction> transaction) {
    transactions.push_back(move(transaction));
}
double Budget::getTotalIncome() const {
    double total = 0.0;
    for (const auto& transaction : transactions) {
        if (!transaction->getExpense()) {
            total += transaction->getAmount();
        }
    }
    return total;
}
double Budget::getTotalExpenses() const {
    double total = 0.0;
    for (const auto& transaction : transactions) {
        if (transaction->getExpense()) {
            total += transaction->getAmount();
        }
    }
    return total;
}
double Budget::getBalance() const {
    double total = 0.0;
    for (const auto& transaction : transactions){
        total += transaction->getSignedAmount();
    }
    return total;
}
const vector<unique_ptr<Transaction>>& Budget::getTransactions() const {
    return transactions;
}
void Budget::loadTransactions() {
    vector<unique_ptr<Transaction>> loadedTransactions;
    for (const auto& line : fileManager.readFile()) {
        try {
            loadedTransactions.push_back(Transaction::fromLine(line));
        } catch (const exception&) {
            // Ja ir bojata rinda, tad so rindu izlaiz un kods turpina savu darbu.
        }
    }
    transactions = move(loadedTransactions);
}
void Budget::saveTransactions() const {
    vector<string> lines;
    for (const auto& transaction : transactions) {
        lines.push_back(transaction->toLine());
    }
    fileManager.writeFile(lines);
}