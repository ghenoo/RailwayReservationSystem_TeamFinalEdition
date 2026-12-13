#pragma once
// ===== Module 1 : Hash Table with separate chaining (ticket lookup) =====
#include "common.h"

struct HashNode {
    Ticket data;
    HashNode* next;
};

class TicketHashTable {
    HashNode* table[HASH_SIZE];
    int count;
    int collisions;
    int hashFunction(int ticketId) const;
public:
    TicketHashTable();
    ~TicketHashTable();
    TicketHashTable(const TicketHashTable&) = delete;
    TicketHashTable& operator=(const TicketHashTable&) = delete;

    bool insertTicket(const Ticket& t);
    Ticket* searchTicket(int ticketId);
    bool removeTicket(int ticketId);
    void displayAllTickets() const;
    void displayTicketsOfPassenger(int passengerId) const;
    bool hasTicketsForPassenger(int passengerId) const;
    bool hasTicketsForTrain(int trainNumber) const;
    void printStats() const;
    int size() const;
    void clear();
};
