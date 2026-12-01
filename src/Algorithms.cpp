
#include "Algorithms.h"
#include <queue>
#include <algorithm>
#include <iostream>
#include <chrono>
#include <functional>
#include <limits>

using namespace std;

SearchResult dijkstra(const Graph& graph, int start, int goal) {
    auto begin = chrono::high_resolution_clock::now();

    int n = graph.nodeCount();

    vector<double> dist(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);

    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<pair<double, int>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    int explored = 0;

    while (!pq.empty()) {
        auto [currentDist, u] = pq.top();
        pq.pop();

        if (currentDist > dist[u]) {
            continue;
        }

        explored++;

        if (u == goal) {
            break;
        }

        for (const Edge& edge : graph.getNeighbors(u)) {
            int v = edge.to;
            double newDist = dist[u] + edge.distance;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                parent[v] = u;
                pq.push({newDist, v});
            }
        }
    }

    SearchResult result;
    result.distance = dist[goal];
    result.exploredNodes = explored;

    if (dist[goal] != numeric_limits<double>::infinity()) {
        for (int v = goal; v != -1; v = parent[v]) {
            result.path.push_back(v);
        }

        reverse(result.path.begin(), result.path.end());
    }

    auto end = chrono::high_resolution_clock::now();

    result.executionTime =
        chrono::duration<double, milli>(end - begin).count();

    return result;
}

SearchResult aStar(const Graph& graph, int start, int goal) {
    auto begin = chrono::high_resolution_clock::now();

    int n = graph.nodeCount();

    vector<double> gScore(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);

    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<pair<double, int>>
    > pq;

    gScore[start] = 0;
    pq.push({0, start});

    int explored = 0;

    while (!pq.empty()) {
        auto [fScore, u] = pq.top();
        pq.pop();

        if (u == goal) {
            explored++;
            break;
        }

        explored++;

        for (const Edge& edge : graph.getNeighbors(u)) {
            int v = edge.to;

            double newG = gScore[u] + edge.distance;

            if (newG < gScore[v]) {
                gScore[v] = newG;
                parent[v] = u;

                double heuristic = 0;

                double newF = newG + heuristic;

                pq.push({newF, v});
            }
        }
    }

    SearchResult result;
    result.distance = gScore[goal];
    result.exploredNodes = explored;

    if (gScore[goal] != numeric_limits<double>::infinity()) {
        for (int v = goal; v != -1; v = parent[v]) {
            result.path.push_back(v);
        }

        reverse(result.path.begin(), result.path.end());
    }

    auto end = chrono::high_resolution_clock::now();

    result.executionTime =
        chrono::duration<double, milli>(end - begin).count();

    return result;
}

void printResult(const Graph& graph,
                 const SearchResult& result,
                 const string& algorithmName) {

    cout << "\n========== " << algorithmName << " ==========\n";

    if (result.path.empty()) {
        cout << "No path found!\n";
        return;
    }

    cout << "Shortest Path:\n";

    for (int i = 0; i < (int)result.path.size(); i++) {
        cout << graph.getNodeName(result.path[i]);

        if (i + 1 < (int)result.path.size()) {
            cout << " -> ";
        }
    }

    cout << "\n";

    cout << "Total Distance: " << result.distance << " meters\n";
    cout << "Distance in KM: " << result.distance / 1000.0 << " km\n";
    cout << "Explored Nodes: " << result.exploredNodes << "\n";
    cout << "Execution Time: " << result.executionTime << " ms\n";
}
