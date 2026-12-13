#include "StationLoop.h"
#include <iostream>

// Creates an empty loop.
StationLoop::StationLoop() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

// Adds a stop at the end of the loop. Returns false if the name is empty or already exists.
bool StationLoop::addStop(const string& name) {
    if (name.empty() || containsStop(name)) return false;
    StationNode* newNode = new StationNode;
    newNode->name = name;
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        newNode->next = head;      // a loop of one stop points to itself
        count = 1;
        return true;
    }
    tail->next = newNode;          // old last stop -> new stop
    newNode->next = head;          // new stop -> back to the first stop
    tail = newNode;
    count++;
    return true;
}

// Prints one full lap of the loop: A -> B -> C -> (back to A)
void StationLoop::displayLoop() const {
    if (head == nullptr) {
        cout << "  (no stops)" << endl;
        return;
    }
    StationNode* temp = head;
    cout << "  ";
    do {
        cout << temp->name << " -> ";
        temp = temp->next;
    } while (temp != head);
    cout << "(back to " << head->name << ")" << endl;
}

// Returns true if the stop exists in the loop.
bool StationLoop::containsStop(const string& name) const {
    if (head == nullptr) return false;
    StationNode* temp = head;
    while (temp->name != name && temp->next != head)
        temp = temp->next;
    if (temp->name == name) return true;
    return false;
}

// Deletes a stop by name and keeps tail->next == head. Returns false if the stop is not found.
bool StationLoop::removeStop(const string& name) {
    if (head == nullptr) return false;
    if (head->name == name) {
        if (head->next == head) {          // the only stop
            delete head;
            head = nullptr;
            tail = nullptr;
            count = 0;
            return true;
        }
        StationNode* temp = head;
        while (temp->next != head)         // find the last stop
            temp = temp->next;
        temp->next = head->next;
        StationNode* del = head;
        head = head->next;
        tail = temp;
        delete del;
        count--;
        return true;
    }
    StationNode* curr = head;
    while (curr->next != head && curr->next->name != name) {
        curr = curr->next;
    }
    if (curr->next == head) return false;  // went around the whole loop: not found
    StationNode* target = curr->next;
    curr->next = target->next;
    if (target == tail) {
        tail = curr;
    }
    delete target;
    count--;
    return true;
}

// Prints 'steps' stops starting from startName and wraps around the loop when it reaches the end.
void StationLoop::traverseCircular(const string& startName, int steps) const {
    if (head == nullptr) {
        cout << "  (no stops)" << endl;
        return;
    }
    if (steps <= 0) {
        cout << "  Steps must be positive." << endl;
        return;
    }
    StationNode* temp = head;
    int i = 0;
    while (i < count && temp->name != startName) {
        temp = temp->next;
        i++;
    }
    if (i == count) {
        cout << "  Station not on this route." << endl;
        return;
    }
    cout << "  ";
    for (int s = 0; s < steps; s++) {
        cout << temp->name;
        if (s + 1 < steps) cout << " -> ";
        temp = temp->next;                 // the loop never ends, so it wraps automatically
    }
    cout << endl;
}

// Number of stops.
int StationLoop::size() const {
    return count;
}

// Deletes every stop (exactly 'count' nodes, so there is no endless loop).
StationLoop::~StationLoop() {
    if (head == nullptr) return;
    StationNode* curr = head->next;
    while (curr != head) {
        StationNode* del = curr;
        curr = curr->next;
        delete del;
    }
    delete head;
    head = nullptr;
    tail = nullptr;
    count = 0;
}
