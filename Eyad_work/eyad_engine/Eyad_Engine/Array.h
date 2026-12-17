// STAND-IN for Ahmed N1  Array<T>
#ifndef ARRAY_H
#define ARRAY_H
template <typename T>
class Array {
    T* data; int capacity; int used;
    Array(const Array&); Array& operator=(const Array&);
public:
    Array(int cap) : data(new T[cap]), capacity(cap), used(0) {}
    ~Array() { delete[] data; }
    bool add(const T& x) { if (used == capacity) return false; data[used++] = x; return true; }
    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }
    int size() const { return used; }
};
#endif
