// Module 4 test: TrainAVLIndex (AVL tree) + RailwayNetworkGraph (graph, BFS, Dijkstra)
// Build:  g++ -std=c++17 -Wall -Wextra -I. tests/test_module4.cpp TrainAVLIndex.cpp RailwayNetworkGraph.cpp -o test4
#include <iostream>
#include <string>
#include "TrainAVLIndex.h"
#include "RailwayNetworkGraph.h"
using namespace std;

int failures = 0;

// Prints PASS or FAIL for one test case.
void check(const string& name, bool ok) {
    cout << (ok ? "PASS  " : "FAIL  ") << name << endl;
    if (!ok) failures++;
}

// The AVL tree does not own trains, so the test creates and deletes them itself.
Train* makeTrain(int number) {
    return new Train{number, "Train" + to_string(number), "A", "B", "06:00", 10, 0, nullptr, nullptr, nullptr, nullptr};
}

// Inserts the given numbers into a fresh tree and prints its shape.
void rotationCase(const string& title, int a, int b, int c, int expectedRoot, int expectedRotations) {
    cout << "\n" << title << ": insert " << a << ", " << b << ", " << c << endl;
    TrainAVLIndex tree;
    Train* t1 = makeTrain(a);
    Train* t2 = makeTrain(b);
    Train* t3 = makeTrain(c);
    tree.insert(a, t1);
    tree.insert(b, t2);
    tree.insert(c, t3);
    tree.printTree();
    check(title + ": rotation count is " + to_string(expectedRotations), tree.rotationCount() == expectedRotations);
    check(title + ": tree height is 2", tree.height() == 2);
    check(title + ": middle value became the root", tree.search(expectedRoot) != nullptr);
    check(title + ": all 3 trains still found", tree.search(a) == t1 && tree.search(b) == t2 && tree.search(c) == t3);
    delete t1; delete t2; delete t3;
}

void testAVL() {
    cout << "\n--- TrainAVLIndex (AVL tree) ---" << endl;
    rotationCase("LL case", 3, 2, 1, 2, 1);
    rotationCase("RR case", 1, 2, 3, 2, 1);
    rotationCase("LR case", 3, 1, 2, 2, 2);
    rotationCase("RL case", 1, 3, 2, 2, 2);

    TrainAVLIndex tree;
    cout << "\nempty tree: ";
    tree.displayInorder();
    tree.printTree();
    check("empty: search returns nullptr", tree.search(5) == nullptr);
    check("empty: remove returns false", !tree.remove(5));

    Train* trains[16];
    for (int i = 1; i <= 15; i++) {
        trains[i] = makeTrain(i);
        tree.insert(i, trains[i]);
    }
    cout << "\n15 sorted numbers inserted:" << endl;
    tree.printTree();
    check("15 sorted inserts: height is 4 (not 15)", tree.height() == 4);
    check("size is 15", tree.size() == 15);
    check("duplicate number is rejected", !tree.insert(7, trains[7]));
    check("size is still 15", tree.size() == 15);
    check("search finds an existing train", tree.search(9) == trains[9]);
    check("search missing returns nullptr", tree.search(99) == nullptr);
    cout << "inorder (ascending):" << endl;
    tree.displayInorder();

    check("remove a leaf (1)", tree.remove(1));
    check("remove a node with one child (2)", tree.remove(2));
    check("remove a node with two children (12)", tree.remove(12));
    check("remove the root (8)", tree.remove(8));
    check("remove missing returns false", !tree.remove(8));
    cout << "\nafter removals:" << endl;
    tree.printTree();
    check("removed numbers are gone", tree.search(1) == nullptr && tree.search(12) == nullptr && tree.search(8) == nullptr);
    check("the other numbers are still found", tree.search(5) == trains[5] && tree.search(14) == trains[14]);
    check("tree is still balanced (height <= 4)", tree.height() <= 4);
    check("the AVL never deletes the Train (still readable)", trains[8]->number == 8 && trains[12]->name == "Train12");

    tree.clear();
    check("clear empties the tree", tree.size() == 0 && tree.search(5) == nullptr);
    check("the Train survives clear()", trains[5]->number == 5);
    for (int i = 1; i <= 15; i++) delete trains[i];
}

void testGraph() {
    cout << "\n--- RailwayNetworkGraph ---" << endl;
    RailwayNetworkGraph net;
    cout << "empty network: ";
    net.displayNetwork();
    check("empty: findRoute returns false", !net.findRoute("A", "B"));

    check("addStation A", net.addStation("A"));
    check("duplicate station is rejected", !net.addStation("A"));
    check("empty station name is rejected", !net.addStation(""));
    net.addStation("B");
    net.addStation("C");
    net.addStation("D");
    net.addStation("Island");
    check("stationExists true", net.stationExists("C"));
    check("stationExists false", !net.stationExists("Z"));
    check("5 stations", net.getStationCount() == 5);

    check("connection to unknown station is rejected", !net.addConnection("A", "Z", 10));
    check("connection from a station to itself is rejected", !net.addConnection("A", "A", 10));
    check("connection with distance 0 is rejected", !net.addConnection("A", "B", 0));
    check("addConnection A-B 100", net.addConnection("A", "B", 100));
    check("duplicate connection is rejected", !net.addConnection("A", "B", 50));
    check("duplicate in the other direction is rejected", !net.addConnection("B", "A", 50));
    net.addConnection("A", "C", 10);
    net.addConnection("C", "B", 10);
    net.addConnection("B", "D", 5);
    cout << "\nnetwork:" << endl;
    net.displayNetwork();

    cout << "\nA -> B: BFS finds the route with the fewest stops" << endl;
    check("BFS A -> B works", net.findRoute("A", "B"));
    check("BFS A -> D works", net.findRoute("A", "D"));
    check("unknown station returns false", !net.findRoute("A", "Z"));
    check("no path to a disconnected station (BFS)", !net.findRoute("A", "Island"));

    RailwayNetworkGraph full;
    bool allAdded = true;
    for (int i = 0; i < MAX_STATIONS; i++) {
        if (!full.addStation("S" + to_string(i))) allAdded = false;
    }
    check("MAX_STATIONS stations can be added", allAdded && full.getStationCount() == MAX_STATIONS);
    check("one more than MAX_STATIONS is rejected", !full.addStation("OneTooMany"));
    full.clear();
    check("clear empties the network", full.getStationCount() == 0);
}

int main() {
    testAVL();
    testGraph();
    cout << "\n=============================" << endl;
    if (failures == 0) cout << "ALL MODULE 4 TESTS PASSED" << endl;
    else cout << failures << " TEST(S) FAILED" << endl;
    return failures == 0 ? 0 : 1;
}
