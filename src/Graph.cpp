
#include "Graph.h"
#include <fstream>
#include <sstream>
#include <algorithm>

int Graph::addNode(const std::string& name) {
    if (nodeIds.count(name)) {
        return nodeIds[name];
    }

    int id = nodeNames.size();

    nodeNames.push_back(name);
    nodeIds[name] = id;
    adjacencyList.push_back({});

    return id;
}

void Graph::addEdge(const std::string& from,
                    const std::string& to,
                    double distance) {
    int u = addNode(from);
    int v = addNode(to);

    adjacencyList[u].push_back({v, distance});
    adjacencyList[v].push_back({u, distance});
}

bool Graph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::stringstream ss(line);

        std::string from, to;
        double distance;

        if (std::getline(ss, from, '|') &&
            std::getline(ss, to, '|') &&
            (ss >> distance)) {

            addEdge(from, to, distance);
        }
    }

    file.close();
    return true;
}

int Graph::getNodeId(const std::string& name) const {
    auto it = nodeIds.find(name);

    if (it == nodeIds.end()) {
        return -1;
    }

    return it->second;
}

const std::string& Graph::getNodeName(int id) const {
    return nodeNames.at(id);
}

const std::vector<Edge>& Graph::getNeighbors(int id) const {
    return adjacencyList.at(id);
}

int Graph::nodeCount() const {
    return nodeNames.size();
}
