#pragma once
// ===== Module 2 : Doubly Linked List of trains + Insertion Sort + Linear Search =====
#include "common.h"

class TrainScheduleList {
    Train* head;
    Train* tail;
    int count;
public:
    TrainScheduleList();
    ~TrainScheduleList();
    TrainScheduleList(const TrainScheduleList&) = delete;
    TrainScheduleList& operator=(const TrainScheduleList&) = delete;

    Train* appendTrain(int number, const string& name, const string& source,
                       const string& destination, const string& departureTime, int capacity);
    bool removeTrain(int number);
    void displayForward() const;
    void displayBackward() const;
    void sortTrains(SortKey key);
    Train* linearSearchTrain(int number);
    int size() const;
    void clear();
};
