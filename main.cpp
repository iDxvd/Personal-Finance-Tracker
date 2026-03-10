#include <iostream>
#include <string>
#include <limits>
#include "FinanceTracker.h"

using namespace std;

void displayMenu() {
    cout << "\n===== Personal Finance Tracker =====\n";
    cout << "1. Add Income\n";
    cout << "2. Add Expense\n";
    cout << "3. View All Transactions\n";
    cout << "4. View Balance\n";
    cout << "5. View Expenses by Category\n";
    cout << "6. Save Data\n";
    cout << "7. Load Data\n";
    cout << "8. Exit\n";
    cout << "Select an option: ";
}

int main() {
    FinanceTracker tracker("transactions.txt");
    int choice = 0;

    while (choice != 8) {
        displayMenu();
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                double amount;
                string description, category;
                
                cout << "Enter amount: ";
                if (!(cin >> amount)) {
                    cout << "Invalid amount.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Enter description: ";
                getline(cin, description);
                
                cout << "Enter category (Salary, Freelance, Other): ";
                getline(cin, category);
                
                tracker.addIncome(amount, category, description);
                break;
            }
            case 2: {
                double amount;
                string description, category;
                
                cout << "Enter amount: ";
                if (!(cin >> amount)) {
                    cout << "Invalid amount.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Enter description: ";
                getline(cin, description);
                
                cout << "Enter category (Food, Transport, Bills, Entertainment, Other): ";
                getline(cin, category);
                
                tracker.addExpense(amount, category, description);
                break;
            }
            case 3:
                tracker.viewAllTransactions();
                break;
            case 4:
                tracker.viewBalance();
                break;
            case 5:
                tracker.viewExpensesByCategory();
                break;
            case 6:
                tracker.saveData();
                break;
            case 7:
                tracker.loadData();
                cout << "Data loaded successfully.\n";
                break;
            case 8:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    }

    return 0;
}
