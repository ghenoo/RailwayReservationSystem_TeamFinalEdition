#include "BookingHistoryStack.h"
#include <iostream>
using namespace std;

// Initializes an empty LIFO stack of booking operations.
BookingHistoryStack::BookingHistoryStack() {
    top = nullptr;
    count = 0;
}

// Destructor frees all log nodes.
BookingHistoryStack::~BookingHistoryStack() {
    clear();
}

// Pushes a new booking log record onto the top of the stack.
void BookingHistoryStack::push(const BookingLog& log) {
    LogNode* newNode = new LogNode{log, top};
    top = newNode;
    count++;
}

// Pops the most recent log record into 'out'; returns false if empty.
bool BookingHistoryStack::pop(BookingLog& out) {
    if (top == nullptr) {
        return false;
    }
    LogNode* temp = top;
    out = temp->data;
    top = top->next;
    delete temp;
    count--;
    return true;
}

// Peeks at the top log record without removing it; returns false if empty.
bool BookingHistoryStack::peek(BookingLog& out) const {
    if (top == nullptr) {
        return false;
    }
    out = top->data;
    return true;
}

// Displays all logged operations from newest (top) to oldest.
void BookingHistoryStack::displayHistory() const {
    if (top == nullptr) {
        cout << "  (no recent booking operations)" << endl;
        return;
    }
    LogNode* curr = top;
    while (curr != nullptr) {
        cout << "  [" << curr->data.action << "] Ticket #" << curr->data.ticketId
             << " | Passenger #" << curr->data.passengerId
             << " | Train #" << curr->data.trainNumber << endl;
        curr = curr->next;
    }
}

// Returns true if the stack is empty.
bool BookingHistoryStack::isEmpty() const {
    return count == 0;
}

// Returns the number of records in the stack.
int BookingHistoryStack::size() const {
    return count;
}

// Frees all nodes and resets top to nullptr.
void BookingHistoryStack::clear() {
    while (top != nullptr) {
        LogNode* temp = top;
        top = top->next;
        delete temp;
    }
    count = 0;
}
