#ifndef ATM_H
#define ATM_H

#include <string>
#include <vector>

struct AtmAccount {
    std::string owner = "Student";
    std::string pin = "1234";
    double balance = 500.0;
    std::vector<std::string> history;
    int failedAttempts = 0;
    bool locked = false;
};

bool verifyPin(AtmAccount& account, const std::string& enteredPin);
double getBalance(const AtmAccount& account);
bool depositFunds(AtmAccount& account, double amount);
bool withdrawFunds(AtmAccount& account, double amount);
bool changePin(AtmAccount& account, const std::string& oldPin, const std::string& newPin);
std::vector<std::string> getRecentHistory(const AtmAccount& account);

void runAtmMenu(AtmAccount& account);

#endif
