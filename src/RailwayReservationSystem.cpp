#include "RailwayReservationSystem.h"
#include "InputUtils.h"
#include <iostream>
using namespace std;

// Initializes all modules and links them via BookingController.
RailwayReservationSystem::RailwayReservationSystem()
    : controller(passengers, schedule, trainIndex, ticketTable, waitingQueue, historyStack),
      nextPassengerId(101), sampleLoaded(false) {}

// Destructor triggers clean memory release.
RailwayReservationSystem::~RailwayReservationSystem() {
    manageMemory();
}

// Explicitly clears all data structures in safe dependency order.
void RailwayReservationSystem::manageMemory() {
    waitingQueue.clear();
    historyStack.clear();
    ticketTable.clear();
    trainIndex.clear();   // Deletes AVL nodes only (does not delete Train*)
    schedule.clear();     // Owns and deletes Train*, stops, and seatTaken[]
    passengers.clear();
    network.clear();
}

// Main interactive CLI loop.
void RailwayReservationSystem::runMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n========================================\n";
        cout << "      RAILWAY RESERVATION SYSTEM        \n";
        cout << "========================================\n";
        cout << "  1. Passengers Menu\n";
        cout << "  2. Trains & Stops Menu\n";
        cout << "  3. Stations & Routes (Graph)\n";
        cout << "  4. Bookings, Waiting & Undo\n";
        cout << "  5. System Stats & Complexity\n";
        cout << "  6. Load Sample Records (One-Click)\n";
        cout << "  0. Exit\n";
        cout << "----------------------------------------\n";
        choice = readInt("Enter choice: ");
        dispatchCommand(choice);
    }
}

// Routes main menu choices to the appropriate handler.
void RailwayReservationSystem::dispatchCommand(int choice) {
    switch (choice) {
        case 1: handlePassengerRegistration(); break;
        case 2: displaySchedulesAndStops();    break;
        case 3: displayNetworkMenu();          break;
        case 4: handleTicketBooking();         break;
        case 5: displayStatsAndComplexity();   break;
        case 6: loadSampleRecords();           break;
        case 0:
            cout << "Exiting system and freeing memory... Goodbye!\n";
            break;
        default:
            cout << "  [!] Invalid option. Please choose 0-6.\n";
            break;
    }
}

// Sub-menu 1: Passenger management (Module 1).
void RailwayReservationSystem::handlePassengerRegistration() {
    while (true) {
        cout << "\n--- [1] PASSENGERS MENU ---\n";
        cout << "  1. Register New Passenger\n";
        cout << "  2. Remove Passenger\n";
        cout << "  3. Search Passenger by ID\n";
        cout << "  4. Display All Passengers\n";
        cout << "  5. View Passenger History\n";
        cout << "  0. Back to Main Menu\n";
        int ch = readInt("Choice: ");
        if (ch == 0) return;

        if (ch == 1) {
            string name = readLine("  Full Name: ");
            string phone = readLine("  Phone Number: ");
            int id = nextPassengerId++;
            if (passengers.addPassenger(id, name, phone)) {
                cout << "  [OK] Registered Passenger #" << id << " (" << name << ").\n";
            } else {
                cout << "  [!] Failed to register passenger.\n";
            }
        } else if (ch == 2) {
            int id = readInt("  Passenger ID to remove: ");
            if (ticketTable.hasTicketsForPassenger(id)) {
                cout << "  [!] Cannot remove passenger #" << id << ": active/waiting tickets exist.\n";
            } else if (passengers.removePassenger(id)) {
                cout << "  [OK] Passenger #" << id << " removed.\n";
            } else {
                cout << "  [!] Passenger #" << id << " not found.\n";
            }
        } else if (ch == 3) {
            int id = readInt("  Passenger ID to search: ");
            Passenger* p = passengers.findByIdLinearSearch(id);
            if (p != nullptr) {
                cout << "  Found -> #" << p->id << " | " << p->name << " | " << p->phone << "\n";
            } else {
                cout << "  [!] Passenger not found.\n";
            }
        } else if (ch == 4) {
            passengers.displayAll();
        } else if (ch == 5) {
            int id = readInt("  Passenger ID: ");
            passengers.displayHistory(id);
        } else {
            cout << "  [!] Invalid choice.\n";
        }
    }
}

