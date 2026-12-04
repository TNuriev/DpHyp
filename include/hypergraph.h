#ifndef HYPERGRAPH_H
#define HYPERGRAPH_H

#include "nodeset.h"

#include <vector>
#include <string>

struct hyperedge {
    NodeSet left;
    NodeSet right;
    double selectivity;
};

struct hypergraph {
    explicit hypergraph(int n_) : n(n_) {}
    int n = 0;
    std::vector<hyperedge> edges;
};

bool addEdge(hypergraph& g, NodeSet left, NodeSet right, double selectivity, std::string& error);

bool isConnected(const hypergraph& g);

std::string toString(const hypergraph& g);

#endif // HYPERGRAPH_H
