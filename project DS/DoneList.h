// DoneList.h
#pragma once
#include "Customer.h"
#include "MergeSort.h"

// دالة المقارنة: FT الأول، بعدين عدد الـ Items، بعدين الـ ID
bool customerIsBefore(Customer* a, Customer* b) {
    if (a->getFT() != b->getFT()) {
        return a->getFT() < b->getFT();
    }
    if (a->getItems() != b->getItems()) {
        return a->getItems() < b->getItems();
    }
    return a->getID() < b->getID();
}

template <typename T>
class DoneList {
private:
    T** data;       // array من pointers
    int count;
    int capacity;

    void grow() {
        int newCap = capacity * 2;
        T** bigger = new T*[newCap];
        for (int i = 0; i < count; i++) {
            bigger[i] = data[i];
        }
        delete[] data;
        data = bigger;
        capacity = newCap;
    }

public:
    DoneList() {
        capacity = 16;
        count = 0;
        data = new T*[capacity];
    }

    ~DoneList() {
        delete[] data;       // بنمسح الـ array بس، مش الزباين
    }

    // أضف زبون خلّص - O(1) amortized
    void add(T* p) {
        if (count == capacity) {
            grow();
        }
        data[count] = p;
        count++;
    }

    int size() { return count; }
    T* getAt(int index) { return data[index]; }

    // رتب القايمة قبل الطباعة في الـ output
    void sortForOutput() {
        mergeSort(data, count, customerIsBefore);
    }
};