#include "costmodel.h"

#include <cassert>

double joinSelectivity(const query& q, NodeSet s1, NodeSet s2)
{
    assert(disjoint(s1, s2));

    double sel = 1.0;
    for (const hyperedge& e : q.g.edges) {
        // Порядок сторон не важен: ребро неупорядоченное.
        const bool forward  = isSubset(e.left, s1) && isSubset(e.right, s2);
        const bool backward = isSubset(e.right, s1) && isSubset(e.left, s2);
        if (forward || backward)
            sel *= e.selectivity;
    }
    return sel;
}

double joinCardinality(const query& q, NodeSet s1, NodeSet s2,
                       double card1, double card2)
{
    return card1 * card2 * joinSelectivity(q, s1, s2);
}
