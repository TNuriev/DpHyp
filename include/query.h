#ifndef QUERY_H
#define QUERY_H

#include "hypergraph.h"

#include <vector>

// Запрос: структура соединений + статистика по отношениям.
// cardinality[i] — оценка числа строк отношения i.
struct query {
    explicit query(int n) : g(n), cardinality(n, 1.0) {}

    hypergraph g;
    std::vector<double> cardinality;
};

#endif // QUERY_H
