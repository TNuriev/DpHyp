#ifndef NODESET_H
#define NODESET_H

#include <bit>
#include <cassert>
#include <cstdint>
#include <string>
#include <type_traits>



//nodeset::nodeset() { }
using NodeSet = std::uint64_t;

static_assert(std::is_unsigned_v<NodeSet>);
static_assert(sizeof(NodeSet) == 8);

inline constexpr int kMaxNodes = 64;

// создается новый NodeSet в котором будет число вершины в графа
// спарава будут голые нули
constexpr NodeSet singleton(int i){
    assert(0 <= i && i < kMaxNodes);
    return NodeSet{1} << i;
}

// фишка с вычитанием: предположим программа получает на вход 4,
// тогда множество двигается на 4 бита влево
// получаем 16 в десятичной -> 10000 в двоичной
// => 10000 - 1 = 01111 ->получили все вершины до 4
constexpr NodeSet all(int n){
    assert(0 <= n && n <= kMaxNodes);
    if (n == kMaxNodes) return ~NodeSet{0};
    return (NodeSet{1} << n) - 1;
}


// {w | w < i}; то же, что all(i),
// но сделаем аллиас как в статье
constexpr NodeSet below(int i){
    assert(0 <= i && i <= kMaxNodes);
    return all(i);
}
//идея проверки меняем биты в super на противоположные
// и если sub и новый super не имеют пересечения, то все ок
constexpr bool isSubset(NodeSet sub, NodeSet super){
    return (sub & ~super) == 0;
}

constexpr bool intersects(NodeSet a, NodeSet b) {
    return (a & b) != 0;
}

constexpr bool disjoint(NodeSet a, NodeSet b) {
    return (a & b) == 0;
}


constexpr bool isEmpty(NodeSet s) {
    return s == 0;
}

constexpr int minElement(NodeSet s){
    assert(s != 0);
    return std::countr_zero(s);
}

constexpr NodeSet lowestBit(NodeSet s){
    assert(s != 0);
    return s & (~s + 1);
}

inline std::string toString(NodeSet s) {
    std::string out = "{";
    bool first = true;
    for (int i = 0; i < kMaxNodes; ++i) {
        if (s & singleton(i)) {
            if (!first) out += ", ";
            out += std::to_string(i);
            first = false;
        }
    }
    out += "}";
    return out;
}

#endif // NODESET_H