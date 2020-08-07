#include "converter.h"
#include <stdexcept>
#include <iostream>
#include <limits>
#include <string>
#include <iomanip>

double celsiusToFahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

double celsiusToKelvin(double celsius) {
    if (celsius < -273.15) {
        throw std::invalid_argument("Temperature cannot be below -273.15 C.");
    }
    return celsius + 273.15;
}

double kelvinToCelsius(double kelvin) {
    if (kelvin < 0.0) {
        throw std::invalid_argument("Kelvin temperature cannot be negative.");
    }
    return kelvin - 273.15;
}

double kmToMiles(double km) {
    if (km < 0.0) {
        throw std::invalid_argument("Kilometers cannot be negative.");
    }
    return km * 0.621371;
}

double milesToKm(double miles) {
    if (miles < 0.0) {
        throw std::invalid_argument("Miles cannot be negative.");
    }
    return miles / 0.621371;
}

double metersToFeet(double meters) {
    if (meters < 0.0) {
        throw std::invalid_argument("Meters cannot be negative.");
    }
    return meters * 3.28084;
}

double feetToMeters(double feet) {
    if (feet < 0.0) {
        throw std::invalid_argument("Feet cannot be negative.");
    }
    return feet / 3.28084;
}

double cmToInches(double cm) {
    if (cm < 0.0) {
        throw std::invalid_argument("Centimeters cannot be negative.");
    }
    return cm / 2.54;
}

double inchesToCm(double inches) {
    if (inches < 0.0) {
        throw std::invalid_argument("Inches cannot be negative.");
    }
    return inches * 2.54;
}

double kgToPounds(double kg) {
    if (kg < 0.0) {
        throw std::invalid_argument("Kilograms cannot be negative.");
    }
    return kg * 2.20462;
}

double poundsToKg(double pounds) {
    if (pounds < 0.0) {
        throw std::invalid_argument("Pounds cannot be negative.");
    }
    return pounds / 2.20462;
}

double kgToGrams(double kg) {
    if (kg < 0.0) {
        throw std::invalid_argument("Kilograms cannot be negative.");
    }
    return kg * 1000.0;
}

double kmhToMph(double kmh) {
    if (kmh < 0.0) {
        throw std::invalid_argument("Speed cannot be negative.");
    }
    return kmh * 0.621371;
}

double kmhToMs(double kmh) {
    if (kmh < 0.0) {
        throw std::invalid_argument("Speed cannot be negative.");
    }
    return kmh / 3.6;
}

void runConverterMenu() {
    std::cout << std::fixed << std::setprecision(2);
    int choice = -1;
    while (true) {
        std::cout << "\n--- Unit Converter ---\n";
        std::cout << "1. Celsius to Fahrenheit\n";
        std::cout << "2. Celsius to Kelvin\n";
        std::cout << "3. km to miles\n";
        std::cout << "4. kg to pounds\n";
        std::cout << "5. km/h to mph\n";
        std::cout << "0. Back\nChoice: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 0) {
            break;
        }
        double val = 0.0;
        std::cout << "Enter value: ";
        if (!(std::cin >> val)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid numeric value.\n";
            continue;
        }
        try {
            switch (choice) {
                case 1:
                    std::cout << "Result: " << celsiusToFahrenheit(val) << " F\n";
                    break;
                case 2:
                    std::cout << "Result: " << celsiusToKelvin(val) << " K\n";
                    break;
                case 3:
                    std::cout << "Result: " << kmToMiles(val) << " mi\n";
                    break;
                case 4:
                    std::cout << "Result: " << kgToPounds(val) << " lb\n";
                    break;
                case 5:
                    std::cout << "Result: " << kmhToMph(val) << " mph\n";
                    break;
                default:
                    std::cout << "Unknown option.\n";
                    break;
            }
        } catch (const std::invalid_argument& err) {
            std::cout << "Error: " << err.what() << "\n";
        }
    }
}
