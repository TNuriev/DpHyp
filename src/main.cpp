#include "demo.h"
#include "dphyp.h"
#include "parser.h"
#include "plan_print.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>

namespace {

void run(const std::string& name, const query& q)
{
    std::cout << "=== " << name << " ===\n";
    std::cout << toString(q.g);

    const DphypResult result = dphyp(q);
    if (result.plan.node < 0) {
        std::cout << "no plan (no connected join tree without cross products)\n\n";
        return;
    }

    std::cout << "dp entries: " << result.dpSize << "\n";
    std::cout << "cost: " << result.plan.cost << "\n";
    std::cout << "cardinality: " << result.plan.cardinality << "\n";
    std::cout << "plan: " << toString(result.arena, result.plan.node) << "\n\n";
}

int runFile(const std::string& path)
{
    std::string error;
    std::optional<query> q;

    if (path == "-") {
        q = parseQuery(std::cin, error);
    } else {
        std::ifstream file(path);
        if (!file) {
            std::cerr << "cannot open " << path << "\n";
            return 1;
        }
        q = parseQuery(file, error);
    }

    if (!q) {
        std::cerr << path << ": " << error << "\n";
        return 1;
    }

    run(path, *q);
    return 0;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc > 2) {
        std::cerr << "usage: DpHyp [query-file | -]\n";
        return 2;
    }

    if (argc == 2) {
        try {
            return runFile(argv[1]);
        } catch (const std::exception& e) {
            std::cerr << "error: " << e.what() << "\n";
            return 1;
        }
    }

    run("fig. 2 (hypergraph)", demoFig2());
    run("chain", demoChain(6));
    run("star", demoStar(6));
    run("clique", demoClique(5));
    run("hyperedge", demoHyper());
    return 0;
}
