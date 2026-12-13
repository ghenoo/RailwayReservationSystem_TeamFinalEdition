#pragma once
// ===== common.h : shared types. OWNER: Team Lead only. Nobody else edits this file. =====
#include <string>
using namespace std;

const int HASH_SIZE    = 17;   // number of buckets in TicketHashTable
const int MAX_STATIONS = 30;   // max vertices in RailwayNetworkGraph

class StationLoop;             // defined in StationLoop.h (Module 2)

struct HistoryNode {           // one line of a passenger's reservation history
    string text;
    HistoryNode* next;
};

struct Passenger {             // node of PassengerList (Singly Linked List)
    int id;
    string name;
    string phone;
    HistoryNode* history;      // newest first, nullptr when empty
    Passenger* next;
};

struct Train {                 // node of TrainScheduleList (Doubly Linked List)
    int number;
    string name;
    string source;
    string destination;
    string departureTime;      // "HH:MM"
    int capacity;
    int bookedSeats;
    StationLoop* stops;        // owned by the list node (deleted when the train is removed)
    bool* seatTaken;           // dynamic array of size 'capacity' (owned by the list node)
    Train* prev;
    Train* next;
};

struct Ticket {                // stored inside TicketHashTable
    int ticketId;
    int passengerId;
    int trainNumber;
    int seatNo;                // 0 while waiting
    bool isWaiting;
};

struct BookingLog {            // stored inside BookingHistoryStack
    string action;             // exactly one of: "BOOK", "WAIT", "CANCEL"
    int ticketId;
    int passengerId;
    int trainNumber;
};

enum SortKey       { SORT_BY_NUMBER, SORT_BY_TIME };
enum BookingResult { BOOKED, WAITLISTED, PASSENGER_NOT_FOUND, TRAIN_NOT_FOUND };
