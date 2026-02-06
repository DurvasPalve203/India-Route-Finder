#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include "graph.h"
#include "dijkstra.h"
#include "dijkstra_heap.h"
#include "analysis.h"
#include "bfs.h" // include bfs declarations

using namespace std;

int main(int argc, char* argv[]) {
    Graph g;
    initializeGraph(&g);

    cout << "Loading locations and routes...\n";
    loadGraphFromIndiaDataset(&g, "indian-cities-dataset.csv");
    cout << "Graph loaded successfully with " << g.numLocations << " locations.\n";

    string start, end, algo = "normal";

    // --------------------------
    // Handle CLI or user input
    // --------------------------
    if (argc >= 3) {
        start = argv[1];
        end = argv[2];
        if (argc >= 4)
            algo = argv[3];
    } else {
        cout << "\nEnter start city: ";
        cin >> start;
        cout << "Enter destination city: ";
        cin >> end;
        cout << "Enter algorithm (normal/heap/bfs): ";
        cin >> algo;
    }

    // Convert algorithm name to lowercase
    transform(algo.begin(), algo.end(), algo.begin(),
              [](unsigned char c) { return tolower(c); });

    int startIndex = getLocationIndex(&g, start);
    int endIndex = getLocationIndex(&g, end);

    if (startIndex == -1) {
        cerr << "ERROR: Invalid start location: " << start << "\n";
        return 1;
    }
    if (endIndex == -1) {
        cerr << "ERROR: Invalid destination location: " << end << "\n";
        return 1;
    }

    // --------------------------
    // Algorithm Selection
    // --------------------------
    if (algo == "heap") {
        cout << "\nHEAP-BASED DIJKSTRA\n";
        runDijkstraHeap(&g, startIndex, endIndex);
    } 
    else if (algo == "bfs") {
        cout << "\nBFS TRAVERSAL\n";
        bfs(&g, startIndex);

        if (isReachableBFS(&g, startIndex, endIndex))
            cout << "\nA route exists between " << g.locations[startIndex]
                 << " and " << g.locations[endIndex] << ".\n";
        else
            cout << "\nNo direct or indirect route found between "
                 << g.locations[startIndex] << " and "
                 << g.locations[endIndex] << ".\n";
    } 
    else {
        cout << "\nARRAY-BASED DIJKSTRA\n";
        int distance[MAX], parent[MAX];
        dijkstra(&g, startIndex, endIndex, distance, parent);

        if (distance[endIndex] == INF) {
            cout << "No route found between " << start << " and " << end << ".\n";
        } else {
            cout << "Shortest distance from " << g.locations[startIndex]
                 << " to " << g.locations[endIndex] << ": "
                 << distance[endIndex] << " km\n";

            cout << "Path: ";
            int path[MAX];
            int count = 0;
            for (int v = endIndex; v != -1; v = parent[v])
                path[count++] = v;
            for (int i = count - 1; i >= 0; i--) {
                cout << g.locations[path[i]];
                if (i > 0) cout << " -> ";
            }
            cout << "\n";
        }
    }

    // --------------------------
    // Performance Analysis
    // --------------------------
    cout << "\n\nRunning Performance Analysis...\n";
    analyzeAlgorithms(&g, startIndex, endIndex);

    return 0;
}
