#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QMessageBox>
#include <stdexcept>
#include <memory>
#include "Expense.h"
#include "Income.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), budget("data/transactions.csv") {
    ui->setupUi(this);
    connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    budget.loadTransactions();
    refreshView();
}
void MainWindow::onAddClicked() {
    try {
        double amount = stod(ui->amountEdit->text().toStdString());
        string date = ui->dateEdit->text().toStdString();
        string category = ui->categoryEdit->text().toStdString();
        string description = ui->descriptionEdit->text().toStdString();
        bool isExpense = (ui->typeCombo->currentIndex() == 1);
        if (amount <= 0) {
            throw invalid_argument("Summai ir jābūt lielākai par 0");
        }
        for (const string& text : {date, category, description}) {
            if (text.empty() || text.find(';') != string::npos) {
                throw invalid_argument("Lauks ir tukšs vai satur simbolu ;");
            }
        }
        string id = to_string(budget.getTransactions().size() + 1);
        unique_ptr<Transaction> transaction;
        if (isExpense) {
            transaction = make_unique<Expense>(id, amount, date, category, description);
        } else {
            transaction = make_unique<Income>(id, amount, date, category, description);
        }
        budget.addTransaction(std::move(transaction));
        budget.saveTransactions();
        ui->amountEdit->clear();
        ui->dateEdit->clear();
        ui->categoryEdit->clear();
        ui->descriptionEdit->clear();
        refreshView();
    } catch (const exception&) {
        QMessageBox::warning(this, "Kļūda", "Pārbaudi ievadītos datus");
    }
}
void MainWindow::refreshView() {
    ui->transactionList->clear();
    for (const auto& transaction : budget.getTransactions()) {
        ui->transactionList->addItem(QString::fromStdString(transaction->toLine()));
    }
    ui->balanceLabel->setText("Atlikums: " + QString::number(budget.getBalance(), 'f', 2));
}
MainWindow::~MainWindow() { delete ui; }