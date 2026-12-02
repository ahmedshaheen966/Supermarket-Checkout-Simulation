// Stack.h
#pragma once

template <typename T>
class Stack {
private:
    // Node واحدة في الـ Stack
    struct Node {
        T data;        // الداتا
        Node* next;    // pointer للـ Node اللي تحتها
    };

    Node* top;         // أول عنصر (فوق)
    int count;         // عدد العناصر

public:
    Stack() {
        top = NULL;
        count = 0;
    }

    ~Stack() {
        T temp;
        while (pop(temp)) { }      // نفضّي الـ Stack
    }

    // push: نضيف فوق - O(1)
    void push(T value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = top;       // الجديدة تشاور على القديمة
        top = newNode;             // الجديدة بقت فوق
        count++;
    }

    // pop: نشيل من فوق - O(1)
    bool pop(T& result) {
        if (top == NULL) {
            return false;          // الـ Stack فاضي
        }
        Node* temp = top;
        result = temp->data;
        top = top->next;
        delete temp;
        count--;
        return true;
    }

    // peek: نبص على فوق من غير ما نشيل - O(1)
    bool peek(T& result) {
        if (top == NULL) {
            return false;
        }
        result = top->data;
        return true;
    }

    bool isEmpty() { return count == 0; }
    int size() { return count; }
};