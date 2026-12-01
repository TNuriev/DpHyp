#include "bruteforce.h"
#include "check.h"
#include "dphyp.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <string>

namespace {

bool approxRel(double a, double b)
{
    if (a == b)
        return true;
    const double scale = std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
    return std::fabs(a - b) <= 1e-9 * scale;
}

// Проверяет, что узел плана согласован с ареной и запросом.
void validateNode(const query& q, const PlanArena& arena, int idx, NodeSet expected)
{
    const PlanNode& n = arena[idx];
    CHECK(n.relations == expected);

    if (n.left < 0) {
        CHECK(n.right < 0);
        CHECK((n.relations & (n.relations - 1)) == 0); // ровно один бит
        CHECK(approxRel(n.cardinality,
                        q.cardinality[static_cast<std::size_t>(minElement(n.relations))]));
        CHECK(n.cost == 0.0);
        return;
    }

    CHECK(n.right >= 0);
    const PlanNode& l = arena[n.left];
    const PlanNode& r = arena[n.right];
    CHECK((l.relations & r.relations) == 0);
    CHECK((l.relations | r.relations) == expected);
    CHECK(hasConnectingEdge(q.g, l.relations, r.relations));

    const double card =
        joinCardinality(q, l.relations, r.relations, l.cardinality, r.cardinality);
    CHECK(approxRel(n.cardinality, card));
    CHECK(approxRel(n.cost, l.cost + r.cost + card));

    validateNode(q, arena, n.left, l.relations);
    validateNode(q, arena, n.right, r.relations);
}

void checkAgainstBruteForce(const query& q)
{
    const double expected = bruteForceCost(q);
    CHECK(expected != std::numeric_limits<double>::infinity());

    const DphypResult result = dphyp(q);
    CHECK(result.plan.node >= 0);
    if (result.plan.node < 0)
        return;

    CHECK(approxRel(result.plan.cost, expected));
    validateNode(q, result.arena, result.plan.node, all(q.g.n));
}

query makeChain(int n, double sel, double baseCard)
{
    query q(n);
    for (int i = 0; i < n; ++i)
        q.cardinality[static_cast<std::size_t>(i)] = baseCard + static_cast<double>(i);

    std::string err;
    for (int i = 0; i + 1 < n; ++i) {
        const bool ok = addEdge(q.g, singleton(i), singleton(i + 1), sel, err);
        CHECK(ok);
    }
    return q;
}

query makeStar(int n, double sel)
{
    query q(n);
    for (int i = 0; i < n; ++i)
        q.cardinality[static_cast<std::size_t>(i)] = 100.0 + static_cast<double>(i);

    std::string err;
    for (int i = 1; i < n; ++i) {
        const bool ok = addEdge(q.g, singleton(0), singleton(i), sel, err);
        CHECK(ok);
    }
    return q;
}

query makeCycle(int n, double sel)
{
    query q = makeChain(n, sel, 100.0);
    std::string err;
    const bool ok = addEdge(q.g, singleton(n - 1), singleton(0), sel, err);
    CHECK(ok);
    return q;
}

query makeRandom(int n, std::mt19937& rng)
{
    std::uniform_real_distribution<double> card(10.0, 1000.0);
    std::uniform_real_distribution<double> sel(0.05, 0.9);
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    query q(n);
    for (int i = 0; i < n; ++i)
        q.cardinality[static_cast<std::size_t>(i)] = card(rng);

    std::string err;
    // Случайное остовное дерево гарантирует связность.
    for (int i = 1; i < n; ++i) {
        std::uniform_int_distribution<int> parent(0, i - 1);
        const bool ok = addEdge(q.g, singleton(i), singleton(parent(rng)), sel(rng), err);
        CHECK(ok);
    }

    // Дополнительные рёбра.
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (chance(rng) < 0.3) {
                const bool ok = addEdge(q.g, singleton(i), singleton(j), sel(rng), err);
                CHECK(ok);
            }
        }
    }
    return q;
}

} // namespace