// Helper to add a new train into Schedule List, AVL Index, and Graph stations.
void RailwayReservationSystem::handleTrainRegistration() {
    int num = readInt("  Train Number (positive): ");
    string name = readLine("  Train Name: ");
    string src = readLine("  Source Station: ");
    string dst = readLine("  Destination Station: ");
    string dep = readTime("  Departure Time (HH:MM): ");
    int cap = readInt("  Seat Capacity (>= 1): ");

    Train* t = schedule.appendTrain(num, name, src, dst, dep, cap);
    if (t == nullptr) {
        cout << "  [!] Failed (duplicate train number, invalid number, or capacity < 1).\n";
        return;
    }
    if (!trainIndex.insert(num, t)) {
        schedule.removeTrain(num); // Rollback if AVL insertion fails
        cout << "  [!] Failed to index train in AVL tree.\n";
        return;
    }

    network.addStation(src);
    network.addStation(dst);

    int stopCount = readInt("  How many route stops to add? (0 for none): ");
    for (int i = 0; i < stopCount; ++i) {
        string st = readLine("    Stop #" + to_string(i + 1) + " name: ");
        t->stops->addStop(st);
        network.addStation(st);
    }
    cout << "  [OK] Train #" << num << " added and indexed.\n";
}

// Helper to safely remove a train if no tickets are attached to it.
void RailwayReservationSystem::handleTrainRemoval() {
    int num = readInt("  Train Number to remove: ");
    if (ticketTable.hasTicketsForTrain(num)) {
        cout << "  [!] Cannot remove Train #" << num << ": tickets exist for this train.\n";
        return;
    }
    // Remove from AVL first so it never holds a dangling pointer
    trainIndex.remove(num);
    if (schedule.removeTrain(num)) {
        cout << "  [OK] Train #" << num << " removed from schedule and AVL index.\n";
    } else {
        cout << "  [!] Train #" << num << " not found.\n";
    }
}

// Sub-menu 2: Trains, AVL index, and Circular Stops (Modules 2 & 4).
void RailwayReservationSystem::displaySchedulesAndStops() {
    while (true) {
        cout << "\n--- [2] TRAINS & STOPS MENU ---\n";
        cout << "  1. Add New Train\n";
        cout << "  2. Remove Train\n";
        cout << "  3. Display Schedule (Forward)\n";
        cout << "  4. Display Schedule (Backward)\n";
        cout << "  5. Display Trains Sorted by Number (AVL Inorder)\n";
        cout << "  6. Sort Schedule (Insertion Sort: Number / Time)\n";
        cout << "  7. Search Train (AVL O(log n) vs Linear Search O(n))\n";
        cout << "  8. Manage / Traverse Train Stops (Circular List)\n";
        cout << "  0. Back to Main Menu\n";
        int ch = readInt("Choice: ");
        if (ch == 0) return;

        if (ch == 1) {
            handleTrainRegistration();
        } else if (ch == 2) {
            handleTrainRemoval();
        } else if (ch == 3) {
            schedule.displayForward();
        } else if (ch == 4) {
            schedule.displayBackward();
        } else if (ch == 5) {
            trainIndex.displayInorder();
        } else if (ch == 6) {
            int k = readInt("  Sort by: 1) Train Number  2) Departure Time: ");
            if (k == 1) {
                schedule.sortTrains(SORT_BY_NUMBER);
                cout << "  [OK] Sorted by train number.\n";
            } else if (k == 2) {
                schedule.sortTrains(SORT_BY_TIME);
                cout << "  [OK] Sorted by departure time.\n";
            } else {
                cout << "  [!] Invalid sort option.\n";
            }
        } else if (ch == 7) {
            int num = readInt("  Train Number: ");
            Train* tAvl = trainIndex.search(num);
            Train* tList = schedule.linearSearchTrain(num);
            if (tAvl != nullptr && tList != nullptr) {
                cout << "  [AVL & Linear Search Match] #" << tAvl->number << " | " << tAvl->name
                     << " (" << tAvl->source << " -> " << tAvl->destination
                     << ", dep " << tAvl->departureTime << ", seats "
                     << tAvl->bookedSeats << "/" << tAvl->capacity << ")\n";
            } else {
                cout << "  [!] Train #" << num << " not found.\n";
            }
        } else if (ch == 8) {
            int num = readInt("  Train Number: ");
            Train* t = trainIndex.search(num);
            if (t == nullptr) {
                cout << "  [!] Train not found.\n";
            } else {
                cout << "  Stops for Train #" << num << ":\n";
                t->stops->displayLoop();
                int sub = readInt("  1) Add Stop  2) Remove Stop  3) Circular Traverse  0) Back: ");
                if (sub == 1) {
                    string s = readLine("    Station Name: ");
                    if (t->stops->addStop(s)) {
                        network.addStation(s);
                        cout << "    [OK] Stop added.\n";
                    } else {
                        cout << "    [!] Could not add stop (empty or duplicate).\n";
                    }
                } else if (sub == 2) {
                    string s = readLine("    Station Name to remove: ");
                    cout << (t->stops->removeStop(s) ? "    [OK] Stop removed.\n" : "    [!] Stop not found.\n");
                } else if (sub == 3) {
                    string s = readLine("    Start Station Name: ");
                    int steps = readInt("    Number of steps: ");
                    t->stops->traverseCircular(s, steps);
                }
            }
        } else {
            cout << "  [!] Invalid choice.\n";
        }
    }
}

