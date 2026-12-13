#include "BookingController.h"
#include <string>
using namespace std;

// Constructs the controller with references to all subsystem data structures.
BookingController::BookingController(PassengerList& p, TrainScheduleList& s, TrainAVLIndex& i,
                                     TicketHashTable& t, TicketQueue& w, BookingHistoryStack& h)
    : passengers(p), schedule(s), index(i), tickets(t), waiting(w), history(h), nextTicketId(1001) {}

// Reserves a seat on the given train for the given passenger, or places them in the waiting queue if full.
BookingResult BookingController::reserveTicket(int passengerId, int trainNumber, int& ticketId) {
    Passenger* p = passengers.findByIdLinearSearch(passengerId);
    if (p == nullptr) {
        return PASSENGER_NOT_FOUND;
    }

    Train* tr = index.search(trainNumber);
    if (tr == nullptr) {
        return TRAIN_NOT_FOUND;
    }

    ticketId = nextTicketId++;

    if (tr->bookedSeats < tr->capacity) {
        // Find the first free seat (1-indexed for user display, 0-indexed in array)
        int assignedSeat = 0;
        for (int i = 0; i < tr->capacity; ++i) {
            if (!tr->seatTaken[i]) {
                tr->seatTaken[i] = true;
                assignedSeat = i + 1;
                break;
            }
        }
        tr->bookedSeats++;

        Ticket t{ticketId, passengerId, trainNumber, assignedSeat, false};
        tickets.insertTicket(t);
        history.push(BookingLog{"BOOK", ticketId, passengerId, trainNumber});
        passengers.addHistory(passengerId, "Booked Ticket #" + to_string(ticketId) +
                                           " on Train #" + to_string(trainNumber) +
                                           " (Seat " + to_string(assignedSeat) + ")");
        return BOOKED;
    } else {
        Ticket t{ticketId, passengerId, trainNumber, 0, true};
        tickets.insertTicket(t);
        waiting.enqueue(ticketId, passengerId, trainNumber);
        history.push(BookingLog{"WAIT", ticketId, passengerId, trainNumber});
        passengers.addHistory(passengerId, "Waitlisted Ticket #" + to_string(ticketId) +
                                           " on Train #" + to_string(trainNumber));
        return WAITLISTED;
    }
}

// Internal cancellation helper; promotes the next waiting passenger if a confirmed seat is freed.
bool BookingController::cancelInternal(int ticketId, int& promotedTicketId, bool recordLog) {
    promotedTicketId = 0;

    Ticket* found = tickets.searchTicket(ticketId);
    if (found == nullptr) {
        return false;
    }

    // Copy ticket fields before removing it from the hash table (prevents dangling pointer access)
    Ticket copy = *found;

    if (copy.isWaiting) {
        waiting.removeById(copy.ticketId);
    } else {
        Train* tr = index.search(copy.trainNumber);
        int nextWaitTicketId = 0;
        int nextWaitPassengerId = 0;

        if (waiting.dequeueForTrain(copy.trainNumber, nextWaitTicketId, nextWaitPassengerId)) {
            promotedTicketId = nextWaitTicketId;
            Ticket* promotedTicket = tickets.searchTicket(nextWaitTicketId);
            if (promotedTicket != nullptr) {
                promotedTicket->isWaiting = false;
                promotedTicket->seatNo = copy.seatNo;
            }
            passengers.addHistory(nextWaitPassengerId,
                                  "Promoted Ticket #" + to_string(nextWaitTicketId) +
                                  " on Train #" + to_string(copy.trainNumber) +
                                  " (Seat " + to_string(copy.seatNo) + ")");
        } else if (tr != nullptr) {
            if (copy.seatNo >= 1 && copy.seatNo <= tr->capacity) {
                tr->seatTaken[copy.seatNo - 1] = false;
            }
            if (tr->bookedSeats > 0) {
                tr->bookedSeats--;
            }
        }
    }

    if (recordLog) {
        history.push(BookingLog{"CANCEL", copy.ticketId, copy.passengerId, copy.trainNumber});
    }
    passengers.addHistory(copy.passengerId,
                          "Cancelled Ticket #" + to_string(copy.ticketId) +
                          " on Train #" + to_string(copy.trainNumber));
    tickets.removeTicket(copy.ticketId);
    return true;
}

// Cancels an existing ticket and logs the cancellation.
bool BookingController::cancelTicket(int ticketId, int& promotedTicketId) {
    return cancelInternal(ticketId, promotedTicketId, true);
}

// Undoes the last "BOOK" or "WAIT" operation; returns false if stack is empty or last action was "CANCEL".
bool BookingController::undoLastOperation() {
    BookingLog topLog;
    if (!history.peek(topLog)) {
        return false;
    }
    if (topLog.action == "CANCEL") {
        return false;
    }
    history.pop(topLog);
    int dummyPromoted = 0;
    return cancelInternal(topLog.ticketId, dummyPromoted, false);
}
