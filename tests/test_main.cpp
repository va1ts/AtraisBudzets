#include <iostream>
#include <string>
#include <stdexcept>
#include "Transaction.h"
#include "Budget.h"
#include "Income.h"
#include "Expense.h"
#include <cmath>
#include <memory>
using namespace std;

int failed = 0;

void check(bool condition, const string& name) {
    if (condition) {
        cout << "OK " << name << "\n";
    } else {
        cout << "FAIL " << name << "\n";
        failed++;
    }
}

void testTransactionGetters() {
    Transaction t("1", 4.5, "2026-12-17", true, "ediens", "kafija");
    check(t.getId() == "1", "getId return given id");
    check(t.getAmount() == 4.5, "getAmount returns given amount");
    check(t.getExpense() == true, "getExpense returns given type");
}

void testFromLineEmpty() {
    bool threw = false;
    try {
        Transaction::fromLine("");
    } catch (const exception&) {
        threw = true;
    }
    check(threw, "fromLine throws on empty line");
}

void testFromLineBadAmount() {
    bool threw = false;
    try {
        Transaction::fromLine("1;abc;2026-12-17;1;ediens;kafija");
    } catch (const exception&) {
        threw = true;
    }
    check(threw, "fromLine throws on non-numeric amount");
}

void testBudgetEmpty() {
    Budget budget("out/test_data.txt");
    check(abs(budget.getBalance()) < 0.001, "empty budget has zero balance");
}

void testBudget() {
    Budget budget("out/test_data.txt");
    budget.addTransaction(make_unique<Expense>("1", 4.5, "2026-12-17", "ēdiens", "kafija"));
    check(abs(budget.getTotalIncome()) < 0.001, " No income");
    check(abs(budget.getTotalExpenses() - 4.5) < 0.001, "expense total is 4.5");
    check(abs(budget.getBalance() + 4.5) < 0.001, "balance is minus 4.5");
}
void testBudgetSaveLoad() {
    Budget first("out/test_data.txt");
    first.addTransaction(make_unique<Expense>("1", 4.5, "2026-12-17", "ediens", "kafija"));
    first.addTransaction(make_unique<Income>("2", 100.0, "2026-12-17", "alga", "premija"));
    first.saveTransactions();

    Budget second("out/test_data.txt");
    second.loadTransactions();

    check(second.getTransactions().size() == 2, "two transactions loaded");
    check(abs(second.getBalance() - 95.5) < 0.001, "balance is 95.5");
}
void testIncomeExpense() {
    Expense expense("1", 4.5, "2026-12-17", "ēdiens", "kafija");
    Income income("2", 100.0, "2026-12-17", "alga", "premija");
    check(income.getExpense() == false, "Income is not an expense");
    check(expense.getExpense() == true, "Expense is an expense");
}
void testSignedAmount() {
    Expense expense("1", 4.5, "2026-12-17", "ēdiens", "kafija");
    Income income("2", 100.0, "2026-12-17", "alga", "premija");
    const Transaction& t = expense;
    const Transaction& u = income;
    check(abs(t.getSignedAmount() - (-4.5)) < 0.001, "Expense signed amount is negative");
    check(abs(u.getSignedAmount() - 100.0) < 0.001, "Income signed amount is positive");
}
int main() {
    testTransactionGetters();
    testFromLineEmpty();
    testFromLineBadAmount();
    testBudget();
    testBudgetEmpty();
    testBudgetSaveLoad();
    testIncomeExpense();
    testSignedAmount();
    cout << failed << " tests failed\n";
    return failed;
}