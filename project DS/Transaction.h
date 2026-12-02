#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "DynamicArray.h"
#include "Customer.h"

// One accepted line of a transaction.
struct TransactionLine
{
    int productId;
    int quantity;       // accepted quantity
    int unitPrice;      // price at the moment the service started
    TransactionLine() : productId(0), quantity(0), unitPrice(0) {}
    TransactionLine(int p, int q, int u) : productId(p), quantity(q), unitPrice(u) {}
};

// Created at a customer's Finish Time. Kept on the history stack until undone.
class Transaction
{
private:
    int number;                 // sequence number starting from 1
    Customer* customer;         // shared pointer, never copied
    int counterNumber;
    int finishTime;
    int total;
    DynamicArray<TransactionLine> lines;

public:
    Transaction(int number, Customer* customer, int counterNumber, int finishTime);

    void addLine(int productId, int quantity, int unitPrice);

    int getNumber() const { return number; }
    Customer* getCustomer() const { return customer; }
    int getCustomerId() const { return customer->getId(); }
    int getCounterNumber() const { return counterNumber; }
    int getFinishTime() const { return finishTime; }
    int getTotal() const { return total; }
    int getLineCount() const { return lines.size(); }
    const TransactionLine& getLine(int i) const { return lines[i]; }
};

#endif
