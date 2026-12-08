#include "ExceptionContainer.h"

ExceptionContainer::ExceptionContainer()
    : Exception(ERR_CONT_EMPTY, "Container error"), badIndex(-1) {
}

ExceptionContainer::ExceptionContainer(ContainerErrorCode c, const char* msg, int idx)
    : Exception(static_cast<int>(c), msg), badIndex(idx) {
}

ExceptionContainer::ExceptionContainer(const ExceptionContainer& other)
    : Exception(other), badIndex(other.badIndex) {
}

ExceptionContainer::~ExceptionContainer() {}

void ExceptionContainer::printError() const {
    Exception::printError(); // Вызов родительского метода вывода сообщения
    if (badIndex != -1) {
        std::cerr << "  -> Invalid index: " << badIndex << std::endl;
    }
}