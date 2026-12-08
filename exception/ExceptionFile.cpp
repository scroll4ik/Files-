#include "ExceptionFile.h"

ExceptionFile::ExceptionFile() : Exception(ERR_FILE_OPEN_READ, "File error") {
    fileName[0] = '\0';
}

ExceptionFile::ExceptionFile(FileErrorCode c, const char* msg, const char* fName)
    : Exception(static_cast<int>(c), msg) {
    copyStr(fileName, fName, MAX_MSG);
}

ExceptionFile::ExceptionFile(const ExceptionFile& other)
    : Exception(other) {
    copyStr(fileName, other.fileName, MAX_MSG);
}

ExceptionFile::~ExceptionFile() {}

void ExceptionFile::printError() const {
    Exception::printError(); // Вызов родительского метода вывода сообщения
    if (fileName[0] != '\0') {
        std::cerr << "  -> File name: '" << fileName << "'" << std::endl;
    }
}