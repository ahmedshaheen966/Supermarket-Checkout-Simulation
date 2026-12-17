// STAND-IN for Shahin T7  Event base class
#ifndef EVENT_H
#define EVENT_H
class Event {
public:
    int ts;
    Event(int ts) : ts(ts) {}
    virtual ~Event() {}
    virtual void execute() = 0;
};
#endif
