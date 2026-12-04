#ifndef COSTMODEL_H
#define COSTMODEL_H

#include "query.h"

// Произведение селективностей всех рёбер, соединяющих s1 и s2.
// Требует disjoint(s1, s2): в DPhyp соединяются только непересекающиеся
// множества. Ребро применяется ровно один раз — когда его стороны впервые
// оказались по разные стороны соединения.
double joinSelectivity(const query& q, NodeSet s1, NodeSet s2);

// |s1 ⋈ s2| = |s1| * |s2| * joinSelectivity(q, s1, s2)
double joinCardinality(const query& q, NodeSet s1, NodeSet s2,
                       double card1, double card2);

#endif // COSTMODEL_H
