#include "check.h"
#include "costmodel.h"

#include <cmath>

static bool approx(double a, double b)
{
    return std::fabs(a - b) < 1e-9;
}

// Граф с рис. 2: цепочка 0-1-2, цепочка 3-4-5 и гиперребро между ними.
static query makeFig2()
{
    query q(6);
    q.cardinality = {1000, 1000, 10, 500, 500, 100};

    std::string err;
    addEdge(q.g, singleton(0), singleton(1), 0.1, err);
    addEdge(q.g, singleton(1), singleton(2), 0.1, err);
    addEdge(q.g, singleton(3), singleton(4), 0.1, err);
    addEdge(q.g, singleton(4), singleton(5), 0.1, err);
    addEdge(q.g, all(3), all(6) & ~all(3), 0.01, err);
    return q;
}

int main()
{
    const query q = makeFig2();

    // Простое ребро в обоих порядках.
    CHECK(approx(joinSelectivity(q, singleton(0), singleton(1)), 0.1));
    CHECK(approx(joinSelectivity(q, singleton(1), singleton(0)), 0.1));
    CHECK(approx(joinSelectivity(q, singleton(3), singleton(4)), 0.1));
    CHECK(approx(joinSelectivity(q, singleton(4), singleton(3)), 0.1));

    // Ребро не соединяет эти множества.
    CHECK(approx(joinSelectivity(q, singleton(0), singleton(2)), 1.0));
    CHECK(approx(joinSelectivity(q, singleton(0), singleton(3)), 1.0));

    // Гиперребро применяется целиком.
    CHECK(approx(joinSelectivity(q, all(3), all(6) & ~all(3)), 0.01));

    // Гиперребро не применяется, если сторона не целиком внутри.
    CHECK(approx(joinSelectivity(q, singleton(0), singleton(3)), 1.0));
    CHECK(approx(joinSelectivity(q, singleton(0) | singleton(1),
                                 all(6) & ~all(3)), 1.0));

    // Ребро, обе стороны которого уже внутри s1, не применяется повторно.
    CHECK(approx(joinSelectivity(q, singleton(0) | singleton(1), singleton(2)), 0.1));

    // Два ребра между одной и той же парой перемножаются.
    {
        query d(2);
        std::string err;
        addEdge(d.g, singleton(0), singleton(1), 0.1, err);
        addEdge(d.g, singleton(0), singleton(1), 0.2, err);
        CHECK(approx(joinSelectivity(d, singleton(0), singleton(1)), 0.02));
    }

    // Кардинальность: |R0| * |R1| * sel = 1000 * 1000 * 0.1.
    CHECK(approx(joinCardinality(q, singleton(0), singleton(1),
                                 q.cardinality[0], q.cardinality[1]),
                 100000.0));

    // Без соединяющего ребра кардинальность — декартово произведение.
    CHECK(approx(joinCardinality(q, singleton(0), singleton(2),
                                 q.cardinality[0], q.cardinality[2]),
                 10000.0));

    // Соединение гиперребром: 1000 * 500 * 0.01 = 5000.
    CHECK(approx(joinCardinality(q, all(3), all(6) & ~all(3), 1000.0, 500.0),
                 500000.0 * 0.01));

    return checkResult();
}
