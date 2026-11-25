#include "demo.h"

#include <string>

namespace {

// Параметры демо-запросов заведомо корректны, поэтому результат можно
// не проверять. В случае ошибки ребро просто не добавится.
void link(query& q, NodeSet left, NodeSet right, double selectivity)
{
    std::string err;
    (void)addEdge(q.g, left, right, selectivity, err);
}

} // namespace

query demoFig2()
{
    query q(6);
    q.cardinality = {1000.0, 1000.0, 10.0, 500.0, 500.0, 100.0};
    link(q, singleton(0), singleton(1), 0.1);
    link(q, singleton(1), singleton(2), 0.1);
    link(q, singleton(3), singleton(4), 0.1);
    link(q, singleton(4), singleton(5), 0.1);
    link(q, all(3), all(6) & ~all(3), 0.01);
    return q;
}

query demoChain(int n)
{
    query q(n);
    for (int i = 0; i < n; ++i)
        q.cardinality[static_cast<std::size_t>(i)] = 100.0 + 10.0 * static_cast<double>(i);

    for (int i = 0; i + 1 < n; ++i)
        link(q, singleton(i), singleton(i + 1), 0.1);
    return q;
}

query demoStar(int n)
{
    query q(n);
    q.cardinality[0] = 1000.0;
    for (int i = 1; i < n; ++i) {
        q.cardinality[static_cast<std::size_t>(i)] = 100.0;
        link(q, singleton(0), singleton(i), 0.1);
    }
    return q;
}

query demoClique(int n)
{
    query q(n);
    for (int i = 0; i < n; ++i)
        q.cardinality[static_cast<std::size_t>(i)] = 100.0;

    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            link(q, singleton(i), singleton(j), 0.05);
    return q;
}

query demoHyper()
{
    query q(4);
    q.cardinality = {100.0, 200.0, 300.0, 400.0};
    link(q, singleton(0), singleton(1), 0.1);
    link(q, singleton(2), singleton(3), 0.1);
    link(q, all(2), all(4) & ~all(2), 0.01);
    return q;
}
