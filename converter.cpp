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