int main()
{
    // Одно отношение.
    {
        query q(1);
        q.cardinality = {42.0};
        const DphypResult r = dphyp(q);
        CHECK(r.plan.node >= 0);
        CHECK(r.plan.cost == 0.0);
        CHECK(r.plan.cardinality == 42.0);
        validateNode(q, r.arena, r.plan.node, all(1));
    }

    // Два отношения.
    {
        query q(2);
        q.cardinality = {100.0, 50.0};
        std::string err;
        CHECK(addEdge(q.g, singleton(0), singleton(1), 0.1, err));
        const DphypResult r = dphyp(q);
        CHECK(approxRel(r.plan.cost, 500.0));
        CHECK(approxRel(r.plan.cardinality, 500.0));
        checkAgainstBruteForce(q);
    }

    // Цепочки, звезда, цикл.
    checkAgainstBruteForce(makeChain(3, 0.1, 100.0));
    checkAgainstBruteForce(makeChain(5, 0.2, 50.0));
    checkAgainstBruteForce(makeChain(7, 0.5, 30.0));
    checkAgainstBruteForce(makeStar(6, 0.1));
    checkAgainstBruteForce(makeStar(8, 0.3));
    checkAgainstBruteForce(makeCycle(5, 0.4));
    checkAgainstBruteForce(makeCycle(7, 0.2));

    // Демо-граф с рис. 2 статьи (два треугольника + гиперребро).
    {
        query q(6);
        q.cardinality = {1000.0, 1000.0, 10.0, 500.0, 500.0, 100.0};
        std::string err;
        CHECK(addEdge(q.g, singleton(0), singleton(1), 0.1, err));
        CHECK(addEdge(q.g, singleton(1), singleton(2), 0.1, err));
        CHECK(addEdge(q.g, singleton(3), singleton(4), 0.1, err));
        CHECK(addEdge(q.g, singleton(4), singleton(5), 0.1, err));
        CHECK(addEdge(q.g, all(3), all(6) & ~all(3), 0.01, err));
        checkAgainstBruteForce(q);
    }

    // Гиперребро, где обе стороны состоят из нескольких отношений.
    {
        query q(4);
        q.cardinality = {100.0, 200.0, 300.0, 400.0};
        std::string err;
        CHECK(addEdge(q.g, singleton(0), singleton(1), 0.1, err));
        CHECK(addEdge(q.g, singleton(2), singleton(3), 0.1, err));
        CHECK(addEdge(q.g, all(2), all(4) & ~all(2), 0.01, err));
        checkAgainstBruteForce(q);
    }

    // Несвязный граф: плана нет.
    {
        query q(4);
        q.cardinality = {1.0, 1.0, 1.0, 1.0};
        std::string err;
        CHECK(addEdge(q.g, singleton(0), singleton(1), 0.5, err));
        CHECK(addEdge(q.g, singleton(2), singleton(3), 0.5, err));
        CHECK(!isConnected(q.g));
        const DphypResult r = dphyp(q);
        CHECK(r.plan.node < 0);
    }

    // Случайные связные графы.
    std::mt19937 rng(20240817u);
    for (int iter = 0; iter < 40; ++iter) {
        const int n = 4 + static_cast<int>(rng() % 5u); // 4..8
        const query q = makeRandom(n, rng);
        CHECK(isConnected(q.g));
        checkAgainstBruteForce(q);
    }
    for (int iter = 0; iter < 10; ++iter) {
        const int n = 9 + static_cast<int>(rng() % 2u); // 9..10
        const query q = makeRandom(n, rng);
        CHECK(isConnected(q.g));
        checkAgainstBruteForce(q);
    }

    // Верхняя граница: 64 отношения, all(64) без переполнений.
    {
        query q = makeChain(64, 0.5, 100.0);
        CHECK(isConnected(q.g));
        const DphypResult r = dphyp(q);
        CHECK(r.plan.node >= 0);
        if (r.plan.node >= 0) {
            CHECK(std::isfinite(r.plan.cost));
            validateNode(q, r.arena, r.plan.node, all(64));
        }
    }

    // Гиперребро {0} - {1,2} без связи внутри {1,2}: гиперграф связен,
    // но дерева соединений без cross product не существует.
    {
        query q(3);
        q.cardinality = {10.0, 20.0, 30.0};
        std::string err;
        CHECK(addEdge(q.g, singleton(0), singleton(1) | singleton(2), 0.5, err));
        CHECK(isConnected(q.g));
        const DphypResult r = dphyp(q);
        CHECK(r.plan.node < 0);
    }

    return checkResult();
}
