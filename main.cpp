#include "demo.h"
#include "dphyp.h"
#include "plan_print.h"

#include <iostream>
#include <string>

namespace {

void run(const std::string& name, const query& q)
{
    std::cout << "=== " << name << " ===\n";
    std::cout << toString(q.g);

    const DphypResult result = dphyp(q);
    if (result.plan.node < 0) {
        std::cout << "no plan (hypergraph is not connected)\n\n";
        return;
    }

    std::cout << "dp entries: " << result.dpSize << "\n";
    std::cout << "cost: " << result.plan.cost << "\n";
    std::cout << "cardinality: " << result.plan.cardinality << "\n";
    std::cout << "plan: " << toString(result.arena, result.plan.node) << "\n\n";
}

} // namespace

int main()
{
    run("fig. 2 (hypergraph)", demoFig2());
    run("chain", demoChain(6));
    run("star", demoStar(6));
    run("clique", demoClique(5));
    run("hyperedge", demoHyper());
    return 0;
}
