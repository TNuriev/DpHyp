#ifndef DPHYP_H
#define DPHYP_H

#include "costmodel.h"
#include "plan.h"

#include <cstddef>

// Окрестность N(S): узлы v, для которых существует ребро (u, v) с u ⊆ S
// и v ∩ S = ∅.
NodeSet neighborhood(const hypergraph& g, NodeSet s);

// Есть ли ребро, соединяющее s1 и s2: одна сторона целиком в s1,
// другая целиком в s2.
bool hasConnectingEdge(const hypergraph& g, NodeSet s1, NodeSet s2);

struct DphypResult {
    Plan plan;          // plan.node == -1, если план не найден
    PlanArena arena;
    std::size_t dpSize = 0;
};

// Строит оптимальный план для всего запроса. Для несвязного графа
// возвращает результат с plan.node == -1.
DphypResult dphyp(const query& q);

#endif // DPHYP_H
