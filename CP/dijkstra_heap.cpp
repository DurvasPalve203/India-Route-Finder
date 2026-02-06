#include <iostream>
#include <climits>
#include "graph.h"

#define MAX_HEAP 1000

using namespace std;

// -------------------------
// STRUCT DEFINITIONS
// -------------------------
struct HeapNode {
    int vertex;
    int distance;
};

struct MinHeap {
    HeapNode heap[MAX_HEAP];
    int size;

    MinHeap() : size(0) {}

    bool isEmpty() const {
        return size == 0;
    }

    void swapNodes(HeapNode& a, HeapNode& b) {
        HeapNode temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[parent].distance > heap[index].distance) {
                swapNodes(heap[parent], heap[index]);
                index = parent;
            } else break;
        }
    }

    void heapifyDown(int index) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && heap[left].distance < heap[smallest].distance)
            smallest = left;
        if (right < size && heap[right].distance < heap[smallest].distance)
            smallest = right;

        if (smallest != index) {
            swapNodes(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

    void insert(int vertex, int distance) {
        if (size >= MAX_HEAP) return;
        heap[size].vertex = vertex;
        heap[size].distance = distance;
        size++;
        heapifyUp(size - 1);
    }

    HeapNode extractMin() {
        HeapNode minNode = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return minNode;
    }
};

// -------------------------
// DIJKSTRA USING MIN HEAP
// -------------------------
void dijkstraHeap(Graph* g, int start, int end, int distance[], int parent[]) {
    int visited[MAX] = {0};
    MinHeap heap;

    // Initialize distances
    for (int i = 0; i < g->numLocations; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[start] = 0;
    heap.insert(start, 0);

    while (!heap.isEmpty()) {
        HeapNode node = heap.extractMin();
        int u = node.vertex;

        if (visited[u]) continue;
        visited[u] = 1;

        if (u == end) break;

        // Relax edges
        for (int v = 0; v < g->numLocations; v++) {
            if (g->adjMatrix[u][v] != INF && !visited[v]) {
                int newDist = distance[u] + g->adjMatrix[u][v];
                if (newDist < distance[v]) {
                    distance[v] = newDist;
                    parent[v] = u;
                    heap.insert(v, newDist);
                }
            }
        }
    }
}

// -------------------------
// PATH RECONSTRUCTION
// -------------------------
void printPathHeap(Graph* g, int parent[], int j) {
    if (parent[j] == -1) {
        cout << g->locations[j];
        return;
    }
    printPathHeap(g, parent, parent[j]);
    cout << " -> " << g->locations[j];
}

// -------------------------
// RUNNER FUNCTION
// -------------------------
void runDijkstraHeap(Graph* g, int start, int end) {
    int distance[MAX], parent[MAX];

    dijkstraHeap(g, start, end, distance, parent);

    if (distance[end] == INF) {
        cout << "No path found between " << g->locations[start]
             << " and " << g->locations[end] << "." << endl;
        return;
    }

    cout << "\n[Min-Heap Dijkstra Result]";
    cout << "\nShortest Distance: " << distance[end] << " km" << endl;
    cout << "Path: ";
    printPathHeap(g, parent, end);
    cout << "\n";
}
