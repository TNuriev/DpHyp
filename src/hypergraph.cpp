#include "hypergraph.h"

#include <cmath>

bool addEdge(hypergraph& g, NodeSet left, NodeSet right, double selectivity, std::string& error){

    if (g.n < 1 || g.n > kMaxNodes) {
        error = "hypergraph has invalid n";
        return false;
    }

    if (isEmpty(left) || isEmpty(right)){
        error = "edge side is empty";
        return false;
    }

    if (!disjoint(left, right)) {
        error = "edge sides overlap: " + toString(left) + " / " + toString(right);
        return false;
    }

    if (!isSubset(left | right, all(g.n))) {
        error = "edge refers to relation >= n: " + toString(left | right);
        return false;
    }

    if (!std::isfinite(selectivity) || selectivity <= 0.0 || selectivity > 1.0) {
        error = "selectivity out of (0, 1]";
        return false;
    }

    g.edges.push_back(hyperedge{left, right, selectivity});
    return true;
}

bool isConnected(const hypergraph& g){

    if (g.n < 1 || g.n > kMaxNodes) return false;

    NodeSet reached = singleton(0);
    bool changed = true;
    while (changed){
        changed = false;
        for (const hyperedge& e : g.edges) {
            NodeSet blob = e.left | e.right;
            if (intersects(blob, reached) && !isSubset(blob, reached)) {
                reached |= blob;
                changed = true;
            }
        }
    }

    return reached == all(g.n);
}

std::string toString(const hypergraph& g)
{
    std::string out = "n=" + std::to_string(g.n) + "\n";
    for (const hyperedge& e : g.edges) {
        out += toString(e.left) + " | " + toString(e.right)
        + " sel=" + std::to_string(e.selectivity) + "\n";
    }
    return out;
}