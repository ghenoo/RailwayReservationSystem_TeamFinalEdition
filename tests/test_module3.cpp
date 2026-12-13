// Module 3 test: TicketQueue + BookingHistoryStack + BookingController
// The controller works with modules 1, 2 and 4, so their .cpp files are compiled together.
// Build:  g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_module3.cpp src/TicketQueue.cpp src/BookingHistoryStack.cpp
//         src/BookingController.cpp src/PassengerList.cpp src/TicketHashTable.cpp src/TrainScheduleList.cpp
//         src/StationLoop.cpp src/TrainAVLIndex.cpp -o test3
#include <iostream>
#include "TicketQueue.h"
#include "BookingHistoryStack.h"
#include "BookingController.h"
using namespace std;

int failures = 0;

// Prints PASS or FAIL for one test case.
void check(const string& name, bool ok) {
    cout << (ok ? "PASS  " : "FAIL  ") << name << endl;
    if (!ok) failures++;
}

void testQueue() {
    cout << "\n--- TicketQueue (FIFO) ---" << endl;
    TicketQueue q;
    int t = 0, p = 0, tr = 0;
    cout << "empty queue: ";
    q.displayQueue();
    check("empty: dequeue returns false", !q.dequeue(t, p, tr));
    check("empty: peek returns false", !q.peek(t, p, tr));
    check("empty: isEmpty", q.isEmpty());

    q.enqueue(1, 10, 100);
    q.enqueue(2, 20, 100);
    q.enqueue(3, 30, 100);
    check("size is 3", q.size() == 3);
    check("peek shows the first one without removing it", q.peek(t, p, tr) && t == 1 && q.size() == 3);
    q.displayQueue();
    check("dequeue gives 1 first (FIFO)", q.dequeue(t, p, tr) && t == 1 && p == 10 && tr == 100);
    check("dequeue gives 2", q.dequeue(t, p, tr) && t == 2);
    check("dequeue gives 3", q.dequeue(t, p, tr) && t == 3);
    check("queue is empty", q.isEmpty() && !q.dequeue(t, p, tr));
    q.enqueue(4, 40, 100);
    check("enqueue works again after the queue became empty", q.size() == 1 && q.dequeue(t, p, tr) && t == 4);

    q.enqueue(11, 1, 300);
    q.enqueue(12, 2, 400);
    q.enqueue(13, 3, 300);
    q.enqueue(14, 4, 500);
    q.enqueue(15, 5, 300);
    int ticket = 0, passenger = 0;
    check("dequeueForTrain returns the OLDEST ticket of train 300", q.dequeueForTrain(300, ticket, passenger) && ticket == 11 && passenger == 1);
    check("dequeueForTrain returns the next one (13)", q.dequeueForTrain(300, ticket, passenger) && ticket == 13);
    check("dequeueForTrain for a train without tickets is false", !q.dequeueForTrain(999, ticket, passenger));
    check("size is 3", q.size() == 3);
    check("removeById the middle one (14)", q.removeById(14));
    check("removeById a missing ticket is false", !q.removeById(14));
    check("removeById the last one (15)", q.removeById(15));
    q.enqueue(16, 6, 100);
    check("rear is still correct after removing the last one", q.size() == 2);
    check("removeById the first one (12)", q.removeById(12));
    q.displayQueue();
    q.clear();
    check("clear empties the queue", q.isEmpty());
}

void testStack() {
    cout << "\n--- BookingHistoryStack (LIFO) ---" << endl;
    BookingHistoryStack s;
    BookingLog log;
    cout << "empty stack: ";
    s.displayHistory();
    check("empty: pop returns false", !s.pop(log));
    check("empty: peek returns false", !s.peek(log));
    s.push(BookingLog{"BOOK", 1, 1, 100});
    s.push(BookingLog{"WAIT", 2, 2, 100});
    s.push(BookingLog{"CANCEL", 3, 3, 100});
    s.displayHistory();
    check("peek shows the newest without removing it", s.peek(log) && log.action == "CANCEL" && s.size() == 3);
    check("peek twice: size is unchanged", s.peek(log) && s.size() == 3);
    check("pop gives CANCEL first (LIFO)", s.pop(log) && log.action == "CANCEL");
    check("pop gives WAIT", s.pop(log) && log.action == "WAIT");
    check("pop gives BOOK", s.pop(log) && log.action == "BOOK");
    check("stack is empty", s.isEmpty() && !s.pop(log));
}

