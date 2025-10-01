#include <iostream>

class DoubleLinkedList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size;

public:
    DoubleLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~DoubleLinkedList() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void push_back(int val) {
        Node* n = new Node(val);
        if (!tail) {
            head = tail = n;
        } 
        
        else {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
        ++size;
    }

    void push_front(int val) {
        Node* n = new Node(val);
        if (!head) {
            head = tail = n;
        } 
        
        else {
            n->next = head;
            head->prev = n;
            head = n;
        }
        ++size;
    }

    void pop_back() {
        if (!tail) return;
        Node* tmp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete tmp;
        --size;
    }

    void pop_front() {
        if (!head) return;
        Node* tmp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete tmp;
        --size;
    }

    void insert(size_t pos, int val) {
        if (pos >= size) { 
            push_back(val); 
            return; 
        }

        if (pos == 0) { 
            push_front(val); 
            return; 
        }

        Node* cur = head;
        for (size_t i = 0; i < pos; ++i) cur = cur->next;

        Node* n = new Node(val);
        n->prev = cur->prev;
        n->next = cur;
        cur->prev->next = n;
        cur->prev = n;
        ++size;
    }

    void erase(size_t pos) {
        if (pos >= size) return;
        Node* cur = head;
        for (size_t i = 0; i < pos; ++i) cur = cur->next;

        if (cur->prev) cur->prev->next = cur->next;
        else head = cur->next;

        if (cur->next) cur->next->prev = cur->prev;
        else tail = cur->prev;

        delete cur;
        --size;
    }

    int find(int val) const {
        Node* cur = head;
        size_t idx = 0;
        while (cur) {
            if (cur->data == val) return static_cast<int>(idx);
            cur = cur->next;
            ++idx;
        }
        return -1;
    }
};