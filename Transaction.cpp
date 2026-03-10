#include "Transaction.h"
#include <sstream>

Transaction::Transaction(int id, const std::string& type, double amount, 
                         const std::string& category, const std::string& description, 
                         const std::string& date)
    : id(id), type(type), amount(amount), category(category), description(description), date(date) {}

int Transaction::getId() const { return id; }
std::string Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
std::string Transaction::getCategory() const { return category; }
std::string Transaction::getDescription() const { return description; }
std::string Transaction::getDate() const { return date; }

std::string Transaction::toCSV() const {
    std::ostringstream oss;
    oss << id << "|" << type << "|" << amount << "|" 
        << category << "|" << description << "|" << date;
    return oss.str();
}

Transaction Transaction::fromCSV(const std::string& csvLine) {
    std::istringstream iss(csvLine);
    std::string token;
    
    std::getline(iss, token, '|');
    int id = std::stoi(token);
    
    std::string type;
    std::getline(iss, type, '|');
    
    std::getline(iss, token, '|');
    double amount = std::stod(token);
    
    std::string category;
    std::getline(iss, category, '|');
    
    std::string description;
    std::getline(iss, description, '|');
    
    std::string date;
    std::getline(iss, date, '|');
    
    return Transaction(id, type, amount, category, description, date);
}
