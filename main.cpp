#include "costmodel.h"

#include <iostream>

int main()
{
    // Демо-запрос: граф с рис. 2 статьи.
    query q(6);
    q.cardinality = {1000, 1000, 10, 500, 500, 100};

    std::string err;
    bool ok = true;
    ok = addEdge(q.g, singleton(0), singleton(1), 0.1, err) && ok;
    ok = addEdge(q.g, singleton(1), singleton(2), 0.1, err) && ok;
    ok = addEdge(q.g, singleton(3), singleton(4), 0.1, err) && ok;
    ok = addEdge(q.g, singleton(4), singleton(5), 0.1, err) && ok;
    ok = addEdge(q.g, all(3), all(6) & ~all(3), 0.01, err) && ok;

    if (!ok) {
        std::cerr << "addEdge failed: " << err << "\n";
        return 1;
    }

    std::cout << toString(q.g);
    std::cout << "connected: " << isConnected(q.g) << "\n";

    const double card01 = joinCardinality(q, singleton(0), singleton(1),
                                          q.cardinality[0], q.cardinality[1]);
    std::cout << "|R0 join R1| = " << card01 << "\n";

    const double card012 = joinCardinality(q, singleton(0) | singleton(1),
                                           singleton(2), card01, q.cardinality[2]);
    std::cout << "|(R0 join R1) join R2| = " << card012 << "\n";

    return 0;
}
