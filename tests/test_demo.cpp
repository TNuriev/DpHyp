#include "bruteforce.h"
#include "check.h"
#include "demo.h"

#include <algorithm>
#include <cmath>

namespace {

bool approxRel(double a, double b)
{
    if (a == b)
        return true;
    const double scale = std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
    return std::fabs(a - b) <= 1e-9 * scale;
}

void check(const query& q)
{
    CHECK(isConnected(q.g));
    const double expected = bruteForceCost(q);
    CHECK(expected != std::numeric_limits<double>::infinity());

    const DphypResult r = dphyp(q);
    CHECK(r.plan.node >= 0);
    if (r.plan.node >= 0)
        CHECK(approxRel(r.plan.cost, expected));
}

} // namespace

int main()
{
    check(demoFig2());
    check(demoChain(6));
    check(demoStar(6));
    check(demoClique(5));
    check(demoHyper());
    return checkResult();
}
