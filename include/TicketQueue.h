#pragma once
// ===== Module 3 : Queue (FIFO) of waiting tickets =====
#include "common.h"

struct WaitingNode {
    int ticketId;
    int passengerId;
    int trainNumber;
    WaitingNode* next;
};

class TicketQueue {
    WaitingNode* front;
    WaitingNode* rear;
    int count;
public:
    TicketQueue();
    ~TicketQueue();
    TicketQueue(const TicketQueue&) = delete;
    TicketQueue& operator=(const TicketQueue&) = delete;

    void enqueue(int ticketId, int passengerId, int trainNumber);
    bool dequeue(int& ticketId, int& passengerId, int& trainNumber);
    bool peek(int& ticketId, int& passengerId, int& trainNumber) const;
    bool dequeueForTrain(int trainNumber, int& ticketId, int& passengerId);
    bool removeById(int ticketId);
    void displayQueue() const;
    bool isEmpty() const;
    int size() const;
    void clear();
};
