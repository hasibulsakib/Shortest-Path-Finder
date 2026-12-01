
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <unordered_map>

struct Edge {
    int to;
    double distance;
};

class Graph {
private:
    std::vector<std::string> nodeNames;
    std::unordered_map<std::string, int> nodeIds;
    std::vector<std::vector<Edge>> adjacencyList;

public:
    int addNode(const std::string& name);

    void addEdge(const std::string& from,
                 const std::string& to,
                 double distance);

    bool loadFromFile(const std::string& filename);

    int getNodeId(const std::string& name) const;

    const std::string& getNodeName(int id) const;

    const std::vector<Edge>& getNeighbors(int id) const;

    int nodeCount() const;
};

#endif
