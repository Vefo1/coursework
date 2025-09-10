// Validation.h
#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

// --- Function Declarations for Validation ---

// Checks if a passport number is in the format "NNNN-NNNNNN"
bool isValidPassportFormat(const std::string& passport);

// Checks if a room number is in the format "ANNN" (A = L,P,O,M)
bool isValidRoomNumberFormat(const std::string& roomNumber);

// Checks if a date string is in the format "YYYY-MM-DD"
bool isValidDateFormat(const std::string& date);

// Prompts the user for a non-empty string
std::string getNonEmptyString(const std::string& prompt);

// Prompts the user for an integer within a specified range
int getIntegerInRange(const std::string& prompt, int min, int max);

// Prompts the user for a string matching a specific format validator
std::string getValidatedString(const std::string& prompt, bool (*validator)(const std::string&));

#endif // VALIDATION_H