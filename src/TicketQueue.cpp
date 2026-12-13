#include "TicketQueue.h"
#include <iostream>
using namespace std;

// Initializes an empty FIFO waiting queue.
TicketQueue::TicketQueue() {
    front = nullptr;
    rear = nullptr;
    count = 0;
}

// Destructor frees all waiting nodes in the queue.
TicketQueue::~TicketQueue() {
    clear();
}

// Appends a waiting ticket request to the rear of the queue.
void TicketQueue::enqueue(int ticketId, int passengerId, int trainNumber) {
    WaitingNode* newNode = new WaitingNode{ticketId, passengerId, trainNumber, nullptr};
    if (rear == nullptr) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    count++;
}

// Removes and returns the front waiting ticket; returns false if empty.
bool TicketQueue::dequeue(int& ticketId, int& passengerId, int& trainNumber) {
    if (front == nullptr) {
        return false;
    }
    WaitingNode* temp = front;
    ticketId = temp->ticketId;
    passengerId = temp->passengerId;
    trainNumber = temp->trainNumber;

    front = front->next;
    if (front == nullptr) {
        rear = nullptr; // Queue became empty
    }
    delete temp;
    count--;
    return true;
}

// Inspects the front element without removing it; returns false if empty.
bool TicketQueue::peek(int& ticketId, int& passengerId, int& trainNumber) const {
    if (front == nullptr) {
        return false;
    }
    ticketId = front->ticketId;
    passengerId = front->passengerId;
    trainNumber = front->trainNumber;
    return true;
}

// Removes the oldest waiting ticket matching trainNumber (may unlink from front, middle, or rear).
bool TicketQueue::dequeueForTrain(int trainNumber, int& ticketId, int& passengerId) {
    WaitingNode* curr = front;
    WaitingNode* prev = nullptr;

    while (curr != nullptr && curr->trainNumber != trainNumber) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }

    ticketId = curr->ticketId;
    passengerId = curr->passengerId;

    if (prev == nullptr) {
        front = curr->next;
    } else {
        prev->next = curr->next;
    }
    if (curr == rear) {
        rear = prev; // Update rear if the last node was removed
    }
    delete curr;
    count--;
    return true;
}

// Removes a specific ticket by ticketId from any position in the queue.
bool TicketQueue::removeById(int ticketId) {
    WaitingNode* curr = front;
    WaitingNode* prev = nullptr;

    while (curr != nullptr && curr->ticketId != ticketId) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        front = curr->next;
    } else {
        prev->next = curr->next;
    }
    if (curr == rear) {
        rear = prev;
    }
    delete curr;
    count--;
    return true;
}

// Displays all tickets currently waiting in FIFO order.
void TicketQueue::displayQueue() const {
    if (front == nullptr) {
        cout << "  (waiting queue is empty)" << endl;
        return;
    }
    WaitingNode* curr = front;
    int pos = 1;
    while (curr != nullptr) {
        cout << "  " << pos++ << ". Ticket #" << curr->ticketId
             << " | Passenger #" << curr->passengerId
             << " | Train #" << curr->trainNumber << endl;
        curr = curr->next;
    }
}

// Returns true if the queue has no elements.
bool TicketQueue::isEmpty() const {
    return count == 0;
}

// Returns the current number of waiting tickets.
int TicketQueue::size() const {
    return count;
}

// Frees all nodes in the queue and resets pointers.
void TicketQueue::clear() {
    while (front != nullptr) {
        WaitingNode* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
    count = 0;
}
