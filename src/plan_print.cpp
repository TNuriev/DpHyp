#include "plan_print.h"

#include <sstream>

std::string toString(const PlanArena& arena, int node)
{
    const PlanNode& n = arena[node];
    if (n.left < 0) {
        // Лист: ровно одно отношение.
        if (n.relations != 0 && (n.relations & (n.relations - 1)) == 0)
            return "R" + std::to_string(minElement(n.relations));
        return toString(n.relations);
    }
    return "(" + toString(arena, n.left) + " * " + toString(arena, n.right) + ")";
}

std::string explain(const PlanArena& arena, int node)
{
    const PlanNode& n = arena[node];
    std::ostringstream os;
    os << "cost=" << n.cost << " card=" << n.cardinality
       << " plan=" << toString(arena, node);
    return os.str();
}
