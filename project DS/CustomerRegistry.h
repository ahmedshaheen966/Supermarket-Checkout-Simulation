// CustomerRegistry.h
#pragma once
#include "Customer.h"

class CustomerRegistry {
private:
    struct Node {
        int id;
        Customer* customer;
        Node* next;
    };

    Node** table;     // array من pointers (كل خانة = بداية لِست)
    int capacity;     // عدد الجرادل
    int count;        // عدد الزباين

    // دالة الـ Hash
    int hash(int id) {
        return id % capacity;
    }

    // لما الجدول يزحم نكبّره ونوزع الـ Nodes من جديد
    void rehash() {
        int oldCap = capacity;
        Node** oldTable = table;

        capacity = capacity * 2 + 1;
        table = new Node*[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = NULL;
        }

        for (int i = 0; i < oldCap; i++) {
            Node* cur = oldTable[i];
            while (cur != NULL) {
                Node* nextNode = cur->next;     // نحفظ الجاي قبل ما نغير
                int h = hash(cur->id);
                cur->next = table[h];           // ننقل الـ Node (مش بنعمل نسخة)
                table[h] = cur;
                cur = nextNode;
            }
        }
        delete[] oldTable;
    }

public:
    CustomerRegistry() {
        capacity = 101;
        count = 0;
        table = new Node*[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = NULL;
        }
    }

    // الـ Registry هو المالك: بيمسح كل Customer مرة واحدة بس
    ~CustomerRegistry() {
        for (int i = 0; i < capacity; i++) {
            Node* cur = table[i];
            while (cur != NULL) {
                Node* nextNode = cur->next;
                delete cur->customer;
                delete cur;
                cur = nextNode;
            }
        }
        delete[] table;
    }

    // دور على زبون بالـ ID - O(1) متوسط
    Customer* find(int id) {
        Node* cur = table[hash(id)];
        while (cur != NULL) {
            if (cur->id == id) {
                return cur->customer;
            }
            cur = cur->next;
        }
        return NULL;
    }

    // ضيف زبون - O(1) متوسط
    bool insert(Customer* c) {
        if (find(c->getID()) != NULL) {
            return false;              // الـ ID مكرر
        }
        if (count * 4 >= capacity * 3) {   // لو الجدول اتملى 75%
            rehash();
        }
        Node* newNode = new Node;
        newNode->id = c->getID();
        newNode->customer = c;
        int h = hash(newNode->id);
        newNode->next = table[h];      // نضيف في أول اللِست
        table[h] = newNode;
        count++;
        return true;
    }

    int size() { return count; }
};