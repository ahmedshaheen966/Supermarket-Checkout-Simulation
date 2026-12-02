// Data Structures used in this module:
// -  DynamicArray<CheckoutCounter*> for counters
// -  DynamicArray<Product*> for initial products
// -  LinkedQueue<EventData*> for chronological events (TS ascending)

#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <iostream>

struct CartLine {
    int productId;
    int quantity;
};

struct EventData {
    char type;          // C, L, U, A, D, M, R, F, G, O, Z
    int timestamp;      // TS

    // Customer events
    char customerType;  // R or E (for C)
    int customerId;     // ID (for C, L, U)
    int cartCount;      // K (for C)
    CartLine* cart;     // dynamic array of K lines (for C)

    // Product events
    int productId;      // PID (for A, D, M, R, F)
    std::string name;     // NAME (for A, G)
    std::string category; // CATEGORY (for A)
    int price;          // PRICE (for A, M)
    int stock;          // STOCK (for A, M)
    int qty;            // QTY (for R)
    char sortKey;       // P or S (for O)
    char sortOrder;     // A or D (for O)

    EventData()
        : type('\0'), timestamp(0), customerType('\0'), customerId(0),
        cartCount(0), cart(nullptr), productId(0), name(""), category(""),
        price(0), stock(0), qty(0), sortKey('\0'), sortOrder('\0') {
    }
};

struct SimulationConfig {
    int numCounters;
    int payDuration;
    int bagDuration;
    int expressPerItem;
    int standardPerItem;
    int autoEscalateLimit;
    int initialProductsCount;
    int eventsCount;

    SimulationConfig()
        : numCounters(0), payDuration(0), bagDuration(0),
        expressPerItem(0), standardPerItem(0), autoEscalateLimit(0),
        initialProductsCount(0), eventsCount(0) {
    }
};

// Temporary/stub definitions for standalone testing until teammates' headers are integrated
template <typename T>
class DynamicArray {
private:
    T* data;
    int size;
    int capacity;

    void resize(int newCap) {
        T* next = new T[newCap];
        for (int i = 0; i < size; ++i) {
            next[i] = data[i];
        }
        delete[] data;
        data = next;
        capacity = newCap;
    }

public:
    DynamicArray() : data(nullptr), size(0), capacity(0) {}

    ~DynamicArray() {
        delete[] data;
    }

    void pushBack(const T& val) {
        if (size == capacity) {
            resize(capacity == 0 ? 4 : capacity * 2);
        }
        data[size++] = val;
    }

    int getSize() const { return size; }
    T operator[](int idx) const { return data[idx]; }
};

template <typename T>
class LinkedQueue {
private:
    struct Node {
        T value;
        Node* next;
        Node(const T& v) : value(v), next(nullptr) {}
    };
    Node* head;
    Node* tail;

public:
    LinkedQueue() : head(nullptr), tail(nullptr) {}

    ~LinkedQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    bool isEmpty() const { return head == nullptr; }

    void enqueue(const T& val) {
        Node* n = new Node(val);
        if (tail == nullptr) {
            head = tail = n;
        }
        else {
            tail->next = n;
            tail = n;
        }
    }

    T front() const { return head->value; }

    void dequeue() {
        if (isEmpty()) return;
        Node* temp = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete temp;
    }
};

class CheckoutCounter {
public:
    int id;
    char type;
    int openTime;
    int breakAfter;
    int breakDuration;

    CheckoutCounter(int id, char type, int openTime, int breakAfter, int breakDuration)
        : id(id), type(type), openTime(openTime),
        breakAfter(breakAfter), breakDuration(breakDuration) {
    }
};

class Product {
public:
    int id;
    std::string name;
    std::string category;
    int price;
    int stock;

    Product(int id, const std::string& name, const std::string& category, int price, int stock)
        : id(id), name(name), category(category), price(price), stock(stock) {
    }
};

class FileManager {
private:
    static bool isValidInt(const std::string& token, int& outVal);
    static void freeEventCarts(LinkedQueue<EventData*>& eventsQueue);

public:
    static bool loadInputFile(
        const std::string& filePath,
        SimulationConfig& config,
        DynamicArray<CheckoutCounter*>& counters,
        DynamicArray<Product*>& initialProducts,
        LinkedQueue<EventData*>& eventsQueue
    );
};

#endif