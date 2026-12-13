#pragma once
// ===== Module 2 : Circular Linked List of a train's stops =====
#include "common.h"

struct StationNode {
    string name;
    StationNode* next;
};

class StationLoop {
    StationNode* head;
    StationNode* tail;     // invariant: tail->next == head (when not empty)
    int count;
public:
    StationLoop();
    ~StationLoop();
    StationLoop(const StationLoop&) = delete;
    StationLoop& operator=(const StationLoop&) = delete;

    bool addStop(const string& name);
    bool removeStop(const string& name);
    bool containsStop(const string& name) const;
    void displayLoop() const;
    void traverseCircular(const string& startName, int steps) const;
    int size() const;
};
