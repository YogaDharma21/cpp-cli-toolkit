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
    return account.pin == enteredPin;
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

std::vector<std::string> getRecentHistory(const AtmAccount& account) {
    return account.history;
}
