#include "dphyp.h"

#include <utility>

namespace {

// Перебирает непустые подмножества n по возрастанию мощности.
// Порядок важен: EmitCsg(S1 ∪ N) может порождать планы для других
// подмножеств того же уровня, и они должны быть готовы до обработки.
template <typename Fn>
void forEachSubsetBySize(NodeSet n, Fn&& fn)
{
    int bits[kMaxNodes];
    int count = 0;
    for (NodeSet t = n; t != 0; t &= t - 1)
        bits[count++] = minElement(t);

    for (int k = 1; k <= count; ++k) {
        int idx[kMaxNodes];
        for (int i = 0; i < k; ++i)
            idx[i] = i;

        while (true) {
            NodeSet sub = 0;
            for (int i = 0; i < k; ++i)
                sub |= singleton(bits[idx[i]]);
            fn(sub);

            int i = k - 1;
            while (i >= 0 && idx[i] == count - k + i)
                --i;
            if (i < 0)
                break;
            ++idx[i];
            for (int j = i + 1; j < k; ++j)
                idx[j] = idx[j - 1] + 1;
        }
    }
}

struct Context {
    const query& q;
    PlanArena arena;
    DpTable dp;

    explicit Context(const query& q_) : q(q_) {}

    void emitCsg(NodeSet s1);
    void enumerateCsgRec(NodeSet s1, NodeSet x);
    void emitCsgCmp(NodeSet s1, NodeSet s2);
    void enumerateCmpRec(NodeSet s1, NodeSet s2, NodeSet x);
};

// EmitCsgCmp(S1, S2): соединить лучшие планы S1 и S2 и обновить dpTable[S1∪S2].
void Context::emitCsgCmp(NodeSet s1, NodeSet s2)
{
    const auto it1 = dp.find(s1);
    const auto it2 = dp.find(s2);
    if (it1 == dp.end() || it2 == dp.end())
        return;

    const Plan& p1 = it1->second;
    const Plan& p2 = it2->second;
    const NodeSet s = s1 | s2;
    const double card = joinCardinality(q, s1, s2, p1.cardinality, p2.cardinality);
    const double cost = p1.cost + p2.cost + card;

    const auto it = dp.find(s);
    if (it != dp.end() && cost >= it->second.cost)
        return;

    const int node = arena.addJoin(s, p1.node, p2.node, card, cost);
    dp[s] = Plan{cost, card, node};
}

// EnumerateCmpRec(S1, S2, X): достроить дополнение S2 до csg-cmp-пары.
void Context::enumerateCmpRec(NodeSet s1, NodeSet s2, NodeSet x)
{
    const NodeSet n = neighborhood(q.g, s2) & ~x;

    forEachSubsetBySize(n, [&](NodeSet sub) {
        const NodeSet s2n = s2 | sub;
        if (dp.find(s2n) != dp.end() && hasConnectingEdge(q.g, s1, s2n))
            emitCsgCmp(s1, s2n);
    });

    x |= n;
    forEachSubsetBySize(n, [&](NodeSet sub) {
        enumerateCmpRec(s1, s2 | sub, x);
    });
}

// EmitCsg(S1): породить все дополнения S2, начиная с одиночных узлов.
void Context::emitCsg(NodeSet s1)
{
    // Запрещаем всё, что меньше min(S1), чтобы не порождать дубликаты.
    const NodeSet x = s1 | below(minElement(s1));
    const NodeSet n = neighborhood(q.g, s1) & ~x;

    // Перебор по убыванию номера узла.
    for (int v = q.g.n - 1; v >= 0; --v) {
        if ((n & singleton(v)) == 0)
            continue;
        const NodeSet s2 = singleton(v);
        if (hasConnectingEdge(q.g, s1, s2))
            emitCsgCmp(s1, s2);
        enumerateCmpRec(s1, s2, x);
    }
}

// EnumerateCsgRec(S1, X): расширить связную компоненту S1.
void Context::enumerateCsgRec(NodeSet s1, NodeSet x)
{
    const NodeSet n = neighborhood(q.g, s1) & ~x;

    // Сначала EmitCsg для всех подмножеств, затем рекурсия — так порядок
    // обхода остаётся пригодным для динамического программирования.
    forEachSubsetBySize(n, [&](NodeSet sub) {
        const NodeSet s1n = s1 | sub;
        if (dp.find(s1n) != dp.end())
            emitCsg(s1n);
    });

    x |= n;
    forEachSubsetBySize(n, [&](NodeSet sub) {
        enumerateCsgRec(s1 | sub, x);
    });
}

} // namespace

NodeSet neighborhood(const hypergraph& g, NodeSet s)
{
    NodeSet n = 0;
    for (const hyperedge& e : g.edges) {
        if (isSubset(e.left, s) && disjoint(e.right, s))
            n |= e.right;
        if (isSubset(e.right, s) && disjoint(e.left, s))
            n |= e.left;
    }
    return n;
}

bool hasConnectingEdge(const hypergraph& g, NodeSet s1, NodeSet s2)
{
    for (const hyperedge& e : g.edges) {
        if ((isSubset(e.left, s1) && isSubset(e.right, s2)) ||
            (isSubset(e.right, s1) && isSubset(e.left, s2)))
            return true;
    }
    return false;
}

DphypResult dphyp(const query& q)
{
    DphypResult result;
    if (q.g.n < 1 || q.g.n > kMaxNodes || !isConnected(q.g))
        return result;

    Context ctx(q);

    // Инициализация dpTable планами для одиночных отношений.
    for (int v = 0; v < q.g.n; ++v) {
        const double card = q.cardinality[static_cast<std::size_t>(v)];
        const int node = ctx.arena.addLeaf(singleton(v), card);
        ctx.dp[singleton(v)] = Plan{0.0, card, node};
    }

    // Solve: обход по убыванию, B_v = {w | w < v} ∪ {v} = all(v + 1).
    for (int v = q.g.n - 1; v >= 0; --v) {
        ctx.emitCsg(singleton(v));
        ctx.enumerateCsgRec(singleton(v), all(v + 1));
    }

    const auto it = ctx.dp.find(all(q.g.n));
    if (it != ctx.dp.end())
        result.plan = it->second;

    result.arena = std::move(ctx.arena);
    result.dpSize = ctx.dp.size();
    return result;
}
