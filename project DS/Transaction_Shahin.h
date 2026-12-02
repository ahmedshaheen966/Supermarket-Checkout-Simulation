// Transaction.h
#pragma once

// سطر واحد في الفاتورة
struct TransactionLine {
    int productID;
    int quantity;
    int unitPrice;
};

class Transaction {
private:
    int number;            // رقم الـ transaction
    int customerID;
    int counterID;
    int finishTime;
    int total;             // إجمالي الفاتورة

    TransactionLine* lines;   // array ديناميك
    int lineCount;            // عدد السطور الحالي
    int capacity;             // حجم الـ array

    // نكبّر الـ array للضعف لما يمتلي
    void grow() {
        int newCap = capacity * 2;
        TransactionLine* bigger = new TransactionLine[newCap];
        for (int i = 0; i < lineCount; i++) {
            bigger[i] = lines[i];
        }
        delete[] lines;
        lines = bigger;
        capacity = newCap;
    }

public:
    Transaction(int number, int customerID, int counterID, int finishTime) {
        this->number = number;
        this->customerID = customerID;
        this->counterID = counterID;
        this->finishTime = finishTime;
        total = 0;
        capacity = 4;
        lineCount = 0;
        lines = new TransactionLine[capacity];
    }

    ~Transaction() {
        delete[] lines;
    }

    // نضيف سطر للفاتورة
    void addLine(int productID, int quantity, int unitPrice) {
        if (lineCount == capacity) {
            grow();
        }
        lines[lineCount].productID = productID;
        lines[lineCount].quantity = quantity;
        lines[lineCount].unitPrice = unitPrice;
        lineCount++;
        total = total + quantity * unitPrice;   // Bill = مجموع (كمية × سعر)
    }

    // Getters
    int getNumber() { return number; }
    int getCustomerID() { return customerID; }
    int getCounterID() { return counterID; }
    int getFinishTime() { return finishTime; }
    int getTotal() { return total; }
    int getLineCount() { return lineCount; }

    TransactionLine getLine(int index) { return lines[index]; }
};