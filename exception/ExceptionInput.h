#ifndef EXCEPTION_INPUT_H
#define EXCEPTION_INPUT_H

#include "Exception.h"

enum InputErrorCode {
    ERR_INPUT_EMPTY = 1,
    ERR_INPUT_ONLY_LETTERS = 2,
    ERR_INPUT_MIXED_LANG = 3,
    ERR_INPUT_NOT_NUMBER = 4,
    ERR_INPUT_NON_DIGIT = 5,
    ERR_INPUT_EXTRA_CHARS = 6,
    ERR_INPUT_PARSE_FAIL = 7,
    ERR_INPUT_OVERFLOW = 8,
    ERR_INPUT_MULTIPLE_DOTS = 9,
    ERR_INPUT_INT_RANGE = 10,
    ERR_INPUT_DOUBLE_RANGE = 11
};

class ExceptionInput : public Exception {
private:
    char badInput[MAX_MSG];

public:
    ExceptionInput();
    ExceptionInput(InputErrorCode c, const char* msg, const char* inputStr = "");
    ExceptionInput(const ExceptionInput& other);
    ~ExceptionInput() override;

    void printError() const override;
};

#endif