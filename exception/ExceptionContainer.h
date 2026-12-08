#ifndef EXCEPTION_CONTAINER_H
#define EXCEPTION_CONTAINER_H

#include "Exception.h"

enum ContainerErrorCode {
    ERR_CONT_EMPTY = 201,
    ERR_CONT_OUT_OF_RANGE = 202,
    ERR_CONT_NOT_FOUND = 203
};

class ExceptionContainer : public Exception {
private:
    int badIndex;

public:
    ExceptionContainer();
    ExceptionContainer(ContainerErrorCode c, const char* msg, int idx = -1);
    ExceptionContainer(const ExceptionContainer& other);
    ~ExceptionContainer() override;

    void printError() const override;
};

#endif