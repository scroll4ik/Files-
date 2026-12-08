#include "ExceptionInput.h"

ExceptionInput::ExceptionInput() : Exception(ERR_INPUT_EMPTY, "Input error") {
    badInput[0] = '\0';
}

ExceptionInput::ExceptionInput(InputErrorCode c, const char* msg, const char* inputStr)
    : Exception(static_cast<int>(c), msg) {
    copyStr(badInput, inputStr, MAX_MSG);
}

ExceptionInput::ExceptionInput(const ExceptionInput& other)
    : Exception(other) {
    copyStr(badInput, other.badInput, MAX_MSG);
}

ExceptionInput::~ExceptionInput() {}

void ExceptionInput::printError() const {
    Exception::printError(); // Вызов родительского виртуального метода
    if (badInput[0] != '\0') {
        std::cerr << "  -> Invalid input: '" << badInput << "'" << std::endl;
    }
}