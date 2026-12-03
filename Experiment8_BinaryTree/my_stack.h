#pragma once

#ifndef MY_STACK_H
#define MY_STACK_H

#include <stdexcept>

using namespace std;

template<typename T>
class my_stack
{
private:
    T* arr;
    int stkSize;
    int stkCapacity;
    void resize() {
        T* tmp = arr;
        stkCapacity *= 2;
        arr = new T[stkCapacity];
        for (int i = 0; i < stkSize; i++) {
            arr[i] = move(tmp[i]);
        }
        delete[] tmp;
    }
public:
    my_stack(int _capacity = 50) : stkSize(0), stkCapacity(_capacity) {
        arr = new T[stkCapacity];
    }
    ~my_stack() {
        delete[] arr;
        stkSize = 0;
        stkCapacity = 0;
    }

    my_stack(const my_stack& other) : stkSize(other.stkSize), stkCapacity(other.stkCapacity) {
        arr = new T[stkCapacity];
        for (int i = 0; i < other.stkSize; i++) {
            arr[i] = other.arr[i];
        }
    }

    my_stack& operator= (const my_stack& other) {
        if (this == &other) {
            return *this;
        }
        stkSize = other.stkSize;
        stkCapacity = other.stkCapacity;
        delete[] arr;
        arr = new T[stkCapacity];
        for (int i = 0; i < stkSize; i++) {
            arr[i] = other.arr[i];
        }
        return *this;
    }

    bool empty() {
        return stkSize == 0;
    }
    void push(T val) {
        arr[stkSize++] = val;
        if (stkSize == stkCapacity) {
            resize();
        }
    }
    void pop() {
        if (stkSize == 0) {
            throw out_of_range("栈内没有元素！");
        }
        stkSize--;
    }
    T& top() {
        if (stkSize == 0) {
            throw out_of_range("栈内没有元素！");
        }
        return arr[stkSize - 1];
    }
    const T& top() const {
        if (stkSize == 0) {
            throw out_of_range("栈内没有元素！");
        }
        return arr[stkSize - 1];
    }
};

#endif // MY_STACK_H