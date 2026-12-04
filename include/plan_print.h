#ifndef PLAN_PRINT_H
#define PLAN_PRINT_H

#include "plan.h"

#include <string>

// Дерево плана в виде ((R0 * R1) * R2). Символ * обозначает соединение.
std::string toString(const PlanArena& arena, int node);

// Стоимость, кардинальность и дерево плана одной строкой.
std::string explain(const PlanArena& arena, int node);

#endif // PLAN_PRINT_H
