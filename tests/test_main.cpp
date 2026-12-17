#include <iostream>
#include <string>
#include <stdexcept>
#include "Transaction.h"
using namespace std;

int failed = 0;

void check(bool condition, const string& name) {
    if (condition) {
        cout << "OK " << name << "\n";
    } else {
        cout << "FAIL" << name << "\n";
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

int main() {
    testTransactionGetters();
    testFromLineEmpty();
    testFromLineBadAmount();
    cout << failed << " tests failed\n";
    return failed;
}