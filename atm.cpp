#include "atm.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

static std::string formatMoney(double amount) {
    std::ostringstream oss;
    oss << "$" << std::fixed << std::setprecision(2) << amount;
    return oss.str();
}

bool verifyPin(AtmAccount& account, const std::string& enteredPin) {
    if (account.locked) {
        return false;
    }
    if (account.pin == enteredPin) {
        account.failedAttempts = 0;
        return true;
    }
    account.failedAttempts += 1;
    if (account.failedAttempts >= 3) {
        account.locked = true;
    }
    return false;
}

double getBalance(const AtmAccount& account) {
    return account.balance;
}

bool depositFunds(AtmAccount& account, double amount) {
    if (!std::isfinite(amount) || amount <= 0.0) {
        return false;
    }
    account.balance += amount;
    account.history.push_back("Deposit: +" + formatMoney(amount));
    return true;
}

bool withdrawFunds(AtmAccount& account, double amount) {
    if (!std::isfinite(amount) || amount <= 0.0) {
        return false;
    }
    if (amount < 10.0 || amount > 1000.0) {
        return false;
    }
    if (amount > account.balance) {
        return false;
    }
    account.balance -= amount;
    account.history.push_back("Withdraw: -" + formatMoney(amount));
    return true;
}

bool changePin(AtmAccount& account, const std::string& oldPin, const std::string& newPin) {
    if (account.pin != oldPin || newPin.size() != 4) {
        return false;
    }
    for (char ch : newPin) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    account.pin = newPin;
    account.history.push_back("PIN updated");
    return true;
}

std::vector<std::string> getRecentHistory(const AtmAccount& account) {
    if (account.history.size() <= 10) {
        return account.history;
    }
    return std::vector<std::string>(account.history.end() - 10, account.history.end());
}

void runAtmMenu(AtmAccount& account) {
    if (account.locked) {
        std::cout << "Account locked due to failed PIN attempts.\n";
        return;
    }
    std::string pinInput;
    std::cout << "\nEnter 4-digit PIN: ";
    std::cin >> pinInput;
    if (!verifyPin(account, pinInput)) {
        std::cout << (account.locked ? "Account locked.\n" : "Incorrect PIN.\n");
        return;
    }
    int choice = -1;
    while (true) {
        std::cout << "\n--- ATM Menu ---\n";
        std::cout << "1. Check Balance\n2. Deposit\n3. Withdraw\n4. History\n5. Change PIN\n0. Exit ATM\nChoice: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 0) break;
        if (choice == 1) {
                std::cout << "Balance: " << formatMoney(getBalance(account)) << "\n";
        } else if (choice == 2) {
            double amt = 0.0;
            std::cout << "Deposit amount: ";
            if ((std::cin >> amt) && depositFunds(account, amt)) {
                std::cout << "Deposit successful.\n";
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid deposit amount.\n";
            }
        } else if (choice == 3) {
            double amt = 0.0;
            std::cout << "Withdraw amount ($10 - $1000): ";
            if ((std::cin >> amt) && withdrawFunds(account, amt)) {
                std::cout << "Please take your cash.\n";
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Withdrawal rejected.\n";
            }
        } else if (choice == 4) {
            auto items = getRecentHistory(account);
            if (items.empty()) std::cout << "No transactions yet.\n";
            for (const auto& entry : items) std::cout << "- " << entry << "\n";
        } else if (choice == 5) {
            std::string oldP, newP;
            std::cout << "Current PIN: ";
            std::cin >> oldP;
            std::cout << "New 4-digit PIN: ";
            std::cin >> newP;
            std::cout << (changePin(account, oldP, newP) ? "PIN changed.\n" : "PIN change failed.\n");
        }
    }
}
