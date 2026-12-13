#pragma once
// ===== Team Lead : Main Menu & System Integration =====
#include "common.h"
#include "PassengerList.h"
#include "TrainScheduleList.h"
#include "StationLoop.h"
#include "TrainAVLIndex.h"
#include "RailwayNetworkGraph.h"
#include "TicketHashTable.h"
#include "TicketQueue.h"
#include "BookingHistoryStack.h"
#include "BookingController.h"

class RailwayReservationSystem {
    PassengerList passengers;
    TrainScheduleList schedule;
    TrainAVLIndex trainIndex;
    TicketHashTable ticketTable;
    TicketQueue waitingQueue;
    BookingHistoryStack historyStack;
    RailwayNetworkGraph network;
    BookingController controller;

    int nextPassengerId;
    bool sampleLoaded;

    void handlePassengerRegistration();
    void handleTrainRegistration();
    void handleTrainRemoval();
    void handleTicketBooking();
    void handleTicketCancellation();
    void displaySchedulesAndStops();
    void displayNetworkMenu();
    void displayStatsAndComplexity();
    void loadSampleRecords();
    void manageMemory();

public:
    RailwayReservationSystem();
    ~RailwayReservationSystem();

    void runMenu();
    void dispatchCommand(int choice);
};
