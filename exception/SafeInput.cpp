#include "SafeInput.h"
#include <iostream>
#include <cctype>
#include <stdexcept>

int parseIntStrict(const std::string& str) {
    if (str.empty()) {
        throw ExceptionInput(ERR_INPUT_EMPTY, "Input cannot be empty.", "");
    }
    for (size_t i = 0; i < str.length(); i++) {
        if (i == 0 && (str[i] == '-' || str[i] == '+')) {
            if (str.length() == 1) {
                throw ExceptionInput(ERR_INPUT_NOT_NUMBER, "Not a valid integer (sign only).", str.c_str());
            }
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(str[i]))) {
            throw ExceptionInput(ERR_INPUT_NON_DIGIT, "Integer must contain digits only.", str.c_str());
        }
    }

    try {
        size_t pos = 0;
        int val = std::stoi(str, &pos);
        if (pos != str.length()) {
            throw ExceptionInput(ERR_INPUT_EXTRA_CHARS, "Extra characters in integer.", str.c_str());
        }
        return val;
    }
    catch (const std::invalid_argument&) {
        throw ExceptionInput(ERR_INPUT_PARSE_FAIL, "Failed to parse integer (std::stoi).", str.c_str());
    }
    catch (const std::out_of_range&) {
        throw ExceptionInput(ERR_INPUT_OVERFLOW, "Integer is out of type range.", str.c_str());
    }
}

std::string inputOnlyLetters(const std::string& prompt) {
    while (true) {
        try {
            std::cout << prompt;
            std::string input;
            std::getline(std::cin, input);

            if (input.empty()) {
                throw ExceptionInput(ERR_INPUT_EMPTY, "Input cannot be empty.", "");
            }

            bool hasEng = false;
            bool hasRus = false;

            for (size_t i = 0; i < input.length(); i++) {
                unsigned char uc = static_cast<unsigned char>(input[i]);
                if ((uc >= 'a' && uc <= 'z') || (uc >= 'A' && uc <= 'Z')) {
                    hasEng = true;
                }
                else if (uc >= 128) {
                    hasRus = true;
                }
                else {
                    throw ExceptionInput(ERR_INPUT_ONLY_LETTERS, "Only letters allowed (no digits, spaces or symbols).", input.c_str());
                }
            }

            if (hasEng && hasRus) {
                throw ExceptionInput(ERR_INPUT_MIXED_LANG, "Use only English OR only Russian letters (do not mix).", input.c_str());
            }

            return input;
        }
        catch (const ExceptionInput& e) {
            e.printError();
            std::cout << "Please try again.\n";
        }
    }
}

int inputInt(const std::string& prompt) {
    while (true) {
        try {
            std::cout << prompt;
            std::string input;
            std::getline(std::cin, input);
            return parseIntStrict(input);
        }
        catch (const ExceptionInput& e) {
            e.printError();
            std::cout << "Please try again.\n";
        }
    }
}

int inputInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        try {
            std::cout << prompt;
            std::string input;
            std::getline(std::cin, input);

            int val = parseIntStrict(input);
            if (val < minVal || val > maxVal) {
                throw ExceptionInput(ERR_INPUT_INT_RANGE, "Integer is out of allowed range.", input.c_str());
            }
            return val;
        }
        catch (const ExceptionInput& e) {
            e.printError();
            std::cout << "Allowed range: [" << minVal << " .. " << maxVal << "]. Try again.\n";
        }
    }
}

double inputDouble(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        try {
            std::cout << prompt;
            std::string input;
            std::getline(std::cin, input);

            if (input.empty()) {
                throw ExceptionInput(ERR_INPUT_EMPTY, "Input cannot be empty.", "");
            }

            bool dotFound = false;
            size_t start = (input[0] == '-' || input[0] == '+') ? 1 : 0;
            if (input.length() == start) {
                throw ExceptionInput(ERR_INPUT_NOT_NUMBER, "Not a valid number.", input.c_str());
            }

            for (size_t i = start; i < input.length(); i++) {
                if (input[i] == '.') {
                    if (dotFound) throw ExceptionInput(ERR_INPUT_MULTIPLE_DOTS, "Multiple dots in floating number.", input.c_str());
                    dotFound = true;
                }
                else if (!std::isdigit(static_cast<unsigned char>(input[i]))) {
                    throw ExceptionInput(ERR_INPUT_NON_DIGIT, "Number must contain digits and at most one dot.", input.c_str());
                }
            }

            size_t pos = 0;
            double val = std::stod(input, &pos);
            if (pos != input.length()) {
                throw ExceptionInput(ERR_INPUT_EXTRA_CHARS, "Extra characters in number.", input.c_str());
            }

            if (val < minVal || val > maxVal) {
                throw ExceptionInput(ERR_INPUT_DOUBLE_RANGE, "Double value is out of allowed range.", input.c_str());
            }
            return val;
        }
        catch (const std::invalid_argument&) {
            ExceptionInput(ERR_INPUT_PARSE_FAIL, "Failed to parse double (std::stod).", "").printError();
            std::cout << "Please try again.\n";
        }
        catch (const std::out_of_range&) {
            ExceptionInput(ERR_INPUT_OVERFLOW, "Double value overflow.", "").printError();
            std::cout << "Please try again.\n";
        }
        catch (const ExceptionInput& e) {
            e.printError();
            std::cout << "Please try again.\n";
        }
    }
}

    