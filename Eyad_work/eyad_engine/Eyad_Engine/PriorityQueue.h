// STAND-IN for Ahmed T3  PriorityQueue<T>  (sorted linked list, comparator + remove)
#ifndef PQ_H
#define PQ_H
#include <cstddef>
template <typename T>
class PriorityQueue {
    struct Node { T item; Node* next; Node(const T& i) : item(i), next(NULL) {} };
    Node* head; int count; bool (*before)(const T&, const T&);
    PriorityQueue(const PriorityQueue&); PriorityQueue& operator=(const PriorityQueue&);
public:
    PriorityQueue(bool (*cmp)(const T&, const T&)) : head(NULL), count(0), before(cmp) {}
    ~PriorityQueue() { T t; while (dequeue(t)) {} }
    bool isEmpty() const { return count == 0; }
    T itemAt(int i) const { Node* n = head; while (i-- > 0) n = n->next; return n->item; }   // i-th in priority order
    int  getCount() const { return count; }
    bool enqueue(const T& x) {
        Node* n = new Node(x);
        if (!head || before(x, head->item)) { n->next = head; head = n; }
        else { Node* p = head; while (p->next && !before(x, p->next->item)) p = p->next; n->next = p->next; p->next = n; }
        ++count; return true;
    }
    bool dequeue(T& out) { if (!head) return false; Node* n = head; out = n->item; head = n->next; delete n; --count; return true; }
    bool remove(const T& x) {
        Node** pp = &head;
        while (*pp) { if ((*pp)->item == x) { Node* d = *pp; *pp = d->next; delete d; --count; return true; } pp = &(*pp)->next; }
        return false;
    }
};
#endif
