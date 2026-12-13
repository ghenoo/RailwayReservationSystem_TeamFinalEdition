#pragma once
// ===== Module 4 : Graph (adjacency list) of stations + Route Finder =====
#include "common.h"

struct EdgeNode {
    int to;                // index of the neighbour station
    int distance;          // km
    EdgeNode* next;
};

struct Station {
    string name;
    EdgeNode* head;
};

class RailwayNetworkGraph {
    Station vertices[MAX_STATIONS];
    int numStations;
    int indexOf(const string& name) const;
public:
    RailwayNetworkGraph();
    ~RailwayNetworkGraph();
    RailwayNetworkGraph(const RailwayNetworkGraph&) = delete;
    RailwayNetworkGraph& operator=(const RailwayNetworkGraph&) = delete;

    bool addStation(const string& name);
    bool addConnection(const string& from, const string& to, int distance);
    bool stationExists(const string& name) const;
    bool findRoute(const string& start, const string& end) const;
    void displayNetwork() const;
    int getStationCount() const;
    void clear();
};
