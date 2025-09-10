#include "Validation.h"
#include <iostream>
#include <regex>
#include <limits>

bool isValidPassportFormat(const std::string& passport) {
    const std::regex pattern(R"(\d{4}-\d{6})");
    return std::regex_match(passport, pattern);
}

bool isValidRoomNumberFormat(const std::string& roomNumber) {
    const std::regex pattern(R"([LOMP]\d{3})");
    return std::regex_match(roomNumber, pattern);
}

bool isValidDateFormat(const std::string& date) {
    const std::regex pattern(R"(\d{4}-\d{2}-\d{2})");
    if (!std::regex_match(date, pattern)) {
        return false;
    }

    try {
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));

        if (year < 1900 || year > 2100) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;

        if (month == 2) { // February
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (isLeap) {
                return day <= 29;
            } else {
                return day <= 28;
            }
        } else if (month == 4 || month == 6 || month == 9 || month == 11) { 
            return day <= 30;
        }

        return true; 
    } catch (const std::out_of_range& oor) {
        return false; // Conversion to int failed
    }
}

std::string getNonEmptyString(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (!input.empty()) {
            return input;
        }
        std::cout << "Input cannot be empty. Please try again." << std::endl;
    }
}

int getIntegerInRange(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.good() && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number between " << min << " and " << max << "." << std::endl;
    }
}

std::string getValidatedString(const std::string& prompt, bool (*validator)(const std::string&)) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (validator(input)) {
            return input;
        }
        std::cout << "Invalid format. Please try again." << std::endl;
    }
}