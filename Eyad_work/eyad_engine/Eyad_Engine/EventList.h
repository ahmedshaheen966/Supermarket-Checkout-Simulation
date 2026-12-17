// STAND-IN for Shahin  events list (queue of Event*, already sorted by time)
#ifndef EVENTLIST_H
#define EVENTLIST_H
#include "Event.h"
#include "DoublyLinkedQueue.h"
class EventList {
    DoublyLinkedQueue<Event*> q;
public:
    ~EventList() { Event* e; while (q.dequeue(e)) delete e; }
    void add(Event* e) { q.enqueue(e); }
    int  destroyAll() { int n = 0; Event* e; while (q.dequeue(e)) { delete e; ++n; } return n; }   // T24
    bool isEmpty() const { return q.isEmpty(); }
    int  nextTimestamp() const { return q.itemAt(0)->ts; }
    Event* dequeue() { Event* e = NULL; q.dequeue(e); return e; }
};
#endif
