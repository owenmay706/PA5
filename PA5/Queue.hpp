#pragma once
#include <iostream>
#include "QueueNode.hpp"

class Queue {
private:
    QueueNode* head;
    QueueNode* tail;
    int size;

public:
    Queue() : head(nullptr), tail(nullptr), size(0) {}

    ~Queue() {
        while (!isEmpty()) dequeue();
    }

    bool isEmpty() const { return head == nullptr; }
    int getSize() const { return size; }

    void enqueue(const Data& data) {
        QueueNode* newNode = new QueueNode(data);
        if (isEmpty()) {
            head = tail = newNode;
        }
        else {
            tail->setNext(newNode);
            tail = newNode;
        }
        size++;
    }

    Data* peek() const {
        return isEmpty() ? nullptr : head->getData();
    }

    Data* dequeue() {
        if (isEmpty()) return nullptr;

        QueueNode* temp = head;
        Data* data = temp->releaseData();   

        head = head->getNext();
        if (head == nullptr) tail = nullptr;

        delete temp;   
        size--;

        return data;
    }

    void incrementAllTimes() {
        QueueNode* current = head;
        while (current) {
            current->getData()->incrementTotalTime();
            current = current->getNext();
        }
    }

    void printQueue() const {
        QueueNode* current = head;
        while (current) {
            std::cout << "Customer " << current->getData()->getCustomerNumber()
                << " (Total Time: " << current->getData()->getTotalTime()
                << ")\n";
            current = current->getNext();
        }
    }
};