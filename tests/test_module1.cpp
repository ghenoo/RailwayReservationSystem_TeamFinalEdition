// Module 1 test: PassengerList (Singly Linked List) + TicketHashTable (Hash Table with chaining)
// Build:  g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_module1.cpp src/PassengerList.cpp src/TicketHashTable.cpp -o test1
#include <iostream>
#include "PassengerList.h"
#include "TicketHashTable.h"
using namespace std;

int failures = 0;

// Prints PASS or FAIL for one test case.
void check(const string& name, bool ok) {
    cout << (ok ? "PASS  " : "FAIL  ") << name << endl;
    if (!ok) failures++;
}

void testPassengerList() {
    cout << "\n--- PassengerList (singly linked list) ---" << endl;
    PassengerList list;
    cout << "empty list: ";
    list.displayAll();
    check("empty: search returns nullptr", list.findByIdLinearSearch(1) == nullptr);
    check("empty: remove returns false", !list.removePassenger(1));
    list.displayHistory(1);

    check("add passenger 1", list.addPassenger(1, "Ahmed", "0100"));
    check("add passenger 2", list.addPassenger(2, "Mona", "0101"));
    check("add passenger 3", list.addPassenger(3, "Omar", "0102"));
    check("duplicate id is rejected", !list.addPassenger(2, "Other", "0"));
    check("empty name is rejected", !list.addPassenger(9, "", "0"));
    check("negative id is rejected", !list.addPassenger(-5, "Neg", "0"));
    check("id 0 is rejected", !list.addPassenger(0, "Zero", "0"));
    check("size is 3", list.size() == 3);
    list.displayAll();

    Passenger* p = list.findByIdLinearSearch(2);
    check("search finds an existing passenger", p != nullptr && p->name == "Mona" && p->phone == "0101");
    check("search returns nullptr for a missing id", list.findByIdLinearSearch(77) == nullptr);

    list.addHistory(1, "first line");
    list.addHistory(1, "second line");
    list.addHistory(1, "third line (newest)");
    list.addHistory(99, "ignored: passenger does not exist");
    cout << "history of passenger 1 (newest first):" << endl;
    list.displayHistory(1);
    check("history is stored newest first", list.findByIdLinearSearch(1)->history->text == "third line (newest)");
    cout << "history of passenger 2 (empty): ";
    list.displayHistory(2);
    cout << "history of passenger 77 (missing): ";
    list.displayHistory(77);

    check("remove the middle passenger (2)", list.removePassenger(2));
    check("removed passenger is gone", list.findByIdLinearSearch(2) == nullptr);
    check("remove a missing passenger returns false", !list.removePassenger(2));
    check("remove the first passenger (1, has history)", list.removePassenger(1));
    check("remove the last passenger (3)", list.removePassenger(3));
    check("list is empty again", list.size() == 0);
    check("can add again after emptying", list.addPassenger(10, "New", "0"));
    list.clear();
    check("clear empties the list", list.size() == 0);
}

Ticket makeTicket(int id, int passenger, int train, int seat, bool waiting) {
    Ticket t;
    t.ticketId = id;
    t.passengerId = passenger;
    t.trainNumber = train;
    t.seatNo = seat;
    t.isWaiting = waiting;
    return t;
}

void testTicketHashTable() {
    cout << "\n--- TicketHashTable (hash table, chaining) ---" << endl;
    TicketHashTable table;
    cout << "empty table: ";
    table.displayAllTickets();
    check("empty: search returns nullptr", table.searchTicket(1001) == nullptr);
    check("empty: remove returns false", !table.removeTicket(1001));
    check("empty: hasTicketsForPassenger is false", !table.hasTicketsForPassenger(1));
    cout << "empty stats: ";
    table.printStats();

    check("insert ticket 1001", table.insertTicket(makeTicket(1001, 1, 101, 1, false)));
    check("stored ticket can be found", table.searchTicket(1001) != nullptr && table.searchTicket(1001)->trainNumber == 101);
    check("size is 1", table.size() == 1);

    // 1, 18 and 35 all give bucket 1 (HASH_SIZE is 17): a collision on purpose
    check("insert 1 (bucket 1)", table.insertTicket(makeTicket(1, 5, 201, 1, false)));
    check("insert 18 (same bucket: collision)", table.insertTicket(makeTicket(18, 6, 202, 0, true)));
    check("insert 35 (same bucket: collision)", table.insertTicket(makeTicket(35, 7, 203, 2, false)));
    check("collided ticket 1 found", table.searchTicket(1) != nullptr);
    check("collided ticket 18 found", table.searchTicket(18) != nullptr);
    check("collided ticket 35 found", table.searchTicket(35) != nullptr);
    check("duplicate ticket id is rejected", !table.insertTicket(makeTicket(18, 9, 9, 9, false)));
    check("id 0 is rejected", !table.insertTicket(makeTicket(0, 1, 1, 1, false)));
    check("search for a missing id returns nullptr", table.searchTicket(999) == nullptr);
    cout << "all tickets:" << endl;
    table.displayAllTickets();
    table.printStats();

    check("remove the MIDDLE ticket of the chain (18)", table.removeTicket(18));
    check("ticket 18 is gone", table.searchTicket(18) == nullptr);
    check("tickets 1 and 35 are still there", table.searchTicket(1) != nullptr && table.searchTicket(35) != nullptr);
    check("remove a missing ticket returns false", !table.removeTicket(18));
    check("remove the first ticket of a chain (35)", table.removeTicket(35));
    check("remove the last ticket of a chain (1)", table.removeTicket(1));
    check("size is 1 again", table.size() == 1);

    check("hasTicketsForPassenger true", table.hasTicketsForPassenger(1));
    check("hasTicketsForPassenger false", !table.hasTicketsForPassenger(2));
    check("hasTicketsForTrain true", table.hasTicketsForTrain(101));
    check("hasTicketsForTrain false", !table.hasTicketsForTrain(555));
    cout << "tickets of passenger 1:" << endl;
    table.displayTicketsOfPassenger(1);
    cout << "tickets of passenger 2: ";
    table.displayTicketsOfPassenger(2);
    table.removeTicket(1001);
    check("hasTicketsForPassenger is false after removal", !table.hasTicketsForPassenger(1));
    table.insertTicket(makeTicket(2001, 3, 3, 1, false));
    table.clear();
    check("clear empties the table", table.size() == 0 && table.searchTicket(2001) == nullptr);
}

int main() {
    testPassengerList();
    testTicketHashTable();
    cout << "\n=============================" << endl;
    if (failures == 0) cout << "ALL MODULE 1 TESTS PASSED" << endl;
    else cout << failures << " TEST(S) FAILED" << endl;
    return failures == 0 ? 0 : 1;
}
