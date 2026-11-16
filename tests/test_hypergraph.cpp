#include "check.h"
#include "hypergraph.h"

#include <limits>

int main()
{
    std::string err;

    // Валидное простое ребро.
    {
        hypergraph g(4);
        CHECK(addEdge(g, singleton(0), singleton(1), 0.1, err));
        CHECK(g.edges.size() == 1);
    }

    // Пустые стороны.
    {
        hypergraph g(4);
        CHECK(!addEdge(g, 0, singleton(1), 0.1, err));
        CHECK(!addEdge(g, singleton(0), 0, 0.1, err));
        CHECK(g.edges.empty());
    }

    // Пересечение сторон.
    {
        hypergraph g(4);
        CHECK(!addEdge(g, singleton(0) | singleton(1),
                           singleton(1) | singleton(2), 0.1, err));
        CHECK(g.edges.empty());
    }

    // Индекс >= n.
    {
        hypergraph g(4);
        CHECK(!addEdge(g, singleton(0), singleton(4), 0.1, err));
        CHECK(g.edges.empty());
    }

    // Селективность вне (0, 1].
    {
        hypergraph g(4);
        CHECK(!addEdge(g, singleton(0), singleton(1), 0.0, err));
        CHECK(!addEdge(g, singleton(0), singleton(1), 1.5, err));
        CHECK(!addEdge(g, singleton(0), singleton(1),
                       std::numeric_limits<double>::quiet_NaN(), err));
        CHECK(g.edges.empty());
    }

    // Невалидный n.
    {
        hypergraph g(0);
        CHECK(!addEdge(g, singleton(0), singleton(1), 0.1, err));
    }

    // Связность: один узел без рёбер.
    {
        hypergraph g(1);
        CHECK(isConnected(g));
    }

    // Несвязность: два узла без рёбер.
    {
        hypergraph g(2);
        CHECK(!isConnected(g));
    }

    // Цепочка 0-1-2-3.
    {
        hypergraph g(4);
        addEdge(g, singleton(0), singleton(1), 0.1, err);
        addEdge(g, singleton(1), singleton(2), 0.1, err);
        addEdge(g, singleton(2), singleton(3), 0.1, err);
        CHECK(isConnected(g));
    }

    // Две отдельные компоненты.
    {
        hypergraph g(4);
        addEdge(g, singleton(0), singleton(1), 0.1, err);
        addEdge(g, singleton(2), singleton(3), 0.1, err);
        CHECK(!isConnected(g));
    }

    // Гиперребро покрывает все узлы.
    {
        hypergraph g(6);
        addEdge(g, all(3), all(6) & ~all(3), 0.01, err);
        CHECK(isConnected(g));
    }

    // Левая сторона не была целиком внутри reached, но блоб задел
    // достижимое — узел 2 всё равно должен стать достижимым.
    {
        hypergraph g(4);
        addEdge(g, singleton(0), singleton(1), 0.1, err);
        addEdge(g, singleton(1) | singleton(2), singleton(3), 0.1, err);
        CHECK(isConnected(g));
    }

    // Граф с рис. 2 статьи.
    {
        hypergraph g(6);
        addEdge(g, singleton(0), singleton(1), 0.1, err);
        addEdge(g, singleton(1), singleton(2), 0.1, err);
        addEdge(g, singleton(3), singleton(4), 0.1, err);
        addEdge(g, singleton(4), singleton(5), 0.1, err);
        addEdge(g, all(3), all(6) & ~all(3), 0.01, err);
        CHECK(isConnected(g));
    }

    return checkResult();
}
