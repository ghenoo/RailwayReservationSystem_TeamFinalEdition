#include "TrainScheduleList.h"
#include "StationLoop.h"
#include <iostream>

// Creates an empty schedule.
TrainScheduleList::TrainScheduleList() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

// Creates a train node at the end of the list and returns a pointer to it (nullptr if invalid).
// The list owns the train: it creates its stops and seat array and deletes them later.
Train* TrainScheduleList::appendTrain(int number, const string& name, const string& source,
                                      const string& destination, const string& departureTime, int capacity) {
    if (number <= 0 || linearSearchTrain(number) != nullptr || capacity < 1) {
        return nullptr;
    }
    Train* newnode = new Train;
    newnode->number = number;
    newnode->name = name;
    newnode->source = source;
    newnode->destination = destination;
    newnode->departureTime = departureTime;
    newnode->capacity = capacity;
    newnode->bookedSeats = 0;
    newnode->stops = new StationLoop();
    newnode->seatTaken = new bool[capacity]{false};
    newnode->next = nullptr;
    newnode->prev = nullptr;

    if (head == nullptr) {
        head = newnode;
        tail = newnode;
        count = 1;
        return newnode;
    }
    tail->next = newnode;
    newnode->prev = tail;
    tail = newnode;
    count++;
    return newnode;
}

// Prints one train on one line.
static void printTrain(const Train* curr) {
    cout << "  #" << curr->number << " | " << curr->name << " | "
         << curr->source << " -> " << curr->destination << " | dep "
         << curr->departureTime << " | seats " << curr->bookedSeats
         << "/" << curr->capacity << endl;
}

// Prints the schedule from the first train to the last.
void TrainScheduleList::displayForward() const {
    if (head == nullptr || tail == nullptr) {
        cout << "  (no trains)" << endl;
        return;
    }
    Train* curr = head;
    while (curr != nullptr) {
        printTrain(curr);
        curr = curr->next;
    }
}

// Prints the schedule from the last train back to the first.
void TrainScheduleList::displayBackward() const {
    if (head == nullptr || tail == nullptr) {
        cout << "  (no trains)" << endl;
        return;
    }
    Train* curr = tail;
    while (curr != nullptr) {
        printTrain(curr);
        curr = curr->prev;
    }
}

// Deletes a train (its stops and seats too). Returns false if it does not exist.
bool TrainScheduleList::removeTrain(int number) {
    if (head == nullptr) return false;
    if (head->number == number) {
        Train* del = head;
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete del->stops;
        delete[] del->seatTaken;
        delete del;
        count--;
        return true;
    }
    Train* curr = head;
    while (curr != nullptr && curr->number != number)
        curr = curr->next;
    if (curr == nullptr) return false;
    if (curr == tail) {
        tail = tail->prev;
        tail->next = nullptr;
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }
    delete curr->stops;
    delete[] curr->seatTaken;
    delete curr;
    count--;
    return true;
}

// Walks the list from the head until the train number matches. Returns nullptr if not found.
Train* TrainScheduleList::linearSearchTrain(int number) {
    Train* curr = head;
    while (curr != nullptr && curr->number != number) {
        curr = curr->next;
    }
    return curr;
}

// Insertion sort. The nodes are RE-LINKED (never swapped) so pointers kept by other classes stay valid.
void TrainScheduleList::sortTrains(SortKey key) {
    if (head == nullptr || head->next == nullptr) return;

    Train* sorted = head;
    Train* curr = head->next;
    sorted->next = nullptr;
    sorted->prev = nullptr;

    while (curr != nullptr) {
        Train* nextCurr = curr->next;
        curr->prev = nullptr;
        curr->next = nullptr;

        bool smallerThanFirst = (key == SORT_BY_NUMBER)
            ? (curr->number < sorted->number)
            : (curr->departureTime < sorted->departureTime);

        if (smallerThanFirst) {
            curr->next = sorted;
            sorted->prev = curr;
            sorted = curr;
        } else {
            Train* temp = sorted;
            while (temp->next != nullptr) {
                bool nextIsSmallerOrEqual = (key == SORT_BY_NUMBER)
                    ? (temp->next->number <= curr->number)
                    : (temp->next->departureTime <= curr->departureTime);
                if (!nextIsSmallerOrEqual) break;
                temp = temp->next;
            }
            curr->next = temp->next;
            if (temp->next != nullptr) {
                temp->next->prev = curr;
            }
            temp->next = curr;
            curr->prev = temp;
        }
        curr = nextCurr;
    }

    head = sorted;
    Train* last = head;
    while (last->next != nullptr) {
        last = last->next;
    }
    tail = last;
}

// Number of trains.
int TrainScheduleList::size() const {
    return count;
}

// Deletes every train with its stops and seat array.
void TrainScheduleList::clear() {
    Train* curr = head;
    while (curr != nullptr) {
        Train* del = curr;
        curr = curr->next;
        delete del->stops;
        delete[] del->seatTaken;
        delete del;
    }
    tail = nullptr;
    head = nullptr;
    count = 0;
}

TrainScheduleList::~TrainScheduleList() {
    clear();
}
