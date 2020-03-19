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
    return km * 0.621371;
}

double milesToKm(double miles) {
    return miles / 0.621371;
}

double metersToFeet(double meters) {
    return meters * 3.28084;
}

double feetToMeters(double feet) {
    return feet / 3.28084;
}

double cmToInches(double cm) {
    return cm / 2.54;
}

double inchesToCm(double inches) {
    return inches * 2.54;
}

double kgToPounds(double kg) {
    return kg * 2.20462;
}

double poundsToKg(double pounds) {
    return pounds / 2.20462;
}

double kgToGrams(double kg) {
    return kg * 1000.0;
}