// Sub-menu 3: Railway Network Graph & Pathfinding (Module 4).
void RailwayNetworkGraphMenuHeader() {
    cout << "\n--- [3] STATIONS & ROUTES (GRAPH) ---\n";
    cout << "  1. Add Station\n";
    cout << "  2. Add Track Connection (Bidirectional)\n";
    cout << "  3. Display Railway Network\n";
    cout << "  4. Find Route: Fewest Stops (BFS)\n";
    cout << "  0. Back to Main Menu\n";
}

void RailwayReservationSystem::displayNetworkMenu() {
    while (true) {
        RailwayNetworkGraphMenuHeader();
        int ch = readInt("Choice: ");
        if (ch == 0) return;

        if (ch == 1) {
            string name = readLine("  Station Name: ");
            cout << (network.addStation(name) ? "  [OK] Station added.\n" : "  [!] Failed (duplicate, empty, or full).\n");
        } else if (ch == 2) {
            string from = readLine("  From Station: ");
            string to = readLine("  To Station: ");
            int dist = readInt("  Distance (km): ");
            cout << (network.addConnection(from, to, dist) ? "  [OK] Connection added.\n" : "  [!] Failed to add connection.\n");
        } else if (ch == 3) {
            network.displayNetwork();
        } else if (ch == 4) {
            string start = readLine("  Start Station: ");
            string end = readLine("  Destination Station: ");
            if (!network.findRoute(start, end)) {
                cout << "  [!] No route found (check station names or connectivity).\n";
            }
        } else {
            cout << "  [!] Invalid choice.\n";
        }
    }
}

// Helper for ticket cancellation inside Bookings menu.
void RailwayReservationSystem::handleTicketCancellation() {
    int tid = readInt("  Ticket ID to cancel: ");
    int promotedId = 0;
    if (controller.cancelTicket(tid, promotedId)) {
        cout << "  [OK] Ticket #" << tid << " cancelled.\n";
        if (promotedId != 0) {
            cout << "  [*] Waitlisted Ticket #" << promotedId << " was promoted to confirmed seat!\n";
        }
    } else {
        cout << "  [!] Ticket #" << tid << " not found.\n";
    }
}

