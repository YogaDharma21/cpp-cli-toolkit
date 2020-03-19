#include "converter.h"
#include <stdexcept>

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
