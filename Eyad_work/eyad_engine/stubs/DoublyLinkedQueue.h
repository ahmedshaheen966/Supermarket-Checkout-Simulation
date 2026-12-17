// STAND-IN for Ahmed T2  DoublyLinkedQueue<T>
#ifndef DLQ_H
#define DLQ_H
#include <cstddef>
template <typename T>
class DoublyLinkedQueue {
    struct Node { T item; Node* next; Node* prev; Node(const T& i) : item(i), next(NULL), prev(NULL) {} };
    Node* head; Node* tail; int count;
    DoublyLinkedQueue(const DoublyLinkedQueue&); DoublyLinkedQueue& operator=(const DoublyLinkedQueue&);
public:
    DoublyLinkedQueue() : head(NULL), tail(NULL), count(0) {}
    ~DoublyLinkedQueue() { T t; while (dequeue(t)) {} }
    bool isEmpty() const { return count == 0; }
    int  getCount() const { return count; }
    bool enqueue(const T& x) {
        Node* n = new Node(x); n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n; ++count; return true;
    }
    bool dequeue(T& out) {
        if (!head) return false;
        Node* n = head; out = n->item; head = n->next;
        if (head) head->prev = NULL; else tail = NULL;
        delete n; --count; return true;
    }
    bool remove(const T& x) {
        for (Node* n = head; n; n = n->next) if (n->item == x) {
            if (n->prev) n->prev->next = n->next; else head = n->next;
            if (n->next) n->next->prev = n->prev; else tail = n->prev;
            delete n; --count; return true; }
        return false;
    }
    T itemAt(int i) const { Node* n = head; while (i-- > 0) n = n->next; return n->item; }
};
#endif
