#include "atm.h"
#include "contacts.h"
#include "converter.h"
#include "grades.h"
#include <cmath>
#include <cstdio>
#include <iostream>
#include <limits>
#include <string>

static int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int val = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal && val <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        if (std::cin.eof()) {
            return minVal;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter an integer between " << minVal << " and " << maxVal << ".\n";
    }
}

static int runSelfTests() {
    int passed = 0;
    if (std::fabs(celsiusToFahrenheit(100.0) - 212.0) > 1e-6) return 1;
    if (std::fabs(kmToMiles(10.0) - 6.21371) > 1e-4) return 1;
    if (scoreToLetter(92.0) != "A") return 1;
    std::vector<CourseGrade> sample = {{"CS101", 91.0, 3}, {"MATH", 76.0, 3}};
    if (computeWeightedAverage(sample) < 83.0) return 1;
    passed += 4;
    AtmAccount acct;
    if (!verifyPin(acct, "1234")) return 1;
    if (!depositFunds(acct, 100.0) || acct.balance != 600.0) return 1;
    if (!withdrawFunds(acct, 150.0) || acct.balance != 450.0) return 1;
    const std::string tmpPath = "data/test_contacts_tmp.txt";
    std::vector<Contact> items = {{"Test User", "555-0199", "t@example.com"}};
    if (!saveContacts(tmpPath, items)) return 1;
    auto loaded = loadContacts(tmpPath);
    std::remove(tmpPath.c_str());
    if (loaded.size() != 1 || loaded[0].name != "Test User") return 1;
    passed += 4;
    std::cout << "Self-test passed (" << passed << " checks).\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--self-test") {
        return runSelfTests();
    }
    AtmAccount atmAccount;
    int actionsTaken = 0;
    while (true) {
        std::cout << "\n=== C++ CLI Toolkit ===\n";
        std::cout << "1. Unit Converter\n";
        std::cout << "2. Grade Calculator\n";
        std::cout << "3. Basic ATM\n";
        std::cout << "4. Contacts Manager\n";
        std::cout << "0. Exit\n";
        int choice = readIntInRange("Select option: ", 0, 4);
        if (std::cin.eof()) break;
        if (choice == 0) break;
        actionsTaken++;
        switch (choice) {
            case 1: runConverterMenu(); break;
            case 2: runGradeCalculatorMenu(); break;
            case 3: runAtmMenu(atmAccount); break;
            case 4: runContactsMenu("data/contacts.txt"); break;
            default: std::cout << "Invalid choice.\n"; break;
        }
    }
    std::cout << "Goodbye. Session actions: " << actionsTaken << "\n";
    return 0;
}
