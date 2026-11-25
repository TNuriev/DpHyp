#ifndef BRUTEFORCE_H
#define BRUTEFORCE_H

#include "dphyp.h"

#include <limits>
#include <vector>

// Связно ли подмножество s в индуцированном гиперграфе:
// используются только рёбра, обе стороны которых целиком лежат в s.
inline bool isConnectedSubset(const hypergraph& g, NodeSet s)
{
    if (isEmpty(s))
        return false;

    NodeSet reached = lowestBit(s);
    bool changed = true;
    while (changed) {
        changed = false;
        for (const hyperedge& e : g.edges) {
            if (!isSubset(e.left, s) || !isSubset(e.right, s))
                continue;
            const NodeSet blob = e.left | e.right;
            if (intersects(blob, reached) && !isSubset(blob, reached)) {
                reached |= blob;
                changed = true;
            }
        }
    }
    return reached == s;
}

// Минимальная стоимость по полному перебору всех csg-cmp-пар.
// Возвращает infinity, если плана нет. Работает для n <= ~12.
inline double bruteForceCost(const query& q)
{
    const int n = q.g.n;
    if (n < 1 || n > 16)
        return std::numeric_limits<double>::infinity();

    const int total = 1 << n;
    const double inf = std::numeric_limits<double>::infinity();

    std::vector<char> connected(static_cast<std::size_t>(total), 0);
    std::vector<double> cost(static_cast<std::size_t>(total), inf);
    std::vector<double> card(static_cast<std::size_t>(total), 0.0);

    for (int mask = 1; mask < total; ++mask)
        connected[static_cast<std::size_t>(mask)] =
            isConnectedSubset(q.g, static_cast<NodeSet>(mask)) ? 1 : 0;

    for (int i = 0; i < n; ++i) {
        const int mask = 1 << i;
        cost[static_cast<std::size_t>(mask)] = 0.0;
        card[static_cast<std::size_t>(mask)] = q.cardinality[static_cast<std::size_t>(i)];
    }

    for (int mask = 1; mask < total; ++mask) {
        if ((mask & (mask - 1)) == 0)
            continue;
        if (!connected[static_cast<std::size_t>(mask)])
            continue;

        for (int sub = (mask - 1) & mask; sub != 0; sub = (sub - 1) & mask) {
            const int other = mask ^ sub;
            if (sub > other)
                continue;
            if (!connected[static_cast<std::size_t>(sub)] ||
                !connected[static_cast<std::size_t>(other)])
                continue;
            if (cost[static_cast<std::size_t>(sub)] == inf ||
                cost[static_cast<std::size_t>(other)] == inf)
                continue;

            const NodeSet s1 = static_cast<NodeSet>(sub);
            const NodeSet s2 = static_cast<NodeSet>(other);
            if (!hasConnectingEdge(q.g, s1, s2))
                continue;

            const double c = card[static_cast<std::size_t>(sub)] *
                             card[static_cast<std::size_t>(other)] *
                             joinSelectivity(q, s1, s2);
            const double newCost =
                cost[static_cast<std::size_t>(sub)] +
                cost[static_cast<std::size_t>(other)] + c;

            if (newCost < cost[static_cast<std::size_t>(mask)]) {
                cost[static_cast<std::size_t>(mask)] = newCost;
                card[static_cast<std::size_t>(mask)] = c;
            }
        }
    }

    return cost[static_cast<std::size_t>(total - 1)];
}

#endif // BRUTEFORCE_H
