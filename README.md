# cpp-cli-toolkit

Beginner C++17 console utilities built as modular header and source pairs.

## Unit Converter
- Temperature: Celsius, Fahrenheit, and Kelvin with absolute-zero guards.
- Length: kilometers, miles, centimeters, meters, inches, and feet.
- Weight and Speed: kilograms, grams, pounds, km/h, mph, and m/s.

## Grade Calculator
- Converts numeric scores (0-100) into letter grades and 4.0 GPA points.
- Computes credit-weighted GPA, pass/fail summary, and target final score.

## Basic ATM Menu
- Default demo PIN is `1234` with 3-attempt lockout protection.
- Supports balance check, validated deposits, bounded withdrawals, PIN change, and last 10 transactions.

## File-Backed Contacts
- Stores records in `data/contacts.txt` using `name|phone|email` pipe format.
- Supports listing sorted alphabetically, searching by name, adding, editing, and deleting.

## Build and Run
```bash
g++ -std=c++17 -Wall -Wextra -o toolkit main.cpp converter.cpp grades.cpp atm.cpp contacts.cpp
./toolkit
./toolkit --self-test
```
