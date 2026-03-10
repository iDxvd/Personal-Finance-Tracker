#include "FinanceTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <map>
#include <ctime>

using namespace std;

string getCurrentDate() {
    time_t now = time(0);
#pragma warning(disable: 4996) // Ignore warnings about localtime
    tm *ltm = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm);
    return string(buffer);
}

FinanceTracker::FinanceTracker(const string& filename) : filename(filename), nextId(1) {
    loadData();
}

void FinanceTracker::addIncome(double amount, const string& category, const string& description) {
    Transaction t(nextId++, "Income", amount, category, description, getCurrentDate());
    transactions.push_back(t);
    cout << "Income added successfully!\n";
}

void FinanceTracker::addExpense(double amount, const string& category, const string& description) {
    Transaction t(nextId++, "Expense", amount, category, description, getCurrentDate());
    transactions.push_back(t);
    cout << "Expense added successfully!\n";
}

void FinanceTracker::viewAllTransactions() const {
    if (transactions.empty()) {
        cout << "No transactions found.\n";
        return;
    }

    cout << "\nID | Type    | Amount | Category | Description                  | Date\n";
    cout << "---------------------------------------------------------------------------\n";
    for (const auto& t : transactions) {
        cout << left << setw(3) << t.getId() << "| "
             << setw(8) << t.getType() << "| $"
             << setw(7) << t.getAmount() << "| "
             << setw(9) << t.getCategory() << "| "
             << setw(29) << t.getDescription() << "| "
             << t.getDate() << "\n";
    }
}

void FinanceTracker::viewBalance() const {
    double totalIncome = 0.0;
    double totalExpense = 0.0;

    for (const auto& t : transactions) {
        if (t.getType() == "Income") {
            totalIncome += t.getAmount();
        } else if (t.getType() == "Expense") {
            totalExpense += t.getAmount();
        }
    }

    cout << "\nTotal Income: $" << fixed << setprecision(2) << totalIncome << "\n";
    cout << "Total Expenses: $" << totalExpense << "\n";
    cout << "Current Balance: $" << (totalIncome - totalExpense) << "\n";
}

void FinanceTracker::viewExpensesByCategory() const {
    map<string, double> categoryTotals;
    bool hasExpenses = false;

    for (const auto& t : transactions) {
        if (t.getType() == "Expense") {
            categoryTotals[t.getCategory()] += t.getAmount();
            hasExpenses = true;
        }
    }

    if (!hasExpenses) {
        cout << "No expenses found.\n";
        return;
    }

    cout << "\nExpenses by Category:\n";
    for (const auto& pair : categoryTotals) {
        cout << pair.first << ": $" << fixed << setprecision(2) << pair.second << "\n";
    }
}

void FinanceTracker::saveData() const {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error opening file for saving.\n";
        return;
    }

    for (const auto& t : transactions) {
        outFile << t.toCSV() << "\n";
    }
    cout << "Data saved successfully to " << filename << "!\n";
}

void FinanceTracker::loadData() {
    ifstream inFile(filename);
    if (!inFile) {
        // File might not exist yet, which is fine
        return;
    }

    transactions.clear();
    string line;
    int maxId = 0;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        try {
            Transaction t = Transaction::fromCSV(line);
            transactions.push_back(t);
            if (t.getId() > maxId) {
                maxId = t.getId();
            }
        } catch (...) {
            cerr << "Error parsing transaction data.\n";
        }
    }
    
    nextId = maxId + 1;
}
