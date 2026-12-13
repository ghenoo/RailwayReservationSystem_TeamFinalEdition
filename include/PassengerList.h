#pragma once
// ===== Module 1 : Singly Linked List of passengers (+ per-passenger history) =====
#include "common.h"

class PassengerList {
    Passenger* head;
    int count;
public:
    PassengerList();
    ~PassengerList();
    PassengerList(const PassengerList&) = delete;
    PassengerList& operator=(const PassengerList&) = delete;

    bool addPassenger(int id, const string& name, const string& phone);
    bool removePassenger(int id);
    Passenger* findByIdLinearSearch(int id);
    void displayAll() const;
    void clear();
    int size() const;
    void addHistory(int id, const string& text);
    void displayHistory(int id) const;
};
