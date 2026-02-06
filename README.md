# City Navigation and Analysis Project

A data science project for analyzing and finding shortest paths in Indian cities using various graph algorithms.

## Features
- Graph implementation with multiple pathfinding algorithms
- Dijkstra's algorithm (with and without heaps)
- BFS traversal
- City dataset analysis
- Web interface for visualization

## Project Structure
- `main.cpp` - Main application entry point
- `graph.cpp/h` - Graph data structure implementation
- `dijkstra.cpp/h` - Dijkstra's shortest path algorithm
- `dijkstra_heap.cpp/h` - Dijkstra's algorithm with heap optimization
- `bfs.cpp` - Breadth-first search implementation
- `analysis.cpp/h` - Graph analysis utilities
- `app.py` - Flask web application
- `templates/index.html` - Web interface
- `indian-cities-dataset.csv` - City dataset

## Building
```bash
g++ -o main main.cpp graph.cpp dijkstra.cpp dijkstra_heap.cpp bfs.cpp analysis.cpp
```

## Running
```bash
./main
```

## Web Interface
```bash
python app.py
```
