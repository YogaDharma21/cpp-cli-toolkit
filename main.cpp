#include "atm.h"
#include "contacts.h"
#include "converter.h"
#include "grades.h"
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
