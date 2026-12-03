#include "parser.h"

#include <cctype>
#include <charconv>
#include <cmath>
#include <istream>
#include <system_error>
#include <vector>

namespace {

bool isSpace(char c)
{
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

// Разбивает строку на токены. Содержимое { ... } считается одним токеном,
// поэтому внутри фигурных скобок пробелы допустимы.
std::vector<std::string> tokenize(const std::string& line)
{
    std::vector<std::string> tokens;
    std::string current;
    int depth = 0;

    for (char c : line) {
        if (c == '#')
            break;
        if (c == '{') {
            ++depth;
            current += c;
        } else if (c == '}') {
            if (depth > 0)
                --depth;
            current += c;
        } else if (isSpace(c) && depth == 0) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }

    if (!current.empty())
        tokens.push_back(current);
    return tokens;
}

bool parseInt(const std::string& text, int& value)
{
    if (text.empty())
        return false;
    const char* first = text.data();
    const char* last = first + text.size();
    const auto result = std::from_chars(first, last, value);
    return result.ec == std::errc{} && result.ptr == last;
}

bool parseDouble(const std::string& text, double& value)
{
    if (text.empty())
        return false;
    const char* first = text.data();
    const char* last = first + text.size();
    const auto result = std::from_chars(first, last, value);
    return result.ec == std::errc{} && result.ptr == last;
}

bool parseNodeSet(const std::string& token, int n, NodeSet& out, std::string& error)
{
    out = 0;
    if (token.empty()) {
        error = "empty relation set";
        return false;
    }

    if (token.front() != '{') {
        int value = 0;
        if (!parseInt(token, value)) {
            error = "bad relation index: " + token;
            return false;
        }
        if (value < 0 || value >= n) {
            error = "relation index out of range: " + token;
            return false;
        }
        out = singleton(value);
        return true;
    }

    if (token.size() < 2 || token.back() != '}') {
        error = "bad relation set: " + token;
        return false;
    }

    const std::string inner = token.substr(1, token.size() - 2);
    if (inner.empty()) {
        error = "empty relation set";
        return false;
    }

    std::size_t pos = 0;
    while (true) {
        const std::size_t comma = inner.find(',', pos);
        std::string part = inner.substr(
            pos, comma == std::string::npos ? std::string::npos : comma - pos);

        const std::size_t begin = part.find_first_not_of(" \t\r");
        const std::size_t end = part.find_last_not_of(" \t\r");
        if (begin == std::string::npos) {
            error = "empty relation in set: " + token;
            return false;
        }
        part = part.substr(begin, end - begin + 1);

        int value = 0;
        if (!parseInt(part, value)) {
            error = "bad relation index in set: " + part;
            return false;
        }
        if (value < 0 || value >= n) {
            error = "relation index out of range: " + part;
            return false;
        }
        if (intersects(out, singleton(value))) {
            error = "duplicate relation in set: " + part;
            return false;
        }
        out |= singleton(value);

        if (comma == std::string::npos)
            break;
        pos = comma + 1;
    }
    return true;
}

std::string linePrefix(int line)
{
    return "line " + std::to_string(line) + ": ";
}

} // namespace

std::optional<query> parseQuery(std::istream& in, std::string& error)
{
    error.clear();
    std::optional<query> q;
    std::string line;
    int lineNo = 0;

    while (std::getline(in, line)) {
        ++lineNo;
        const std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty())
            continue;

        const std::string prefix = linePrefix(lineNo);
        const std::string& cmd = tokens.front();

        if (!q) {
            if (cmd != "relations") {
                error = prefix + "expected 'relations <n>' first";
                return std::nullopt;
            }
            if (tokens.size() != 2) {
                error = prefix + "expected 'relations <n>'";
                return std::nullopt;
            }

            int n = 0;
            if (!parseInt(tokens[1], n)) {
                error = prefix + "bad relation count: " + tokens[1];
                return std::nullopt;
            }
            if (n < 1 || n > kMaxNodes) {
                error = prefix + "relation count must be in [1, 64]";
                return std::nullopt;
            }
            q.emplace(n);
            continue;
        }

        if (cmd == "relations") {
            error = prefix + "'relations' appears more than once";
            return std::nullopt;
        }

        if (cmd == "card") {
            if (tokens.size() != 3) {
                error = prefix + "expected 'card <index> <value>'";
                return std::nullopt;
            }

            int index = 0;
            double value = 0.0;
            if (!parseInt(tokens[1], index) || index < 0 || index >= q->g.n) {
                error = prefix + "bad relation index: " + tokens[1];
                return std::nullopt;
            }
            if (!parseDouble(tokens[2], value) || !std::isfinite(value) || value <= 0.0) {
                error = prefix + "bad cardinality: " + tokens[2];
                return std::nullopt;
            }
            q->cardinality[static_cast<std::size_t>(index)] = value;
            continue;
        }

        if (cmd == "edge") {
            if (tokens.size() != 4) {
                error = prefix + "expected 'edge <left> <right> <selectivity>'";
                return std::nullopt;
            }

            NodeSet left = 0;
            NodeSet right = 0;
            std::string setError;
            if (!parseNodeSet(tokens[1], q->g.n, left, setError)) {
                error = prefix + setError;
                return std::nullopt;
            }
            if (!parseNodeSet(tokens[2], q->g.n, right, setError)) {
                error = prefix + setError;
                return std::nullopt;
            }

            double selectivity = 0.0;
            if (!parseDouble(tokens[3], selectivity)) {
                error = prefix + "bad selectivity: " + tokens[3];
                return std::nullopt;
            }

            std::string edgeError;
            if (!addEdge(q->g, left, right, selectivity, edgeError)) {
                error = prefix + edgeError;
                return std::nullopt;
            }
            continue;
        }

        error = prefix + "unknown command: " + cmd;
        return std::nullopt;
    }

    if (!q) {
        error = "missing 'relations <n>' line";
        return std::nullopt;
    }
    if (!isConnected(q->g)) {
        error = "hypergraph is not connected";
        return std::nullopt;
    }
    return q;
}
