#ifndef LINKED_LIST_H
#define LINKED_LIST_H



template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;

        Node(T value) {
            data = value;
            next = nullptr;
        }
    };

    Node* head;
    int listSize;

public:
    LinkedList() {
        head = nullptr;
        listSize = 0;
    }

  
    ~LinkedList() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return listSize;
    }

    void insertAtBeginning(T value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        listSize++;
    }

    void insertAtEnd(T value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }

        listSize++;
    }

    bool getAt(int index, T& result) const {
        if (index < 0 || index >= listSize) {
            return false;
        }

        Node* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }

        result = current->data;
        return true;
    }

    bool removeAt(int index) {
        if (index < 0 || index >= listSize) {
            return false;
        }

        Node* nodeToDelete;

        if (index == 0) {
            nodeToDelete = head;
            head = head->next;
        } else {
            Node* previous = head;
            for (int i = 0; i < index - 1; i++) {
                previous = previous->next;
            }

            nodeToDelete = previous->next;
            previous->next = nodeToDelete->next;
        }

        delete nodeToDelete;
        listSize--;
        return true;
    }

    void clear() {
        while (head != nullptr) {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }
        listSize = 0;
    }
};

#endif
