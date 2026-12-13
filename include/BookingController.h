#pragma once
// ===== Module 3 : Reserve / Cancel / Undo logic (uses the other modules, prints nothing) =====
#include "common.h"
#include "PassengerList.h"
#include "TrainScheduleList.h"
#include "TrainAVLIndex.h"
#include "TicketHashTable.h"
#include "TicketQueue.h"
#include "BookingHistoryStack.h"

class BookingController {
    PassengerList& passengers;
    TrainScheduleList& schedule;
    TrainAVLIndex& index;
    TicketHashTable& tickets;
    TicketQueue& waiting;
    BookingHistoryStack& history;
    int nextTicketId;                                     // starts at 1001
    bool cancelInternal(int ticketId, int& promotedTicketId, bool recordLog);
public:
    BookingController(PassengerList& p, TrainScheduleList& s, TrainAVLIndex& i,
                      TicketHashTable& t, TicketQueue& w, BookingHistoryStack& h);

    BookingResult reserveTicket(int passengerId, int trainNumber, int& ticketId);
    bool cancelTicket(int ticketId, int& promotedTicketId);   // promotedTicketId = 0 if nobody promoted
    bool undoLastOperation();
};
