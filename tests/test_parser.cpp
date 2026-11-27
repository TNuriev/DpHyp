#include "check.h"
#include "parser.h"

#include <sstream>
#include <string>

namespace {

std::optional<query> parse(const std::string& text, std::string& error)
{
    std::istringstream in(text);
    return parseQuery(in, error);
}

void expectError(const std::string& text)
{
    std::string error;
    const std::optional<query> q = parse(text, error);
    CHECK(!q.has_value());
    CHECK(!error.empty());
}

} // namespace

int main()
{
    // Корректный запрос: комментарии, кардинальности, обычное и гиперребро.
    {
        std::string error;
        const std::optional<query> q = parse(R"(
            # демо-запрос
            relations 4
            card 0 100
            card 1 200
            card 2 300
            card 3 400
            edge 0 1 0.1
            edge {2, 3} {0, 1} 0.01
        )",
                                             error);

        CHECK(q.has_value());
        CHECK(error.empty());
        if (q) {
            CHECK(q->g.n == 4);
            CHECK(q->g.edges.size() == 2);
            CHECK(q->cardinality[0] == 100.0);
            CHECK(q->cardinality[3] == 400.0);
            CHECK(q->g.edges[0].left == singleton(0));
            CHECK(q->g.edges[0].right == singleton(1));
            CHECK(q->g.edges[1].left == (singleton(2) | singleton(3)));
            CHECK(q->g.edges[1].right == (singleton(0) | singleton(1)));
            CHECK(q->g.edges[1].selectivity == 0.01);
        }
    }

    // Кардинальности по умолчанию.
    {
        std::string error;
        const std::optional<query> q = parse("relations 2\nedge 0 1 0.5\n", error);
        CHECK(q.has_value());
        if (q) {
            CHECK(q->cardinality[0] == 1.0);
            CHECK(q->cardinality[1] == 1.0);
        }
    }

    // Одно отношение.
    {
        std::string error;
        const std::optional<query> q = parse("relations 1\n", error);
        CHECK(q.has_value());
    }

    expectError("");
    expectError("card 0 1\nrelations 1\n");
    expectError("relations 0\n");
    expectError("relations 65\n");
    expectError("relations two\n");
    expectError("relations 2\ncard 2 10\n");
    expectError("relations 2\ncard 0 0\n");
    expectError("relations 2\ncard 0 -5\n");
    expectError("relations 2\ncard 0 nan\n");
    expectError("relations 2\nedge 0 2 0.1\n");
    expectError("relations 2\nedge 0 0 0.1\n");
    expectError("relations 2\nedge 0 1 0\n");
    expectError("relations 2\nedge 0 1 2\n");
    expectError("relations 2\nedge {0} {} 0.1\n");
    expectError("relations 2\nedge {0,0} 1 0.1\n");
    expectError("relations 3\nedge 0 1 0.1\n");
    expectError("relations 2\nfoo\n");
    expectError("relations 2\nrelations 2\n");
    expectError("relations 2\nedge 0 1\n");
    expectError("relations 2\nedge 0 1 0.1 extra\n");
    expectError("relations 2\ncard 0\n");

    return checkResult();
}
