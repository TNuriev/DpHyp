#ifndef PLAN_H
#define PLAN_H

#include "nodeset.h"

#include <cstddef>
#include <unordered_map>
#include <vector>

// Узел арены планов. Лист: left = right = -1.
struct PlanNode {
    NodeSet relations = 0;   // множество отношений поддерева
    int left = -1;
    int right = -1;
    double cardinality = 0.0;
    double cost = 0.0;
};

// Лучший план для множества отношений: стоимость, размер и узел арены.
struct Plan {
    double cost = 0.0;
    double cardinality = 0.0;
    int node = -1;
};

// Арена планов: узлы лежат в векторе, снаружи ходят индексы.
class PlanArena {
public:
    int addLeaf(NodeSet rel, double cardinality) {
        PlanNode n;
        n.relations = rel;
        n.cardinality = cardinality;
        nodes_.push_back(n);
        return static_cast<int>(nodes_.size()) - 1;
    }

    int addJoin(NodeSet rel, int left, int right, double cardinality, double cost) {
        PlanNode n;
        n.relations = rel;
        n.left = left;
        n.right = right;
        n.cardinality = cardinality;
        n.cost = cost;
        nodes_.push_back(n);
        return static_cast<int>(nodes_.size()) - 1;
    }

    const PlanNode& operator[](int i) const {
        return nodes_[static_cast<std::size_t>(i)];
    }

    int size() const { return static_cast<int>(nodes_.size()); }

private:
    std::vector<PlanNode> nodes_;
};

using DpTable = std::unordered_map<NodeSet, Plan>;

#endif // PLAN_H
