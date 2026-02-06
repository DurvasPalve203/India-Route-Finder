#ifndef GRAPH_H
#define GRAPH_H

#define MAX 200
#define INF 999999

typedef struct {
    int adjMatrix[MAX][MAX];
    char locations[MAX][50];
    int numLocations;
} Graph;

void initializeGraph(Graph *g);
int getLocationIndex(Graph *g, char name[]);
void addEdge(Graph *g, int from, int to, int distance);
void loadGraphFromIndiaDataset(Graph *g, const char *routeFile);
char* trim(char *str);

#endif
