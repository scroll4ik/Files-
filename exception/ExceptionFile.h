#ifndef EXCEPTION_FILE_H
#define EXCEPTION_FILE_H

#include "Exception.h"

enum FileErrorCode {
    ERR_FILE_OPEN_WRITE = 101,
    ERR_FILE_OPEN_READ = 102,
    ERR_FILE_WRITE_FAIL = 103,
    ERR_FILE_READ_FAIL = 104
};

class ExceptionFile : public Exception {
private:
    char fileName[MAX_MSG];

public:
    ExceptionFile();
    ExceptionFile(FileErrorCode c, const char* msg, const char* fName = "");
    ExceptionFile(const ExceptionFile& other);
    ~ExceptionFile() override;

    void printError() const override;
};

#endif