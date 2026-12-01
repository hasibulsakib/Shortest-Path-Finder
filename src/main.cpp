
#include <iostream>
#include "Graph.h"
#include "Algorithms.h"

using namespace std;

int main() {
    Graph graph;

    cout << "====================================\n";
    cout << "       SHORTEST PATH FINDER\n";
    cout << "====================================\n";

    if (!graph.loadFromFile("data/roads.txt")) {
        cout << "Error: Cannot load roads.txt\n";
        return 1;
    }

    cout << "Road data loaded successfully!\n";
    cout << "Total Locations: " << graph.nodeCount() << "\n";

    string startName = "Mirpur 10 Metro Station";
    string goalName = "BUBT";

    int start = graph.getNodeId(startName);
    int goal = graph.getNodeId(goalName);

    if (start == -1 || goal == -1) {
        cout << "Error: Starting or destination location not found!\n";
        return 1;
    }

    cout << "\nStarting Point: " << startName << "\n";
    cout << "Destination: " << goalName << "\n";

    SearchResult dijkstraResult =
        dijkstra(graph, start, goal);

    SearchResult aStarResult =
        aStar(graph, start, goal);

    printResult(graph, dijkstraResult, "DIJKSTRA ALGORITHM");

    printResult(graph, aStarResult, "A* ALGORITHM");

    cout << "\n====================================\n";
    cout << "          COMPARISON\n";
    cout << "====================================\n";

    cout << "Dijkstra Distance: "
         << dijkstraResult.distance << " meters\n";

    cout << "A* Distance: "
         << aStarResult.distance << " meters\n";

    cout << "\nProject Completed Successfully!\n";

    return 0;
}
