#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H


template <typename T>
class DynamicArray {
private:
    T* arr;
    int currentSize;
    int capacity;

    void increaseCapacity() {
        int newCapacity = capacity * 2;
        T* newArr = new T[newCapacity];

        for (int i = 0; i < currentSize; i++) {
            newArr[i] = arr[i];
        }

        delete[] arr;
        arr = newArr;
        capacity = newCapacity;
    }

public:
    DynamicArray() {
        capacity = 2;
        currentSize = 0;
        arr = new T[capacity];
    }

    
    ~DynamicArray() {
        delete[] arr;
    }

    int size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }

    void append(T value) {
        if (currentSize == capacity) {
            increaseCapacity();
        }

        arr[currentSize] = value;
        currentSize++;
    }

    bool getAt(int index, T& result) const {
        if (index < 0 || index >= currentSize) {
            return false;
        }

        result = arr[index];
        return true;
    }

    bool setAt(int index, T value) {
        if (index < 0 || index >= currentSize) {
            return false;
        }

        arr[index] = value;
        return true;
    }

    bool removeAt(int index) {
        if (index < 0 || index >= currentSize) {
            return false;
        }

        for (int i = index; i < currentSize - 1; i++) {
            arr[i] = arr[i + 1];
        }

        currentSize--;
        return true;
    }
};

#endif
