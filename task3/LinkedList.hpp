#ifndef LINKED_LIST_IMPL_H
#define LINKED_LIST_IMPL_H

#include "LinkedList.h"
#include <stdexcept>

template <typename T>
LinkedList<T>::Node::Node(const T& value)
    : data(value), prev(nullptr), next(nullptr) {
}

template <typename T>
LinkedList<T>::Iterator::Iterator(Node* node) : current(node) {}

template <typename T>
T& LinkedList<T>::Iterator::operator*() {
    return current->data;
}

template <typename T>
const T& LinkedList<T>::Iterator::operator*() const {
    return current->data;
}

template <typename T>
typename LinkedList<T>::Iterator& LinkedList<T>::Iterator::operator++() {
    if (current) current = current->next;
    return *this;
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::Iterator::operator++(int) {
    Iterator temp = *this;
    if (current) current = current->next;
    return temp;
}

template <typename T>
typename LinkedList<T>::Iterator& LinkedList<T>::Iterator::operator--() {
    if (current) current = current->prev;
    return *this;
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::Iterator::operator--(int) {
    Iterator temp = *this;
    if (current) current = current->prev;
    return temp;
}

template <typename T>
bool LinkedList<T>::Iterator::operator==(const Iterator& other) const {
    return current == other.current;
}

template <typename T>
bool LinkedList<T>::Iterator::operator!=(const Iterator& other) const {
    return current != other.current;
}

template <typename T>
LinkedList<T>::LinkedList() : head(nullptr), tail(nullptr), count(0) {}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) {
    Node* current = other.head;
    while (current) {
        pushBack(current->data);
        current = current->next;
    }
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other) {
    if (this != &other) {
        clear();
        Node* current = other.head;
        while (current) {
            pushBack(current->data);
            current = current->next;
        }
    }
    return *this;
}

template <typename T>
LinkedList<T>::~LinkedList() {
    clear();
}

template <typename T>
void LinkedList<T>::pushFront(const T& value) {
    Node* newNode = new Node(value);
    if (empty()) {
        head = tail = newNode;
    }
    else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    count++;
}

template <typename T>
void LinkedList<T>::pushBack(const T& value) {
    Node* newNode = new Node(value);
    if (empty()) {
        head = tail = newNode;
    }
    else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    count++;
}

template <typename T>
void LinkedList<T>::popFront() {
    if (empty()) {
        throw std::runtime_error("popFront on empty list");
    }
    Node* temp = head;
    head = head->next;
    if (head) {
        head->prev = nullptr;
    }
    else {
        tail = nullptr;
    }
    delete temp;
    count--;
}

template <typename T>
void LinkedList<T>::popBack() {
    if (empty()) {
        throw std::runtime_error("popBack on empty list");
    }
    Node* temp = tail;
    tail = tail->prev;
    if (tail) {
        tail->next = nullptr;
    }
    else {
        head = nullptr;
    }
    delete temp;
    count--;
}

template <typename T>
T& LinkedList<T>::front() {
    if (empty()) {
        throw std::runtime_error("front on empty list");
    }
    return head->data;
}

template <typename T>
const T& LinkedList<T>::front() const {
    if (empty()) {
        throw std::runtime_error("front on empty list");
    }
    return head->data;
}

template <typename T>
T& LinkedList<T>::back() {
    if (empty()) {
        throw std::runtime_error("back on empty list");
    }
    return tail->data;
}

template <typename T>
const T& LinkedList<T>::back() const {
    if (empty()) {
        throw std::runtime_error("back on empty list");
    }
    return tail->data;
}

template <typename T>
size_t LinkedList<T>::size() const {
    return count;
}

template <typename T>
bool LinkedList<T>::empty() const {
    return count == 0;
}

template <typename T>
void LinkedList<T>::clear() {
    while (!empty()) {
        popFront();
    }
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::begin() {
    return Iterator(head);
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::end() {
    return Iterator(nullptr);
}

template <typename T>
void LinkedList<T>::insert(Iterator pos, const T& value) {
    Node* current = pos.current;
    if (!current || current == head) {
        pushFront(value);
        return;
    }

    Node* newNode = new Node(value);
    Node* prevNode = current->prev;

    prevNode->next = newNode;
    newNode->prev = prevNode;
    newNode->next = current;
    current->prev = newNode;
    count++;
}

template <typename T>
void LinkedList<T>::erase(Iterator pos) {
    Node* current = pos.current;
    if (!current) {
        throw std::runtime_error("erase on invalid iterator");
    }

    if (current == head) {
        popFront();
    }
    else if (current == tail) {
        popBack();
    }
    else {
        Node* prevNode = current->prev;
        Node* nextNode = current->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        delete current;
        count--;
    }
}

#endif