#ifndef FINANCETRACKER_H
#define FINANCETRACKER_H

#include "Transaction.h"
#include <vector>
#include <string>

class FinanceTracker {
private:
    std::vector<Transaction> transactions;
    std::string filename;
    int nextId;

public:
    FinanceTracker(const std::string& filename);

    void addIncome(double amount, const std::string& category, const std::string& description);
    void addExpense(double amount, const std::string& category, const std::string& description);
    
    void viewAllTransactions() const;
    void viewBalance() const;
    void viewExpensesByCategory() const;
    
    void saveData() const;
    void loadData();
};

#endif // FINANCETRACKER_H
