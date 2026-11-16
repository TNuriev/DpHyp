#include "check.h"
#include "nodeset.h"

int main()
{
    CHECK(singleton(0) == 1);
    CHECK(singleton(63) == (NodeSet{1} << 63));

    CHECK(all(0) == 0);
    CHECK(all(1) == 1);
    CHECK(all(4) == 0xF);
    CHECK(all(64) == ~NodeSet{0});

    CHECK(below(0) == 0);
    CHECK(below(8) == 0xFF);

    CHECK(isSubset(singleton(1), singleton(0) | singleton(1)));
    CHECK(!isSubset(singleton(2), singleton(0) | singleton(1)));
    CHECK(isSubset(0, singleton(5)));
    CHECK(isSubset(singleton(5), all(6)));

    CHECK(intersects(singleton(1), singleton(0) | singleton(1)));
    CHECK(!intersects(singleton(2), singleton(0) | singleton(1)));
    CHECK(disjoint(singleton(2), singleton(0) | singleton(1)));
    CHECK(!disjoint(singleton(1), singleton(0) | singleton(1)));

    CHECK(isEmpty(0));
    CHECK(!isEmpty(singleton(3)));

    CHECK(minElement(singleton(5)) == 5);
    CHECK(minElement(singleton(3) | singleton(7)) == 3);

    CHECK(lowestBit(singleton(5)) == singleton(5));
    CHECK(lowestBit(singleton(3) | singleton(7)) == singleton(3));

    CHECK(toString(all(4)) == "{0, 1, 2, 3}");
    CHECK(toString(0) == "{}");

    return checkResult();
}
