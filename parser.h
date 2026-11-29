#ifndef PARSER_H
#define PARSER_H

#include "query.h"

#include <iosfwd>
#include <optional>
#include <string>

// Разбирает текстовое описание запроса:
//
//   relations <n>                 // обязательно первой строкой, 1..64
//   card <index> <value>          // кардинальность отношения, value > 0
//   edge <left> <right> <sel>     // стороны: 0, {0,1,2}; sel в (0, 1]
//
// Пустые строки и строки, начинающиеся с '#', игнорируются.
// При ошибке возвращает std::nullopt и заполняет error (с номером строки).
std::optional<query> parseQuery(std::istream& in, std::string& error);

#endif // PARSER_H
