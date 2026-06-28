#include <iostream>
#include <vector>
#include <limits>
#include <iomanip>
#include <string>

class BankAccount {
private:
    std::string accountNumber;
    std::string accountHolder;
    double balance;

    public:
    //Constructor
    BankAccount(std::string accNum, std::string name, double initialDeposit) {
        accountNumber = accNum;
        accountHolder = name;
        balance = initialDeposit >= 0 ? initialDeposit : 0;
    }

    //Getters
    std::string getAccountNumber() const { return accountNumber; }
    std::string getAccountHolder() const { return accountHolder; }
    double getBalance() const { return balance; }  

    // Core Transactions
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "\n✅ Successfully deposited $" << fixedPrint(amount) << "\n";
        } else {
            std::cout << "\n❌ Deposit amount must be positive.\n";
        }
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            std::cout << "\n❌ Withdrawal amount must be positive.\n";
            return false;
        } else if (amount > balance) {
            std::cout << "\n❌ Insufficient funds for withdrawal.\n";
            return false;
        } else {
            balance -= amount;
            std::cout << "\n✅ Successfully withdrew $" << fixedPrint(amount) << "\n";
            return true;
        }
    }

    void displayDetails() const {
        std::cout << "Account Number: " << accountNumber << "\n";
        std::cout << "Account Holder: " << accountHolder << "\n";
        std::cout << "Current Balance: $" << fixedPrint(balance) << "\n";
        std::cout << "----------------------------------------\n";
    }

private:
    // Helper function to format currency display
    static std::string fixedPrint(double val) {
        std::string out = std::to_string(val);
        return out.substr(0, out.find(".") + 3);
    }
};

class Banksystem {
private:
    std::vector<BankAccount> accounts;

    // Helper method to find account index by number
    int findAccountIndex(const std::string& accNum) const {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNum) {
                return i;
            }
        }
        return -1;
    }
public:
    void createAccount() {
        std::string accNum, name;
        double initialDeposit;

        std::cout <<"\n--- Open New Account ---\n";
        std::cout << "Enter Account Number: ";
        std::cin >> accNum;

        if (findAccountIndex(accNum) != -1) {
            std::cout << "❌ Account number already exists. Please try again.\n";
            return;
        }
        std::cout << "Enter Account Holder Name: ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, name);

        std::cout << "Enter Initial Deposit Amount: ";
        while (!(std::cin >> initialDeposit) || initialDeposit < 0) {
            std::cout << "❌ Invalid amount. Please enter a non-negative number: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
        accounts.emplace_back(accNum, name, initialDeposit);
        std::cout << "✅ Account created successfully for " << name << "!\n";
}
void performDeposit(){

    std::string accNum;
    double amount;
    std::cout <<"\nEnter Account Number: ";
    std::cin >> accNum;

    int index = findAccountIndex(accNum);
    if (index == -1) {
        std::cout << "❌ Account not found. Please check the account number.\n";
        return;
    }
    std::cout << "Enter Deposit Amount: ";
    std::cin >> amount;
    accounts[index].deposit(amount);
    }

    void performWithdrawal() {
        std::string accNum;
        double amount;
        std::cout <<"\nEnter Account Number: ";
        std::cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            std::cout << "❌ Account not found. Please check the account number.\n";
            return;
        }
        std::cout << "Enter Withdrawal Amount: ";
        std::cin >> amount;
        accounts[index].withdraw(amount);
    }  

    void checkBalance() {
        std::string accNum;
        std::cout <<"\nEnter Account Number: ";
        std::cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            std::cout << "❌ Account not found. Please check the account number.\n";
            return;
        }
        std::cout << "\n--- Account Balance ---\n";
        accounts[index].displayDetails();
    }

    void displayAllAccounts() const {
        if (accounts.empty()) {
            std::cout << "\nNo accounts available to display.\n";
            return;
        }
        std::cout << "\n================================\n";
        std::cout << "\n      Master Bank Database\n";
        std::cout << "\n================================\n";
        for (const auto& account : accounts) {
            account.displayDetails();
        }
    }
};

int main() {
    Banksystem masterbank;
    int choice;
    do {
        std::cout << "\n================================\n";
        std::cout << "      Welcome to Bank Simulator\n";
        std::cout << "================================\n";
        std::cout << "1. Open New Account\n";
        std::cout << "2. Deposit Money\n";
        std::cout << "3. Withdraw Money\n";
        std::cout << "4. Check Account Balance\n";
        std::cout << "5. Display All Accounts\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (!std::cin) {
            std::cout << "❌ Invalid input. Please enter a valid option.\n";
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                masterbank.createAccount();
                break;
            case 2:
                masterbank.performDeposit();
                break;
            case 3:
                masterbank.performWithdrawal();
                break;
            case 4:
                masterbank.checkBalance();
                break;
            case 5:
                masterbank.displayAllAccounts();
                break;
            case 0:
                std::cout << "👋 Thank you for using Bank Simulator. Goodbye!\n";
                break;
            default:
                std::cout << "❌ Invalid option. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}