#include <iostream>
#include <ctime>
#include <string>
#include "graph.h"
#include "dijkstra.h"
#include "dijkstra_heap.h"

using namespace std;

void analyzeAlgorithms(Graph* g, int startIndex, int endIndex) {
    int distance[MAX], parent[MAX];
    clock_t startTime, endTime;
    double timeNormal, timeHeap;

    // --- Normal Dijkstra ---
    startTime = clock();
    dijkstra(g, startIndex, endIndex, distance, parent);
    endTime = clock();
    timeNormal = static_cast<double>(endTime - startTime) / CLOCKS_PER_SEC;

    // --- Heap Dijkstra ---
    startTime = clock();
    runDijkstraHeap(g, startIndex, endIndex);
    endTime = clock();
    timeHeap = static_cast<double>(endTime - startTime) / CLOCKS_PER_SEC;

    // --- Determine Faster Algorithm ---
    string fasterAlgo = (timeHeap < timeNormal)
        ? "Heap Dijkstra (O(E log V))"
        : "Array Dijkstra (O(V^2))";

    // --- Print for Flask (JSON-like stdout format) ---
    cout << "\n---ANALYSIS_START---\n";
    cout << "{\n";
    cout << "  \"NormalTime\": " << timeNormal << ",\n";
    cout << "  \"HeapTime\": " << timeHeap << ",\n";
    cout << "  \"Faster\": \"" << fasterAlgo << "\",\n";
    cout << "  \"ComplexityNormal\": \"O(V^2)\",\n";
    cout << "  \"ComplexityHeap\": \"O(E log V)\"\n";
    cout << "}\n";
    cout << "---ANALYSIS_END---\n";
}
