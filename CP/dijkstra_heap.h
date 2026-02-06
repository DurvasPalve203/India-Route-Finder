#ifndef DIJKSTRA_HEAP_H
#define DIJKSTRA_HEAP_H

#include "graph.h"

// -------------------------------------------------------------
// HeapNode represents a vertex and its current distance value
// -------------------------------------------------------------
struct HeapNode {
    int vertex;
    int distance;
};

// -------------------------------------------------------------
// MinHeap stores HeapNodes and supports heap operations
// -------------------------------------------------------------
struct MinHeap {
    HeapNode heap[MAX];
    int size;
};

// -------------------------------------------------------------
// Function Declarations
// -------------------------------------------------------------

// Initialize and perform Dijkstra using a Min-Heap
void dijkstraHeap(Graph* g, int start, int end, int distance[], int parent[]);

// Display the path recursively (Heap version)
void printPathHeap(Graph* g, int parent[], int j);

// Wrapper function to run and print results neatly
void runDijkstraHeap(Graph* g, int start, int end);

#endif // DIJKSTRA_HEAP_H
