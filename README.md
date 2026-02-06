# India Route Finder

India Route Finder is a web-based application that finds the shortest route between Indian cities using graph algorithms. It demonstrates practical implementation of Data Structures and Algorithms with real-world city navigation and visualization.

## Features
- Shortest route calculation between Indian cities
- Dijkstra’s Algorithm (with and without heap optimization)
- Breadth-First Search (BFS)
- City dataset analysis
- Web-based visualization interface

## Algorithms Used
- Graph data structures
- Dijkstra’s Algorithm
- Breadth-First Search (BFS)

## Project Structure
- `main.cpp` – Core algorithm execution
- `graph.cpp / graph.h` – Graph implementation
- `dijkstra.cpp / dijkstra.h` – Dijkstra algorithm
- `dijkstra_heap.cpp / dijkstra_heap.h` – Optimized Dijkstra
- `bfs.cpp` – BFS traversal
- `analysis.cpp / analysis.h` – Graph analysis utilities
- `app.py` – Flask web application
- `templates/index.html` – Web interface
- `indian-cities-dataset.csv` – Indian cities dataset

## Usage
Compile and run the algorithm core, or start the web interface for interactive visualization.

```bash
# Build
g++ -o main main.cpp graph.cpp dijkstra.cpp dijkstra_heap.cpp bfs.cpp analysis.cpp

# Run algorithm
./main

# Run web interface
python app.py
