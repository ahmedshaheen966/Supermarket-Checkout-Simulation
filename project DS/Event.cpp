#include "Event.h"
#include <cstring>

Event::Event(char type, int timestamp)
    : type(type), timestamp(timestamp), customerId(0), customer(nullptr), productId(0),
      price(0), stock(0), quantity(0), sortKey('P'), sortOrder('A')
{
    name[0] = '\0';
    category[0] = '\0';
}

void Event::setName(const char* n)
{
    std::strncpy(name, n, Product::NAME_LEN - 1);
    name[Product::NAME_LEN - 1] = '\0';
}

void Event::setCategory(const char* c)
{
    std::strncpy(category, c, Product::NAME_LEN - 1);
    category[Product::NAME_LEN - 1] = '\0';
}
