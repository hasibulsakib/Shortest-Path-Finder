# Shortest Path Finder

## Project Overview

This project finds the shortest road path from
Mirpur 10 Metro Station to BUBT.

## Algorithms

1. Dijkstra Algorithm
2. A\* Search Algorithm

## Technologies

- C++
- C++17
- Graph
- Adjacency List
- Priority Queue

## Features

- Loads road data from a text file.
- Represents roads using a weighted graph.
- Finds the shortest path.
- Displays total distance in meters and kilometers.
- Counts explored nodes.
- Measures execution time.
- Compares Dijkstra and A\*.

## Assumptions

- Roads are treated as bidirectional.
- Distances are measured in meters.
- A\* currently uses a zero heuristic because
  verified geographic coordinates are unavailable.

## Compile

g++ -std=c++17 src/main.cpp src/Graph.cpp src/Algorithms.cpp -o shortest_path

## Run

./shortest_path
