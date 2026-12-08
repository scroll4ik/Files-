#ifndef SAFE_INPUT_H
#define SAFE_INPUT_H

#include <string>
#include "ExceptionInput.h"

int parseIntStrict(const std::string& str);

std::string inputOnlyLetters(const std::string& prompt);
int inputInt(const std::string& prompt);
int inputInt(const std::string& prompt, int minVal, int maxVal);
double inputDouble(const std::string& prompt, double minVal, double maxVal);


#endif