// Sub-menu 4: Bookings, Waiting Queue, Stack Undo, and Ticket Hash Table (Modules 1 & 3).
void RailwayReservationSystem::handleTicketBooking() {
    while (true) {
        cout << "\n--- [4] BOOKINGS, WAITING & UNDO ---\n";
        cout << "  1. Reserve Ticket\n";
        cout << "  2. Cancel Ticket\n";
        cout << "  3. Undo Last Booking/Wait Operation\n";
        cout << "  4. Search Ticket by ID (Hash Table)\n";
        cout << "  5. View Tickets of a Passenger\n";
        cout << "  6. Display All Tickets (Hash Buckets)\n";
        cout << "  7. Display Waiting Queue (FIFO)\n";
        cout << "  8. Display / Peek Recent Operations (LIFO Stack)\n";
        cout << "  0. Back to Main Menu\n";
        int ch = readInt("Choice: ");
        if (ch == 0) return;

        if (ch == 1) {
            int pId = readInt("  Passenger ID: ");
            int tNum = readInt("  Train Number: ");
            int ticketId = 0;
            BookingResult res = controller.reserveTicket(pId, tNum, ticketId);
            if (res == BOOKED) {
                Ticket* t = ticketTable.searchTicket(ticketId);
                cout << "  [BOOKED] Ticket #" << ticketId << " confirmed! Seat #"
                     << (t ? t->seatNo : 0) << "\n";
            } else if (res == WAITLISTED) {
                cout << "  [WAITLISTED] Train is full. Ticket #" << ticketId
                     << " added to waiting queue (Position #" << waitingQueue.size() << ").\n";
            } else if (res == PASSENGER_NOT_FOUND) {
                cout << "  [!] Passenger #" << pId << " not found.\n";
            } else {
                cout << "  [!] Train #" << tNum << " not found.\n";
            }
        } else if (ch == 2) {
            handleTicketCancellation();
        } else if (ch == 3) {
            BookingLog topLog;
            if (!historyStack.peek(topLog)) {
                cout << "  [!] Nothing to undo (history stack is empty).\n";
            } else if (topLog.action == "CANCEL") {
                cout << "  [!] Cannot undo a CANCEL operation.\n";
            } else if (controller.undoLastOperation()) {
                cout << "  [OK] Undid " << topLog.action << " for Ticket #" << topLog.ticketId << ".\n";
            } else {
                cout << "  [!] Undo failed.\n";
            }
        } else if (ch == 4) {
            int tid = readInt("  Ticket ID: ");
            Ticket* t = ticketTable.searchTicket(tid);
            if (t != nullptr) {
                cout << "  Found -> Ticket #" << t->ticketId << " | Passenger #" << t->passengerId
                     << " | Train #" << t->trainNumber << " | "
                     << (t->isWaiting ? "WAITING" : ("Seat #" + to_string(t->seatNo))) << "\n";
            } else {
                cout << "  [!] Ticket not found.\n";
            }
        } else if (ch == 5) {
            int pId = readInt("  Passenger ID: ");
            ticketTable.displayTicketsOfPassenger(pId);
        } else if (ch == 6) {
            ticketTable.displayAllTickets();
        } else if (ch == 7) {
            waitingQueue.displayQueue();
        } else if (ch == 8) {
            BookingLog topLog;
            if (historyStack.peek(topLog)) {
                cout << "  Top of Stack -> [" << topLog.action << "] Ticket #" << topLog.ticketId
                     << " (Passenger #" << topLog.passengerId << ", Train #" << topLog.trainNumber << ")\n";
            }
            historyStack.displayHistory();
        } else {
            cout << "  [!] Invalid choice.\n";
        }
    }
}

// Sub-menu 5: System Metrics & Big-O Complexity Summary.
void RailwayReservationSystem::displayStatsAndComplexity() {
    cout << "\n--- [5] SYSTEM STATS & COMPLEXITY ---\n";
    cout << "  Passengers (Singly Linked List): " << passengers.size() << " | Search: O(n)\n";
    cout << "  Trains (Doubly Linked List):     " << schedule.size() << " | Sort: O(n^2), Linear Search: O(n)\n";
    cout << "  Train Index (AVL Tree):          " << trainIndex.size()
         << " nodes, height=" << trainIndex.height()
         << " | Search: O(log n)\n";
    cout << "  Waiting Queue (FIFO):            " << waitingQueue.size() << " | Enqueue/Dequeue: O(1)\n";
    cout << "  History Stack (LIFO):            " << historyStack.size() << " | Push/Pop: O(1)\n";
    cout << "  Network Graph (Adj List):        " << network.getStationCount() << "/" << MAX_STATIONS
         << " stations | BFS: O(V+E)\n";
    cout << "\n  --- Ticket Hash Table Stats (O(1) avg) ---\n";
    ticketTable.printStats();
}

