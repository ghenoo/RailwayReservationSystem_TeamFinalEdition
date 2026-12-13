#pragma once
// ===== Module 3 : Stack (LIFO) of recent booking operations =====
#include "common.h"

struct LogNode {
    BookingLog data;
    LogNode* next;
};

class BookingHistoryStack {
    LogNode* top;
    int count;
public:
    BookingHistoryStack();
    ~BookingHistoryStack();
    BookingHistoryStack(const BookingHistoryStack&) = delete;
    BookingHistoryStack& operator=(const BookingHistoryStack&) = delete;

    void push(const BookingLog& log);
    bool pop(BookingLog& out);
    bool peek(BookingLog& out) const;
    void displayHistory() const;
    bool isEmpty() const;
    int size() const;
    void clear();
};
