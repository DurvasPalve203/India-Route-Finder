#include <iostream>
#include "graph.h"
using namespace std;

void dijkstra(Graph* g, int start, int end, int distance[], int parent[]) {
    int visited[MAX] = {0};

    // Initialize all distances and parents
    for (int i = 0; i < g->numLocations; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[start] = 0;

    // Main Dijkstra loop
    for (int count = 0; count < g->numLocations - 1; count++) {
        int minDist = INF, u = -1;

        // Pick the vertex with the minimum distance value
        for (int v = 0; v < g->numLocations; v++) {
            if (!visited[v] && distance[v] <= minDist) {
                minDist = distance[v];
                u = v;
            }
        }

        // If no vertex is reachable, stop
        if (u == -1)
            break;

        visited[u] = 1;

        // Relax all adjacent vertices
        for (int v = 0; v < g->numLocations; v++) {
            if (!visited[v] && g->adjMatrix[u][v] != INF) {
                int newDist = distance[u] + g->adjMatrix[u][v];
                if (newDist < distance[v]) {
                    distance[v] = newDist;
                    parent[v] = u;
                }
            }
        }
    }
}
