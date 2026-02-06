#include <iostream>
#include <cstring>
#include "graph.h"

#define MAX_QUEUE 200

using namespace std;

struct Queue {
    int items[MAX_QUEUE];
    int front, rear;

    Queue() : front(-1), rear(-1) {}

    bool isEmpty() const {
        return front == -1;
    }

    void enqueue(int value) {
        if (rear == MAX_QUEUE - 1)
            return;
        if (front == -1)
            front = 0;
        rear++;
        items[rear] = value;
    }

    int dequeue() {
        if (isEmpty())
            return -1;
        int item = items[front];
        if (front >= rear)
            front = rear = -1;
        else
            front++;
        return item;
    }
};

// --- BFS Traversal ---
void bfs(Graph* g, int startIndex) {
    int visited[MAX] = {0};
    Queue q;

    visited[startIndex] = 1;
    q.enqueue(startIndex);

    cout << "\nBFS Traversal starting from " << g->locations[startIndex] << ":\n";

    while (!q.isEmpty()) {
        int current = q.dequeue();
        cout << g->locations[current] << " ";

        for (int i = 0; i < g->numLocations; i++) {
            if (g->adjMatrix[current][i] != INF && !visited[i] && i != current) {
                visited[i] = 1;
                q.enqueue(i);
            }
        }
    }
    cout << "\n";
}

// --- BFS Reachability Check ---
int isReachableBFS(Graph* g, int startIndex, int endIndex) {
    int visited[MAX] = {0};
    Queue q;

    visited[startIndex] = 1;
    q.enqueue(startIndex);

    while (!q.isEmpty()) {
        int current = q.dequeue();
        if (current == endIndex)
            return 1;

        for (int i = 0; i < g->numLocations; i++) {
            if (g->adjMatrix[current][i] != INF && !visited[i] && i != current) {
                visited[i] = 1;
                q.enqueue(i);
            }
        }
    }
    return 0;
}
