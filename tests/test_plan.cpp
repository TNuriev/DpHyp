#include "check.h"
#include "plan.h"

int main()
{
    PlanArena arena;
    const int leaf0 = arena.addLeaf(singleton(0), 100.0);
    const int leaf1 = arena.addLeaf(singleton(1), 50.0);

    CHECK(arena.size() == 2);
    CHECK(arena[leaf0].left == -1);
    CHECK(arena[leaf0].right == -1);
    CHECK(arena[leaf0].cardinality == 100.0);
    CHECK(arena[leaf1].cardinality == 50.0);

    const int join = arena.addJoin(singleton(0) | singleton(1),
                                   leaf0, leaf1, 500.0, 650.0);
    CHECK(arena[join].left == leaf0);
    CHECK(arena[join].right == leaf1);
    CHECK(arena[join].relations == (singleton(0) | singleton(1)));
    CHECK(arena[join].cardinality == 500.0);
    CHECK(arena[join].cost == 650.0);

    // Индексы не должны «съезжать» при росте арены.
    for (int i = 0; i < 100; ++i)
        arena.addLeaf(singleton(2), 1.0);

    CHECK(arena[leaf0].cardinality == 100.0);
    CHECK(arena[join].left == leaf0);
    CHECK(arena[join].right == leaf1);

    DpTable dp;
    dp[singleton(0)] = Plan{0.0, 100.0, leaf0};
    CHECK(dp.count(singleton(0)) == 1);
    CHECK(dp.count(singleton(1)) == 0);
    CHECK(dp[singleton(0)].node == leaf0);
    CHECK(dp[singleton(0)].cardinality == 100.0);

    return checkResult();
}
