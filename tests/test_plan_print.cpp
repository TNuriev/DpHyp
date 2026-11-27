#include "check.h"
#include "plan_print.h"

int main()
{
    PlanArena arena;
    const int r0 = arena.addLeaf(singleton(0), 10.0);
    const int r1 = arena.addLeaf(singleton(1), 20.0);
    const int r2 = arena.addLeaf(singleton(2), 30.0);
    const int j01 = arena.addJoin(singleton(0) | singleton(1), r0, r1, 100.0, 100.0);
    const int j012 = arena.addJoin(all(3), j01, r2, 500.0, 600.0);

    CHECK(toString(arena, r0) == "R0");
    CHECK(toString(arena, r2) == "R2");
    CHECK(toString(arena, j01) == "(R0 * R1)");
    CHECK(toString(arena, j012) == "((R0 * R1) * R2)");

    const std::string text = explain(arena, j012);
    CHECK(text.find("cost=600") != std::string::npos);
    CHECK(text.find("card=500") != std::string::npos);
    CHECK(text.find("((R0 * R1) * R2)") != std::string::npos);

    return checkResult();
}