// Sub-menu 6: Loads rich sample records (20 passengers, 10 trains, 12 stations, 15 edges, 25 tickets).
void RailwayReservationSystem::loadSampleRecords() {
    if (sampleLoaded) {
        cout << "  [!] Sample records are already loaded.\n";
        return;
    }

    // 1. 20 Passengers (IDs 101..120)
    const char* names[20] = {
        "Ahmed Hassan", "Omar Khaled", "Mahmoud Ali", "Mostafa Tarek", "Youssef Adel",
        "Abdelrahman Amr", "Karim Nabil", "Mohamed Samir", "Tarek Ziad", "Khaled Walid",
        "Sara Mahmoud", "Nourhan Essam", "Mariam Hany", "Salma Ashraf", "Hana Sherif",
        "Aya Magdy", "Dina Fathy", "Rana Hesham", "Mona Saeed", "Nada Yasser"
    };
    for (int i = 0; i < 20; ++i) {
        int id = nextPassengerId++;
        passengers.addPassenger(id, names[i], "010000001" + to_string(10 + i));
    }

    // 2. 12 Stations & 15 Connections (includes a direct route and a multi-hop alternative)
    const char* stations[12] = {
        "Cairo", "Banha", "Tanta", "Damanhour", "Alexandria",
        "Mansoura", "Zagazig", "Ismailia", "Suez", "BeniSuef", "Minya", "Asyut"
    };
    for (int i = 0; i < 12; ++i) {
        network.addStation(stations[i]);
    }
    network.addConnection("Cairo", "Banha", 45);
    network.addConnection("Banha", "Tanta", 40);
    network.addConnection("Tanta", "Damanhour", 60);
    network.addConnection("Damanhour", "Alexandria", 65);
    network.addConnection("Cairo", "Alexandria", 260); // Direct 1-hop (260 km) vs 4-hop via Tanta (210 km); BFS picks the direct one
    network.addConnection("Banha", "Zagazig", 35);
    network.addConnection("Zagazig", "Mansoura", 55);
    network.addConnection("Tanta", "Mansoura", 50);
    network.addConnection("Zagazig", "Ismailia", 75);
    network.addConnection("Ismailia", "Suez", 85);
    network.addConnection("Cairo", "Suez", 140);
    network.addConnection("Cairo", "BeniSuef", 115);
    network.addConnection("BeniSuef", "Minya", 125);
    network.addConnection("Minya", "Asyut", 130);
    network.addConnection("BeniSuef", "Suez", 190);

    // 3. 10 Trains (chosen to trigger AVL rotations + duplicate departure times)
    struct TrainSeed { int num; const char* name; const char* src; const char* dst; const char* dep; int cap; };
    TrainSeed seeds[10] = {
        {300, "Nile Express",      "Cairo",      "Alexandria", "08:00", 2}, // small cap=2 to test waitlist!
        {200, "Delta Bullet",      "Cairo",      "Mansoura",   "09:30", 3},
        {100, "Morning Star",      "Cairo",      "Alexandria", "07:15", 4}, // triggers LL rotation
        {400, "Canal Line",        "Cairo",      "Suez",       "08:00", 3}, // same time 08:00
        {500, "Upper Egypt",       "Cairo",      "Asyut",      "10:00", 5}, // triggers RR rotation
        {250, "Mid-Delta",         "Tanta",      "Ismailia",   "11:45", 4}, // triggers LR/RL rotation
        {450, "Red Sea Express",   "BeniSuef",   "Suez",       "09:30", 4}, // same time 09:30
        {150, "Coastal Runner",    "Tanta",      "Alexandria", "13:00", 3},
        {350, "Nile Valley",       "Cairo",      "Minya",      "14:20", 4},
        {550, "Southern Express",  "Minya",      "Asyut",      "16:00", 4}
    };

    for (int i = 0; i < 10; ++i) {
        Train* t = schedule.appendTrain(seeds[i].num, seeds[i].name, seeds[i].src,
                                        seeds[i].dst, seeds[i].dep, seeds[i].cap);
        if (t != nullptr) {
            trainIndex.insert(seeds[i].num, t);
            t->stops->addStop(seeds[i].src);
            if (seeds[i].num == 300 || seeds[i].num == 100) {
                t->stops->addStop("Banha");
                t->stops->addStop("Tanta");
                t->stops->addStop("Damanhour");
            } else if (seeds[i].num == 500) {
                t->stops->addStop("BeniSuef");
                t->stops->addStop("Minya");
            }
            t->stops->addStop(seeds[i].dst);
        }
    }

    // 4. 25 Tickets (Train #300 has capacity 2, so booking 6 tickets puts 4 on waiting list; 25 > 17 guarantees hash collisions)
    int dummyId = 0;
    for (int i = 0; i < 6; ++i) {
        controller.reserveTicket(101 + i, 300, dummyId); // 2 booked, 4 waitlisted
    }
    int otherTrains[9] = {200, 100, 400, 500, 250, 450, 150, 350, 550};
    for (int i = 0; i < 19; ++i) {
        controller.reserveTicket(101 + (i % 20), otherTrains[i % 9], dummyId);
    }

    sampleLoaded = true;
    cout << "  [OK] Loaded 20 passengers, 10 trains, 12 stations, 15 connections, and 25 tickets!\n";
}