void testController() {
    cout << "\n--- BookingController (reserve / cancel / undo) ---" << endl;
    PassengerList passengers;
    TrainScheduleList schedule;
    TrainAVLIndex index;
    TicketHashTable tickets;
    TicketQueue waiting;
    BookingHistoryStack history;
    BookingController controller(passengers, schedule, index, tickets, waiting, history);

    for (int i = 1; i <= 6; i++) passengers.addPassenger(i, "P" + to_string(i), "000");
    Train* train1 = schedule.appendTrain(101, "First", "A", "B", "06:00", 2);    // 2 seats
    Train* train2 = schedule.appendTrain(202, "Second", "A", "C", "07:00", 1);   // 1 seat
    index.insert(101, train1);
    index.insert(202, train2);

    int id1 = 0, id2 = 0, id3 = 0, id4 = 0, id5 = 0, dummy = 0, promoted = 0;
    check("reserve: normal booking is BOOKED", controller.reserveTicket(1, 101, id1) == BOOKED);
    check("first ticket id is 1001", id1 == 1001);
    check("first booking gets seat 1", tickets.searchTicket(id1) != nullptr && tickets.searchTicket(id1)->seatNo == 1);
    check("booked seats counter is 1", train1->bookedSeats == 1);
    check("second booking is BOOKED", controller.reserveTicket(2, 101, id2) == BOOKED);
    check("second booking gets seat 2", tickets.searchTicket(id2)->seatNo == 2);
    check("full train: third booking is WAITLISTED", controller.reserveTicket(3, 101, id3) == WAITLISTED);
    check("waiting ticket is marked as waiting", tickets.searchTicket(id3)->isWaiting && tickets.searchTicket(id3)->seatNo == 0);
    check("waiting list has 1 ticket", waiting.size() == 1);
    check("train 2: passenger 4 is BOOKED", controller.reserveTicket(4, 202, id4) == BOOKED);
    check("train 2 is full: passenger 5 is WAITLISTED", controller.reserveTicket(5, 202, id5) == WAITLISTED);
    check("unknown passenger", controller.reserveTicket(99, 101, dummy) == PASSENGER_NOT_FOUND);
    check("unknown train", controller.reserveTicket(1, 999, dummy) == TRAIN_NOT_FOUND);
    check("history stack has 5 operations", history.size() == 5);
    cout << "passenger 1 history:" << endl;
    passengers.displayHistory(1);

    check("cancel a missing ticket returns false", !controller.cancelTicket(9999, promoted));
    check("cancel confirmed ticket of train 101 (seat 1)", controller.cancelTicket(id1, promoted));
    check("the waiting passenger of train 101 was promoted", promoted == id3);
    check("promoted ticket is no longer waiting", !tickets.searchTicket(id3)->isWaiting);
    check("promoted ticket takes the SAME seat (1)", tickets.searchTicket(id3)->seatNo == 1);
    check("the passenger of ANOTHER train (id5) was not promoted", tickets.searchTicket(id5)->isWaiting && waiting.size() == 1);
    check("cancelled ticket is gone from the hash table", tickets.searchTicket(id1) == nullptr);
    check("train 101 is still full (2 seats booked)", train1->bookedSeats == 2);

    check("cancel the waiting ticket of train 202", controller.cancelTicket(id5, promoted) && promoted == 0);
    check("waiting list is empty", waiting.isEmpty());
    check("cancel a confirmed ticket with nobody waiting frees the seat", controller.cancelTicket(id4, promoted) && promoted == 0 && train2->bookedSeats == 0);
    int id6 = 0;
    check("book again: the freed seat is reused", controller.reserveTicket(4, 202, id6) == BOOKED && tickets.searchTicket(id6)->seatNo == 1);

    // undo
    cout << "\nrecent operations:" << endl;
    history.displayHistory();
    int idUndo = 0;
    check("fresh train 101 booking for undo test: cancel to free a seat", controller.cancelTicket(id2, promoted));
    check("undo after CANCEL is refused", !controller.undoLastOperation());
    check("book on 101 (BOOKED)", controller.reserveTicket(6, 101, idUndo) == BOOKED);
    check("undo after BOOK cancels the ticket", controller.undoLastOperation() && tickets.searchTicket(idUndo) == nullptr);
    int idWait = 0;
    controller.reserveTicket(1, 202, idWait);                       // train 202 is full again (passenger 4 booked)
    check("this reservation went to the waiting list", tickets.searchTicket(idWait)->isWaiting);
    check("undo after WAIT removes the waiting ticket", controller.undoLastOperation() && tickets.searchTicket(idWait) == nullptr);
    history.clear();
    check("undo with an empty stack is false", !controller.undoLastOperation());
}

int main() {
    testQueue();
    testStack();
    testController();
    cout << "\n=============================" << endl;
    if (failures == 0) cout << "ALL MODULE 3 TESTS PASSED" << endl;
    else cout << failures << " TEST(S) FAILED" << endl;
    return failures == 0 ? 0 : 1;
}
