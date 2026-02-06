#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

// -------------------------------------------------------------
// Function Declarations for Dijkstra (Array-based version)
// -------------------------------------------------------------

// Performs Dijkstra’s algorithm using adjacency matrix (O(V^2))
void dijkstra(Graph* g, int start, int end, int distance[], int parent[]);

// Prints the shortest path from start to end (recursive or iterative)
void printPath(Graph* g, int parent[], int start, int end);

#endif // DIJKSTRA_H
