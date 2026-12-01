
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Graph.h"
#include <vector>
#include <string>

struct SearchResult {
    std::vector<int> path;
    double distance;
    int exploredNodes;
    double executionTime;
};

SearchResult dijkstra(const Graph& graph, int start, int goal);

SearchResult aStar(const Graph& graph, int start, int goal);

void printResult(const Graph& graph,
                 const SearchResult& result,
                 const std::string& algorithmName);

#endif
