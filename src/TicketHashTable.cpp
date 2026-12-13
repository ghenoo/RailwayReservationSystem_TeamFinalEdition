#include "TicketHashTable.h"
#include <iostream>
using namespace std;

// Initializes all hash table buckets to nullptr.
TicketHashTable::TicketHashTable() {
    count = 0;
    collisions = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        table[i] = nullptr;
    }
}

// Destructor clears all allocated nodes in every bucket.
TicketHashTable::~TicketHashTable() {
    clear();
}

// Modulo hash function mapping ticketId to [0, HASH_SIZE - 1].
int TicketHashTable::hashFunction(int ticketId) const {
    int idx = ticketId % HASH_SIZE;
    return (idx < 0) ? (idx + HASH_SIZE) : idx;
}

// Inserts a ticket at the head of its bucket chain; rejects non-positive or duplicate IDs.
bool TicketHashTable::insertTicket(const Ticket& t) {
    if (t.ticketId <= 0) {
        return false;
    }
    if (searchTicket(t.ticketId) != nullptr) {
        return false;
    }
    int index = hashFunction(t.ticketId);
    if (table[index] != nullptr) {
        collisions++;
    }
    HashNode* newNode = new HashNode;
    newNode->data = t;
    newNode->next = table[index];
    table[index] = newNode; // Fixed missing bucket head update
    count++;
    return true;
}

// Searches for a ticket by ID within its corresponding bucket chain.
Ticket* TicketHashTable::searchTicket(int ticketId) {
    if (ticketId <= 0) return nullptr;
    int index = hashFunction(ticketId);
    HashNode* current = table[index];
    while (current != nullptr) {
        if (current->data.ticketId == ticketId) {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}

// Removes a ticket by ID from its bucket chain and frees the node.
bool TicketHashTable::removeTicket(int ticketId) {
    if (ticketId <= 0) return false;
    int index = hashFunction(ticketId);
    HashNode* current = table[index];
    HashNode* prev = nullptr;

    while (current != nullptr) {
        if (current->data.ticketId == ticketId) {
            if (prev == nullptr) {
                table[index] = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            count--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

// Prints all non-empty buckets and their chained tickets.
void TicketHashTable::displayAllTickets() const {
    if (count == 0) {
        cout << "  No tickets found." << endl;
        return;
    }
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* current = table[i];
        if (current != nullptr) {
            cout << "  [" << i << "] ";
            while (current != nullptr) {
                cout << "#" << current->data.ticketId
                     << " (P:" << current->data.passengerId
                     << ", T:" << current->data.trainNumber << ", ";
                if (current->data.isWaiting) {
                    cout << "WAITING)";
                } else {
                    cout << "seat " << current->data.seatNo << ")";
                }
                if (current->next != nullptr) cout << " -> ";
                current = current->next;
            }
            cout << endl;
        }
    }
}

// Linear scan across all buckets to display tickets belonging to a specific passenger.
void TicketHashTable::displayTicketsOfPassenger(int passengerId) const {
    bool found = false;
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            if (current->data.passengerId == passengerId) {
                cout << "  Ticket #" << current->data.ticketId
                     << " | Train #" << current->data.trainNumber << " | ";
                if (current->data.isWaiting) {
                    cout << "WAITING";
                } else {
                    cout << "Seat " << current->data.seatNo;
                }
                cout << endl;
                found = true;
            }
            current = current->next;
        }
    }
    if (!found) {
        cout << "  No tickets found for passenger #" << passengerId << "." << endl;
    }
}

// Checks whether at least one ticket exists for the given passenger.
bool TicketHashTable::hasTicketsForPassenger(int passengerId) const {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            if (current->data.passengerId == passengerId) {
                return true;
            }
            current = current->next;
        }
    }
    return false;
}

// Checks whether at least one ticket exists for the given train.
bool TicketHashTable::hasTicketsForTrain(int trainNumber) const {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            if (current->data.trainNumber == trainNumber) {
                return true;
            }
            current = current->next;
        }
    }
    return false;
}

// Prints hash table statistics: size, count, load factor, collisions, and longest chain.
void TicketHashTable::printStats() const {
    int longestChain = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        int chainLen = 0;
        HashNode* curr = table[i];
        while (curr != nullptr) {
            chainLen++;
            curr = curr->next;
        }
        if (chainLen > longestChain) {
            longestChain = chainLen;
        }
    }
    cout << "  Table Size (Buckets): " << HASH_SIZE << endl;
    cout << "  Total Tickets:        " << count << endl;
    cout << "  Load Factor:          " << (double)count / HASH_SIZE << endl;
    cout << "  Total Collisions:     " << collisions << endl;
    cout << "  Longest Chain:        " << longestChain << endl;
}

// Returns total number of stored tickets.
int TicketHashTable::size() const {
    return count;
}

// Deletes all nodes in the hash table and resets counters.
void TicketHashTable::clear() {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
        table[i] = nullptr;
    }
    count = 0;
    collisions = 0;
}
