#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cctype>
#include "graph.h"

using namespace std;

// -------------------------------------------------------------
// Helper: Trim whitespace from both ends of a string
// -------------------------------------------------------------
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

// -------------------------------------------------------------
// Helper: Convert a string to lowercase
// -------------------------------------------------------------
string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(),
              [](unsigned char c) { return tolower(c); });
    return str;
}

// -------------------------------------------------------------
// Initialize Graph
// -------------------------------------------------------------
void initializeGraph(Graph* g) {
    g->numLocations = 0;
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            g->adjMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

// -------------------------------------------------------------
// Get index of location by name (case-insensitive)
// -------------------------------------------------------------
int getLocationIndex(Graph* g, const string& name) {
    string target = toLowerCase(trim(name));
    for (int i = 0; i < g->numLocations; i++) {
        string stored = toLowerCase(g->locations[i]);
        if (stored == target)
            return i;
    }
    return -1;
}

// -------------------------------------------------------------
// Add edge between two nodes
// -------------------------------------------------------------
void addEdge(Graph* g, int from, int to, int distance) {
    if (g->adjMatrix[from][to] == INF || distance < g->adjMatrix[from][to]) {
        g->adjMatrix[from][to] = distance;
        g->adjMatrix[to][from] = distance;
    }
}

// -------------------------------------------------------------
// Add new location if not present, else return existing index
// -------------------------------------------------------------
int addOrGetLocation(Graph* g, const string& name) {
    int index = getLocationIndex(g, name);
    if (index == -1) {
        if (g->numLocations >= MAX) {
            cerr << "ERROR: Maximum number of locations reached." << endl;
            return -1;
        }
        g->locations[g->numLocations] = trim(name);
        g->numLocations++;
        index = g->numLocations - 1;
    }
    return index;
}

// -------------------------------------------------------------
// Load graph data from CSV file (India dataset)
// Format: City1,City2,Distance
// -------------------------------------------------------------
void loadGraphFromIndiaDataset(Graph* g, const string& routeFile) {
    ifstream file(routeFile);

    if (!file.is_open()) {
        cerr << "ERROR: Could not open dataset file: " << routeFile << endl;
        return;
    }

    initializeGraph(g);

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string fromName, toName, distStr;

        getline(ss, fromName, ',');
        getline(ss, toName, ',');
        getline(ss, distStr, '\n');

        fromName = trim(fromName);
        toName = trim(toName);
        distStr = trim(distStr);

        if (!fromName.empty() && !toName.empty() && !distStr.empty()) {
            int distance = stoi(distStr);
            int from = addOrGetLocation(g, fromName);
            int to = addOrGetLocation(g, toName);

            if (from != -1 && to != -1 && distance > 0) {
                addEdge(g, from, to, distance);
            }
        }
    }

    file.close();

    cout << "✅ Graph loaded successfully with " << g->numLocations << " locations.\n";

    cout << "\nList of loaded cities:\n";
    for (int i = 0; i < g->numLocations; i++) {
        cout << i + 1 << ". " << g->locations[i] << "\n";
    }

    // Uncomment for debug output:
    /*
    cout << "\n--- Loaded Routes ---\n";
    for (int i = 0; i < g->numLocations; i++) {
        for (int j = 0; j < g->numLocations; j++) {
            if (g->adjMatrix[i][j] != INF && i != j) {
                cout << g->locations[i] << " -> " << g->locations[j]
                     << " : " << g->adjMatrix[i][j] << " km\n";
            }
        }
    }
    cout << "----------------------\n";
    */
}
