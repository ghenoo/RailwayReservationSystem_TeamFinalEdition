#include "PassengerList.h"
#include <iostream>
using namespace std;

// Initializes an empty singly linked list of passengers.
PassengerList::PassengerList() {
    head = nullptr;
    count = 0;
}

// Destructor releases all passenger nodes and their history chains.
PassengerList::~PassengerList() {
    clear();
}

// Appends a new passenger if id > 0, name is non-empty, and id is unique.
bool PassengerList::addPassenger(int id, const string& name, const string& phone) {
    if (id <= 0 || name.empty()) {
        return false;
    }
    if (findByIdLinearSearch(id) != nullptr) {
        return false;
    }
    Passenger* newPassenger = new Passenger;
    newPassenger->id = id;
    newPassenger->name = name;
    newPassenger->phone = phone;
    newPassenger->history = nullptr;
    newPassenger->next = nullptr;

    if (head == nullptr) {
        head = newPassenger;
    } else {
        Passenger* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newPassenger;
    }
    count++;
    return true;
}

// Removes a passenger by ID along with their entire history linked list.
bool PassengerList::removePassenger(int id) {
    Passenger* current = head;
    Passenger* prev = nullptr;

    while (current != nullptr && current->id != id) {
        prev = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    HistoryNode* h = current->history;
    while (h != nullptr) {
        HistoryNode* temp = h;
        h = h->next;
        delete temp;
    }
    delete current;
    count--;
    return true;
}

// Linear search through the passenger list by ID.
Passenger* PassengerList::findByIdLinearSearch(int id) {
    Passenger* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Displays all registered passengers in order.
void PassengerList::displayAll() const {
    if (head == nullptr) {
        cout << "  No passengers registered." << endl;
        return;
    }
    Passenger* current = head;
    while (current != nullptr) {
        cout << "  #" << current->id << " | " << current->name << " | " << current->phone << endl;
        current = current->next;
    }
}

// Deletes all passengers and their history nodes.
void PassengerList::clear() {
    Passenger* current = head;
    while (current != nullptr) {
        Passenger* temp = current;
        current = current->next;
        HistoryNode* h = temp->history;
        while (h != nullptr) {
            HistoryNode* historyTemp = h;
            h = h->next;
            delete historyTemp;
        }
        delete temp;
    }
    head = nullptr;
    count = 0;
}

// Returns the number of registered passengers.
int PassengerList::size() const {
    return count;
}

// Prepends a new history log entry (newest first) to a passenger's history list.
void PassengerList::addHistory(int id, const string& text) {
    Passenger* passenger = findByIdLinearSearch(id);
    if (passenger == nullptr) {
        return;
    }
    HistoryNode* newHistory = new HistoryNode;
    newHistory->text = text;
    newHistory->next = passenger->history;
    passenger->history = newHistory;
}

// Displays the reservation history of a specific passenger.
void PassengerList::displayHistory(int id) const {
    const Passenger* current = head;
    while (current != nullptr && current->id != id) {
        current = current->next;
    }
    if (current == nullptr) {
        cout << "  Passenger not found." << endl;
        return;
    }
    if (current->history == nullptr) {
        cout << "  No history for this passenger." << endl;
        return;
    }
    const HistoryNode* h = current->history;
    while (h != nullptr) {
        cout << "  - " << h->text << endl;
        h = h->next;
    }
}
