// Module 2 test: TrainScheduleList (Doubly Linked List) + StationLoop (Circular Linked List)
// Build:  g++ -std=c++17 -Wall -Wextra -I. tests/test_module2.cpp TrainScheduleList.cpp StationLoop.cpp -o test2
#include <iostream>
#include "TrainScheduleList.h"
#include "StationLoop.h"
using namespace std;

int failures = 0;

// Prints PASS or FAIL for one test case.
void check(const string& name, bool ok) {
    cout << (ok ? "PASS  " : "FAIL  ") << name << endl;
    if (!ok) failures++;
}

void testStationLoop() {
    cout << "\n--- StationLoop (circular linked list) ---" << endl;
    StationLoop stops;
    cout << "empty loop: ";
    stops.displayLoop();
    check("empty: containsStop is false", !stops.containsStop("Cairo"));
    check("empty: removeStop returns false", !stops.removeStop("Cairo"));

    check("addStop Cairo", stops.addStop("Cairo"));
    check("one stop: size is 1", stops.size() == 1);
    stops.displayLoop();
    check("addStop Giza", stops.addStop("Giza"));
    check("addStop Alex", stops.addStop("Alex"));
    check("duplicate stop is rejected", !stops.addStop("Giza"));
    check("empty name is rejected", !stops.addStop(""));
    check("size is 3", stops.size() == 3);
    check("containsStop Giza", stops.containsStop("Giza"));
    check("containsStop Tanta (missing)", !stops.containsStop("Tanta"));
    stops.displayLoop();

    cout << "traverseCircular(Giza, 5) must wrap around: ";
    stops.traverseCircular("Giza", 5);
    cout << "traverseCircular(Nowhere, 2): ";
    stops.traverseCircular("Nowhere", 2);
    cout << "traverseCircular(Cairo, 0): ";
    stops.traverseCircular("Cairo", 0);

    check("remove middle stop (Giza)", stops.removeStop("Giza"));
    check("removed stop is gone", !stops.containsStop("Giza"));
    check("remove missing stop returns false", !stops.removeStop("Giza"));
    stops.displayLoop();
    check("remove first stop (Cairo)", stops.removeStop("Cairo"));
    stops.displayLoop();
    check("add a stop after removing the first", stops.addStop("Luxor"));
    stops.displayLoop();
    check("remove last stop (Luxor)", stops.removeStop("Luxor"));
    check("remove the only stop (Alex)", stops.removeStop("Alex"));
    check("loop is empty again: size 0", stops.size() == 0);
    check("can add again after emptying", stops.addStop("Aswan"));
    stops.displayLoop();
}

void testTrainScheduleList() {
    cout << "\n--- TrainScheduleList (doubly linked list) ---" << endl;
    TrainScheduleList trains;
    cout << "empty list forward: ";
    trains.displayForward();
    cout << "empty list backward: ";
    trains.displayBackward();
    check("empty: binarySearchTrain returns nullptr", trains.binarySearchTrain(5) == nullptr);
    check("empty: removeTrain returns false", !trains.removeTrain(5));

    Train* t305 = trains.appendTrain(305, "Express", "Cairo", "Aswan", "08:00", 50);
    Train* t102 = trains.appendTrain(102, "CairoAlex", "Cairo", "Alex", "07:00", 40);
    Train* t210 = trains.appendTrain(210, "Delta", "Alex", "Mansoura", "10:00", 30);
    check("appendTrain returns a pointer", t305 != nullptr && t102 != nullptr && t210 != nullptr);
    check("the pointer points to the right train", t305->number == 305 && t305->name == "Express");
    check("new train has 0 booked seats", t305->bookedSeats == 0);
    check("new train has a stops loop", t305->stops != nullptr && t305->stops->size() == 0);
    check("duplicate train number returns nullptr", trains.appendTrain(305, "X", "A", "B", "09:00", 10) == nullptr);
    check("capacity 0 returns nullptr", trains.appendTrain(999, "X", "A", "B", "09:00", 0) == nullptr);
    check("number 0 returns nullptr", trains.appendTrain(0, "X", "A", "B", "09:00", 10) == nullptr);
    check("size is 3", trains.size() == 3);

    t305->stops->addStop("Cairo");
    t305->stops->addStop("Minya");
    t305->stops->addStop("Assiut");
    t305->stops->addStop("Aswan");
    cout << "stops of train 305: ";
    t305->stops->displayLoop();

    cout << "\nforward (insertion order):" << endl;
    trains.displayForward();
    cout << "backward:" << endl;
    trains.displayBackward();

    trains.sortTrains(SORT_BY_NUMBER);
    cout << "\nforward after sort by number (expect 102, 210, 305):" << endl;
    trains.displayForward();
    check("pointer from appendTrain still valid after sort", t305->number == 305 && t102->number == 102);
    trains.sortTrains(SORT_BY_TIME);
    cout << "forward after sort by time (expect 07:00, 08:00, 10:00):" << endl;
    trains.displayForward();
    cout << "backward after sort by time:" << endl;
    trains.displayBackward();
    check("pointer still valid after second sort", t210->number == 210 && t210->name == "Delta");

    check("binarySearchTrain finds 210", trains.binarySearchTrain(210) == t210);
    check("binarySearchTrain finds first (102)", trains.binarySearchTrain(102) == t102);
    check("binarySearchTrain finds last (305)", trains.binarySearchTrain(305) == t305);
    check("binarySearchTrain missing returns nullptr", trains.binarySearchTrain(777) == nullptr);

    check("removeTrain middle (210)", trains.removeTrain(210));
    check("removeTrain missing returns false", !trains.removeTrain(210));
    cout << "after removing 210 (forward then backward):" << endl;
    trains.displayForward();
    trains.displayBackward();
    check("removeTrain first (102)", trains.removeTrain(102));
    check("size is 1", trains.size() == 1);
    check("removeTrain the only train (305)", trains.removeTrain(305));
    check("list is empty again", trains.size() == 0);
    check("can append after emptying", trains.appendTrain(1, "New", "A", "B", "06:30", 5) != nullptr);
    trains.appendTrain(2, "Second", "A", "C", "06:30", 5);
    trains.appendTrain(3, "Third", "A", "D", "05:15", 5);
    trains.sortTrains(SORT_BY_TIME);
    cout << "equal departure times keep their order (expect 3, 1, 2):" << endl;
    trains.displayForward();
    trains.clear();
    check("clear empties the list", trains.size() == 0);
}

int main() {
    testStationLoop();
    testTrainScheduleList();
    cout << "\n=============================" << endl;
    if (failures == 0) cout << "ALL MODULE 2 TESTS PASSED" << endl;
    else cout << failures << " TEST(S) FAILED" << endl;
    return failures == 0 ? 0 : 1;
}
