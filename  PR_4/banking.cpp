
#include <iostream>
using namespace std;

// Base Class
class BankAccount {

private:
    int accountNumber;
    string accountHolderName;
    double balance;

protected:
    void updateBalance(double amount) {
        balance = amount;
    }

public:

    BankAccount() {
        accountNumber = 0;
        accountHolderName = "";
        balance = 0;
    }

    BankAccount(int accountNumber, string accountHolderName, double balance) {
        this->accountNumber = accountNumber;
        this->accountHolderName = accountHolderName;
        this->balance = balance;
    }

    virtual ~BankAccount() {}

    int getAccountNumber() {
        return accountNumber;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            updateBalance(getBalance() + amount);
            cout << "Amount deposited successfully." << endl;
        }
        else {
            cout << "Invalid amount." << endl;
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= getBalance()) {
            updateBalance(getBalance() - amount);
            cout << "Amount withdrawn successfully." << endl;
        }
        else {
            cout << "Insufficient balance or invalid amount." << endl;
        }
    }

    virtual double calculateInterest() {
        return 0;
    }

    virtual void displayAccountInfo() {
        cout << "____________________________________" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Balance: " << balance << endl;
        cout << "____________________________________" << endl;
    }
};


// Derived Class 1: SavingsAccount
class SavingsAccount : public BankAccount {

private:
    double interestRate;

public:

    SavingsAccount(int accountNumber, string accountHolderName,
                   double balance, double interestRate)
        : BankAccount(accountNumber, accountHolderName, balance) {

        this->interestRate = interestRate;
    }

    double calculateInterest() override {
        return getBalance() * interestRate / 100;
    }

    void displayAccountInfo() override {
        cout << endl << "----- Savings Account -----" << endl;
        BankAccount::displayAccountInfo();
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Interest Amount: " << calculateInterest() << endl;
    }
};


// Derived Class 2: CheckingAccount
class CheckingAccount : public BankAccount {

private:
    double overdraftLimit;

public:

    CheckingAccount(int accountNumber, string accountHolderName,
                    double balance, double overdraftLimit)
        : BankAccount(accountNumber, accountHolderName, balance) {

        this->overdraftLimit = overdraftLimit;
    }

    
void withdraw(double amount) override {
    if (amount > 0 && amount <= getBalance() + overdraftLimit) {
        updateBalance(getBalance() - amount);
        cout << "Amount withdrawn successfully." << endl;
    }
    else {
        cout << "Overdraft limit exceeded." << endl;
    }
}

    void checkOverdraft() {
        cout << "Overdraft Limit: " << overdraftLimit << endl;

        if (getBalance() < 0) {
            cout << "Overdraft is being used." << endl;
        }
        else {
            cout << "No overdraft used." << endl;
        }
    }

    void displayAccountInfo() override {
        cout << endl << "----- Checking Account -----" << endl;
        BankAccount::displayAccountInfo();
        checkOverdraft();
    }
};


// Derived Class 3: FixedDepositAccount
class FixedDepositAccount : public BankAccount {

private:
    int term;

public:

    FixedDepositAccount(int accountNumber, string accountHolderName,
                        double balance, int term)
        : BankAccount(accountNumber, accountHolderName, balance) {

        this->term = term;
    }

    double calculateInterest() override {
        double interestRate = 7.0;

        return getBalance() * interestRate * term / (100 * 12);
    }

    void displayAccountInfo() override {
        cout << endl << "----- Fixed Deposit Account -----" << endl;
        BankAccount::displayAccountInfo();
        cout << "Term: " << term << " Months" << endl;
        cout << "Interest Rate: 7%" << endl;
        cout << "Interest Amount: " << calculateInterest() << endl;
    }
};


// Banking System Class
class BankingSystem {

private:
    BankAccount* accounts[100];
    int totalAccounts;

public:

    BankingSystem() {
        totalAccounts = 0;

        for (int i = 0; i < 100; i++) {
            accounts[i] = nullptr;
        }
    }

    ~BankingSystem() {
        for (int i = 0; i < totalAccounts; i++) {
            delete accounts[i];
        }
    }

