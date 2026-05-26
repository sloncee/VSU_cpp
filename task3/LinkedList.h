#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        Node(const T& value);
    };

    Node* head;
    Node* tail;
    size_t count;

public:
    LinkedList();
    LinkedList(const LinkedList& other);
    LinkedList& operator=(const LinkedList& other);
    ~LinkedList();

    void pushFront(const T& value);
    void pushBack(const T& value);
    void popFront();
    void popBack();

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    size_t size() const;
    bool empty() const;
    void clear();

    class Iterator {
    private:
        Node* current;
    public:
        Iterator(Node* node = nullptr);
        T& operator*();
        const T& operator*() const;
        Iterator& operator++();
        Iterator operator++(int);
        Iterator& operator--();
        Iterator operator--(int);
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

        friend class LinkedList;
    };

    Iterator begin();
    Iterator end();

    void insert(Iterator pos, const T& value);
    void erase(Iterator pos);
};

#include "LinkedList.hpp"

#endif