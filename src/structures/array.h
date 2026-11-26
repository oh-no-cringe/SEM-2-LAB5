#ifndef ARRAY_H
#define ARRAY_H

#include <stdexcept>

template <class T>
class Array {
private:
    T* data;
    int size = 0;
    int cap = 4;

    void grow() {
        int new_cap = cap * 2;
        T* new_data = new T[new_cap];
        for (int i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        cap = new_cap;
    }

public:
    Array() {
        data = new T[cap];
    }

    ~Array() {
        delete[] data;
    }

    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void push_back(T value) {
        if (size == cap) {
            grow();
        }
        data[size] = value;
        ++size;
    }

    T get(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Нет такого индекса");
        }
        return data[index];
    }

    int length() const {
        return size;
    }
};

#endif
