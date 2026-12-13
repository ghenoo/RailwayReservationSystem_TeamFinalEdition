//abdo men3em

#include "RailwayNetworkGraph.h"

#include <iostream>
using namespace std;

// Creates an empty network: no stations yet.
RailwayNetworkGraph::RailwayNetworkGraph() {
    numStations = 0;
    for (int i = 0; i < MAX_STATIONS; ++i) {
        vertices[i].head = nullptr;
    }
}

RailwayNetworkGraph::~RailwayNetworkGraph() {
    clear();
}

// Deletes every edge of every station and empties the network.
void RailwayNetworkGraph::clear() {
    for (int i = 0; i < numStations; ++i) {
        EdgeNode* curr = vertices[i].head;
        while (curr != nullptr) {
            EdgeNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        vertices[i].head = nullptr;
    }
    numStations = 0;
}

int RailwayNetworkGraph::getStationCount() const {
    return numStations;
}

// Returns the index of a station, or -1 if it does not exist.
int RailwayNetworkGraph::indexOf(const string& name) const {
    for (int i = 0; i < numStations; ++i) {
        if (vertices[i].name == name) {
            return i;
        }
    }
    return -1;
}

bool RailwayNetworkGraph::stationExists(const string& name) const {
    return indexOf(name) != -1;
}

// Adds a station. Returns false if the name is empty, already exists, or the network is full.
bool RailwayNetworkGraph::addStation(const string& name) {
    if (name.empty() || indexOf(name) != -1 || numStations == MAX_STATIONS) {
        return false;
    }
    vertices[numStations].name = name;
    vertices[numStations].head = nullptr;
    numStations++;
    return true;
}

// Returns the distance of the edge u -> v, or -1 if there is no such edge.
static int findEdgeDistance(const Station* stations, int u, int v) {
    EdgeNode* curr = stations[u].head;
    while (curr != nullptr) {
        if (curr->to == v) {
            return curr->distance;
        }
        curr = curr->next;
    }
    return -1;
}

// Adds one direction of a track (the new edge goes to the front of the list).
static void addDirectedEdge(Station* stations, int u, int v, int distance) {
    EdgeNode* edge = new EdgeNode{v, distance, stations[u].head};
    stations[u].head = edge;
}

// Adds an undirected connection. Returns false if a station is unknown, both names are the same,
// the distance is not positive, or the connection already exists.
bool RailwayNetworkGraph::addConnection(const string& from, const string& to, int distance) {
    int u = indexOf(from);
    int v = indexOf(to);
    if (u == -1 || v == -1 || u == v || distance <= 0) {
        return false;
    }
    if (findEdgeDistance(vertices, u, v) != -1) {
        return false;
    }
    addDirectedEdge(vertices, u, v, distance);
    addDirectedEdge(vertices, v, u, distance);
    return true;
}

// Displays every station and its adjacent connections.
void RailwayNetworkGraph::displayNetwork() const {
    if (numStations == 0) {
        cout << "  (no stations)" << endl;
        return;
    }

    for (int i = 0; i < numStations; ++i) {
        cout << "  " << vertices[i].name << " -> ";
        EdgeNode* curr = vertices[i].head;
        if (curr == nullptr) {
            cout << "(isolated)";
        }
        while (curr != nullptr) {
            cout << vertices[curr->to].name << " (" << curr->distance << " km)";
            if (curr->next != nullptr) {
                cout << ", ";
            }
            curr = curr->next;
        }
        cout << '\n';
    }
}

// Breadth-First Search: the route with the fewest stops.
static bool routeBFS(const Station* stations, int stationCount, int src, int dst) {
    if (src == dst) {
        cout << "  [BFS Fewest Stops] Origin and destination are the same: " << stations[src].name << " (0 stops, 0 km)\n";
        return true;
    }

    bool* visited = new bool[stationCount];
    int* parent = new int[stationCount];
    int* queue = new int[stationCount];

    for (int i = 0; i < stationCount; ++i) {
        visited[i] = false;
        parent[i] = -1;
    }

    int qFront = 0;
    int qBack = 0;
    visited[src] = true;
    queue[qBack++] = src;

    bool found = false;
    while (qFront < qBack) {
        int u = queue[qFront++];
        if (u == dst) {
            found = true;
            break;
        }
        EdgeNode* curr = stations[u].head;
        while (curr != nullptr) {
            int v = curr->to;
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                queue[qBack++] = v;
            }
            curr = curr->next;
        }
    }

    if (!found) {
        delete[] visited;
        delete[] parent;
        delete[] queue;
        return false;
    }

    int* path = new int[stationCount];
    int pathLen = 0;
    for (int cur = dst; cur != -1; cur = parent[cur]) {
        path[pathLen++] = cur;
    }

    int totalKm = 0;
    cout << "  [BFS - Fewest Stops Route] " << stations[src].name << " -> " << stations[dst].name << "\n    Path: ";
    for (int i = pathLen - 1; i >= 0; --i) {
        cout << stations[path[i]].name;
        if (i > 0) {
            int seg = findEdgeDistance(stations, path[i], path[i - 1]);
            totalKm += seg;
            cout << " --(" << seg << " km)--> ";
        }
    }
    cout << "\n    Total Hops/Segments: " << (pathLen - 1)
         << " | Total Distance: " << totalKm << " km\n";

    delete[] path;
    delete[] visited;
    delete[] parent;
    delete[] queue;
    return true;
}

// Finds and prints a route. Returns false if a station is unknown or no path exists.
bool RailwayNetworkGraph::findRoute(const string& start, const string& end) const {
    int src = indexOf(start);
    int dst = indexOf(end);
    if (src == -1 || dst == -1) {
        return false;
    }
    return routeBFS(vertices, numStations, src, dst);
}
