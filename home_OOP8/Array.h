#ifndef ARRAY_H
#define ARRAY_H

#include <stdexcept>

template <typename T>
class Array {
private:
    T* data;
    int size;
    int capacity;
    int grow;

public:

    Array(int initialSize = 0, int growValue = 1)
        : size(initialSize), capacity(initialSize), grow(growValue)
    {
        if (capacity < 0) capacity = 0;
        data = (capacity > 0) ? new T[capacity] : nullptr;
    }

    ~Array() {
        delete[] data;
    }

    int GetSize() const { return size; }

    void SetSize(int newSize, int newGrow = -1) {
        if (newSize < 0)
            throw std::invalid_argument("Size cannot be negative");

        if (newGrow > 0)
            grow = newGrow;

        if (newSize <= capacity) {
            size = newSize;
            return;
        }

        int newCapacity = capacity;
        while (newCapacity < newSize)
            newCapacity += grow;

        T* newData = new T[newCapacity];
        for (int i = 0; i < size; i++)
            newData[i] = data[i];

        delete[] data;
        data = newData;
        capacity = newCapacity;
        size = newSize;
    }

    int GetUpperBound() const {
        return (size == 0) ? -1 : size - 1;
    }

    bool IsEmpty() const {
        return size == 0;
    }

    void FreeExtra() {
        if (capacity == size)
            return;

        T* newData = (size > 0) ? new T[size] : nullptr;

        for (int i = 0; i < size; i++)
            newData[i] = data[i];

        delete[] data;
        data = newData;
        capacity = size;
    }

    void RemoveAll() {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    T& GetAt(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    void SetAt(int index, const T& value) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        data[index] = value;
    }

    T& operator[](int index) {
        return GetAt(index);
    }

    void Add(const T& value) {
        SetSize(size + 1);
        data[size - 1] = value;
    }

    T* GetData() {
        return data;
    }

    void InsertAt(const T& value, int index) {
        if (index < 0 || index > size)
            throw std::out_of_range("Index out of range");

        SetSize(size + 1);

        for (int i = size - 1; i > index; i--)
            data[i] = data[i - 1];

        data[index] = value;
    }

    void RemoveAt(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");

        for (int i = index; i < size - 1; i++)
            data[i] = data[i + 1];

        size--;
    }
};

#endif
