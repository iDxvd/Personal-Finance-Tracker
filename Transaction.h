#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int id;
    std::string type; // "Income" or "Expense"
    double amount;
    std::string category;
    std::string description;
    std::string date;

public:
    Transaction(int id, const std::string& type, double amount, 
                const std::string& category, const std::string& description, 
                const std::string& date);

    // Getters
    int getId() const;
    std::string getType() const;
    double getAmount() const;
    std::string getCategory() const;
    std::string getDescription() const;
    std::string getDate() const;

    // For file I/O
    std::string toCSV() const;
    static Transaction fromCSV(const std::string& csvLine);
};

#endif // TRANSACTION_H
