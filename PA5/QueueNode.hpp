#pragma once
#include "Data.hpp"

class QueueNode {
private:
    Data* pData;
    QueueNode* pNext;

public:
    QueueNode(const Data& data) {
        pData = new Data(data);
        pNext = nullptr;
    }

    ~QueueNode() {
        delete pData;
    }

    Data* getData() const { return pData; }
    QueueNode* getNext() const { return pNext; }
    Data* releaseData() { Data* tmp = pData; pData = nullptr; return tmp; }
    void setNext(QueueNode* next) { pNext = next; }
};