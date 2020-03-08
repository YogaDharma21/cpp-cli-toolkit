#include <iostream>
#include <limits>
#include <string>

int main() {
    while (true) {
        std::cout << "\n=== C++ CLI Toolkit ===\n";
        std::cout << "1. Unit Converter\n";
        std::cout << "2. Grade Calculator\n";
        std::cout << "3. Basic ATM\n";
        std::cout << "4. Contacts Manager\n";
        std::cout << "0. Exit\n";
        int choice = 0;
        std::cout << "Select option: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a valid number.\n";
            continue;
        }
        if (choice == 0) break;
        switch (choice) {
            case 1: std::cout << "Unit Converter selected.\n"; break;
            case 2: std::cout << "Grade Calculator selected.\n"; break;
            case 3: std::cout << "Basic ATM selected.\n"; break;
            case 4: std::cout << "Contacts Manager selected.\n"; break;
            default: std::cout << "Invalid choice.\n"; break;
        }
    }
    std::cout << "Goodbye.\n";
    return 0;
}
