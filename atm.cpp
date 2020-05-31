#include "atm.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

static std::string formatAmountText(double amount) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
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
    if (amount <= 0.0) {
        return false;
    }
    account.balance += amount;
    account.history.push_back("Deposit: +" + formatAmountText(amount));
    return true;
}

bool withdrawFunds(AtmAccount& account, double amount) {
    if (amount <= 0.0) {
        return false;
    }
    if (amount < 10.0 || amount > 1000.0) {
        return false;
    }
    if (amount > account.balance) {
        return false;
    }
    account.balance -= amount;
    account.history.push_back("Withdraw: -" + formatAmountText(amount));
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
    return account.history;
}
