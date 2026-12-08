#ifndef CIRCULAR_LIST_H
#define CIRCULAR_LIST_H

#include <iostream>
#include <iomanip>
#include <string>
#include "ExceptionContainer.h"

using namespace std;

template <typename T>
class Node {
public:
    T data;
    Node* next;
    Node(T val) : data(val), next(nullptr) {}
};

template <typename T>
class CircularList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
    CircularList();
    ~CircularList();

    void add(T item);
    void remove(int index);
    T search(int index) const;
    void searchByBrand(const string& targetBrand, CircularList<T>& results) const;
    void clear();
    int getSize() const;
    bool isEmpty() const;
};

#include "CircularList.cpp"
#endif  