    void addAccount() {

        if (totalAccounts >= 100) {
            cout << "Account limit reached." << endl;
            return;
        }

        int choice;
        int accountNumber;
        string accountHolderName;
        double balance;

        cout << endl;
        cout << "1. Savings Account" << endl;
        cout << "2. Checking Account" << endl;
        cout << "3. Fixed Deposit Account" << endl;

        cout << "Enter account type: ";
        cin >> choice;

        cout << "Enter Account Number: ";
        cin >> accountNumber;

        for (int i = 0; i < totalAccounts; i++) {
            if (accounts[i]->getAccountNumber() == accountNumber) {
                cout << "Account number already exists." << endl;
                return;
            }
        }

        cout << "Enter Account Holder Name: ";
        cin >> accountHolderName;

        cout << "Enter Initial Balance: ";
        cin >> balance;

        if (balance < 0) {
            cout << "Invalid initial balance." << endl;
            return;
        }

        switch (choice) {

            case 1: {
                double interestRate;

                cout << "Enter Interest Rate (%): ";
                cin >> interestRate;

                if (interestRate < 0) {
                    cout << "Invalid interest rate." << endl;
                    return;
                }

                accounts[totalAccounts] =
                    new SavingsAccount(accountNumber, accountHolderName,
                                       balance, interestRate);

                break;
            }

            case 2: {
                double overdraftLimit;

                cout << "Enter Overdraft Limit: ";
                cin >> overdraftLimit;

                if (overdraftLimit < 0) {
                    cout << "Invalid overdraft limit." << endl;
                    return;
                }

                accounts[totalAccounts] =
                    new CheckingAccount(accountNumber, accountHolderName,
                                        balance, overdraftLimit);

                break;
            }

            case 3: {
                int term;

                cout << "Enter Term (Months): ";
                cin >> term;

                if (term <= 0) {
                    cout << "Invalid term." << endl;
                    return;
                }

                accounts[totalAccounts] =
                    new FixedDepositAccount(accountNumber, accountHolderName,
                                            balance, term);

                break;
            }

            default:
                cout << "Invalid account type." << endl;
                return;
        }

        totalAccounts++;

        cout << "Account created successfully!" << endl;
    }


    void displayAllAccounts() {

        if (totalAccounts == 0) {
            cout << "No accounts available." << endl;
            return;
        }

        for (int i = 0; i < totalAccounts; i++) {
            accounts[i]->displayAccountInfo();
        }
    }


    void searchAccount(int number) {

        for (int i = 0; i < totalAccounts; i++) {

            if (accounts[i]->getAccountNumber() == number) {
                accounts[i]->displayAccountInfo();
                return;
            }
        }

        cout << "Account not found." << endl;
    }


    void depositAmount(int number, double amount) {

        for (int i = 0; i < totalAccounts; i++) {

            if (accounts[i]->getAccountNumber() == number) {
                accounts[i]->deposit(amount);
                return;
            }
        }

        cout << "Account not found." << endl;
    }


    void withdrawAmount(int number, double amount) {

        for (int i = 0; i < totalAccounts; i++) {

            if (accounts[i]->getAccountNumber() == number) {
                accounts[i]->withdraw(amount);
                return;
            }
        }

        cout << "Account not found." << endl;
    }


    void showInterest(int number) {

        for (int i = 0; i < totalAccounts; i++) {

            if (accounts[i]->getAccountNumber() == number) {

                cout << "Calculated Interest: "
                     << accounts[i]->calculateInterest() << endl;

                return;
            }
        }

        cout << "Account not found." << endl;
    }
};


// Main Function
int main() {

    BankingSystem System;
    bool isOn = true;

    do {

        int choice;

        cout << endl;
        cout << "========== BANKING SYSTEM ==========" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Display All Accounts" << endl;
        cout << "3. Search Account" << endl;
        cout << "4. Deposit Amount" << endl;
        cout << "5. Withdraw Amount" << endl;
        cout << "6. Calculate Interest" << endl;
        cout << "7. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                System.addAccount();
                break;

            case 2:
                System.displayAllAccounts();
                break;

            case 3: {
                int accountNumber;

                cout << "Enter Account Number: ";
                cin >> accountNumber;

                System.searchAccount(accountNumber);
                break;
            }

            case 4: {
                int accountNumber;
                double amount;

                cout << "Enter Account Number: ";
                cin >> accountNumber;

                cout << "Enter Deposit Amount: ";
                cin >> amount;

                System.depositAmount(accountNumber, amount);
                break;
            }

            case 5: {
                int accountNumber;
                double amount;

                cout << "Enter Account Number: ";
                cin >> accountNumber;

                cout << "Enter Withdraw Amount: ";
                cin >> amount;

                System.withdrawAmount(accountNumber, amount);
                break;
            }

            case 6: {
                int accountNumber;

                cout << "Enter Account Number: ";
                cin >> accountNumber;

                System.showInterest(accountNumber);
                break;
            }

            case 7:
                isOn = false;
                cout << "Thank you for using Banking System!" << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while (isOn);

    return 0;
}
