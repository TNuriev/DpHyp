<h1 align="center">DPhyp</h1>

<p align="center">
  <strong>Оптимизатор порядка соединений для гиперграфов на C++20</strong><br>
  Реализация алгоритма <strong>DPhyp</strong> из статьи
  <em>G. Moerkotte, T. Neumann. «Dynamic Programming Strikes Back», SIGMOD 2008</em>
</p>

<p align="center">
  <img alt="C++20" src="docs/img/badges/cpp20.svg">
  <img alt="Build" src="docs/img/badges/cmake.svg">
  <img alt="Tests" src="docs/img/badges/tests.svg">
  <img alt="Platform" src="docs/img/badges/platform.svg">
</p>

---

## Содержание

- [О проекте](#о-проекте)
- [Возможности](#возможности)
- [Быстрый старт](#быстрый-старт)
- [Пример работы](#пример-работы)
- [Как это работает](#как-это-работает)
- [Основные функции](#основные-функции)
- [Формат запроса](#формат-запроса)
- [Тесты](#тесты)
- [Структура проекта](#структура-проекта)
- [Ограничения](#ограничения)
- [Источник](#источник)

## О проекте

DPhyp — это динамическое программирование по подмножествам отношений.
В отличие от классических `DPsize` и `DPsub`, алгоритм перебирает не все
разбиения, а только **csg-cmp-пары**: два непересекающихся связных множества
`S1` и `S2`, между которыми есть ребро. За счёт этого планы строятся только
для связных подмножеств, а декартовы произведения не рассматриваются.

Проект реализует учебный объём M0–M4:

- гиперграфы и гиперрёбра произвольной формы;
- до **64 отношений** — множества хранятся в `std::uint64_t`;
- DPhyp без SES/TES, non-inner joins и generalized hypergraph `(u, v, w)`;
- упрощённая стоимостная модель;
- классическая структура: заголовки в `include/`, реализации в `src/`;
- текстовый парсер, CLI, демо-запросы;
- тесты, включая сравнение с полным перебором.

## Возможности

| Раздел | Кратко |
| --- | --- |
| **Алгоритм** | `Solve`, `EmitCsg`, `EnumerateCsgRec`, `EmitCsgCmp`, `EnumerateCmpRec` |
| **Гиперрёбра** | стороны — произвольные множества отношений |
| **Валидация** | непустые непересекающиеся стороны, корректные индексы, `sel ∈ (0, 1]` |
| **Связность** | замыкание по гиперрёбрам, проверка перед запуском DP |
| **Планы** | арена `PlanArena`, таблица `dpTable`, печать дерева |
| **Ввод** | встроенные демо + текстовый файл / `stdin` |
| **Тесты** | 8 наборов, brute-force оракул, случайные графы, `n = 64` |

## Быстрый старт

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/DpHyp
```

Windows:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\DpHyp.exe
```

Запуск конкретного запроса:

```bash
./build/DpHyp examples/fig2.txt
./build/DpHyp -            # читать из stdin
```

## Пример работы

```text
$ ./build/DpHyp examples/fig2.txt
=== examples/fig2.txt ===
n=6
{0} | {1} sel=0.100000
{1} | {2} sel=0.100000
{3} | {4} sel=0.100000
{4} | {5} sel=0.100000
{0, 1, 2} | {3, 4, 5} sel=0.010000
dp entries: 13
cost: 2.50356e+08
cardinality: 2.5e+08
plan: ((R0 * (R1 * R2)) * (R3 * (R4 * R5)))
```

## Как это работает

Для каждого связного множества отношений `S` в `dpTable` хранится лучший план.
Новый план получается соединением двух связных непересекающихся множеств
`S1` и `S2`, если между ними есть ребро:

```text
S = S1 ∪ S2,   S1 ∩ S2 = ∅,
S1 и S2 связны,
∃(u, v) ∈ E:  u ⊆ S1,  v ⊆ S2.
```

`S1` называется **csg** (_connected subgraph_), `S2` — **cmp**
(_connected complement_). Окрестность `N(S)` подсказывает, какие отношения
можно добавить к `S`, поэтому перебираются только потенциально связные
расширения.

![Трассировка DPhyp](docs/img/trace.png)

_Рисунок 3 из статьи: трассировка DPhyp для гиперграфа с рис. 2._

Подробный разбор всех шагов, псевдокод и соответствие функциям кода:
**[docs/ALGORITHM.md](docs/ALGORITHM.md)**.

## Основные функции

| Функция / тип | Файл | Что делает |
| --- | --- | --- |
| `NodeSet` | `include/nodeset.h` | `std::uint64_t`, битовое множество отношений |
| `singleton`, `all`, `below` | `include/nodeset.h` | маски одного отношения, первых `n`, младших `i` |
| `isSubset`, `intersects`, `disjoint`, `isEmpty` | `include/nodeset.h` | проверки множеств |
| `minElement`, `lowestBit`, `toString` | `include/nodeset.h` | минимальный элемент, младший бит, печать |
| `addEdge` | `include/hypergraph.h`, `src/hypergraph.cpp` | валидирует и добавляет гиперребро |
| `isConnected` | `include/hypergraph.h`, `src/hypergraph.cpp` | связность гиперграфа |
| `joinSelectivity` | `include/costmodel.h`, `src/costmodel.cpp` | произведение селективностей соединяющих рёбер |
| `joinCardinality` | `include/costmodel.h`, `src/costmodel.cpp` | кардинальность результата соединения |
| `PlanNode`, `Plan`, `DpTable` | `include/plan.h` | узел арены, запись ДП, таблица |
| `PlanArena` | `include/plan.h` | хранение планов, снаружи — индексы |
| `neighborhood` | `include/dphyp.h`, `src/dphyp.cpp` | окрестность `N(S)` |
| `hasConnectingEdge` | `include/dphyp.h`, `src/dphyp.cpp` | есть ли ребро между `S1` и `S2` |
| `dphyp` | `include/dphyp.h`, `src/dphyp.cpp` | запускает `Solve`, возвращает план и арену |
| `Context::emitCsg` | `src/dphyp.cpp` | перебирает дополнения для `S1` |
| `Context::enumerateCsgRec` | `src/dphyp.cpp` | перечисляет связные расширения `S1` |
| `Context::enumerateCmpRec` | `src/dphyp.cpp` | рекурсивно достраивает дополнение |
| `Context::emitCsgCmp` | `src/dphyp.cpp` | соединяет планы и обновляет `dpTable` |
| `forEachSubsetBySize` | `src/dphyp.cpp` | перебор подмножеств по возрастанию мощности |
| `toString`, `explain` | `include/plan_print.h`, `src/plan_print.cpp` | печать дерева плана и стоимости |
| `parseQuery` | `include/parser.h`, `src/parser.cpp` | разбор текстового формата |
| `demoFig2`, `demoChain`, `demoStar`, `demoClique`, `demoHyper` | `include/demo.h`, `src/demo.cpp` | встроенные демо-запросы |
| `bruteForceCost` | `tests/bruteforce.h` | оракул полного перебора для тестов |

## Формат запроса

```text
# комментарий
relations 4

card 0 100
card 1 200
card 2 300
card 3 400

edge 0 1 0.1
edge {2, 3} {0, 1} 0.01
```

| Команда | Описание |
| --- | --- |
| `relations <n>` | число отношений, `1..64`; обязательная первая строка |
| `card <index> <value>` | кардинальность отношения, `value > 0`; по умолчанию `1` |
| `edge <left> <right> <sel>` | гиперребро; сторона — `0` или `{0, 1, 2}` |

Стороны ребра не должны пересекаться, индексы должны быть `< n`,
селективность — в `(0, 1]`. Пустые строки и всё после `#` игнорируются.
Гиперграф должен быть связным.

## Тесты

Тесты по умолчанию выключены, чтобы в дереве проекта был один исполняемый файл:

```bash
cmake -S . -B build-tests -G Ninja -DDHPYP_BUILD_TESTS=ON
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```

Что проверяется:

- битовые операции и валидация гиперрёбер;
- cost model и арена планов;
- DPhyp против полного перебора на цепочках, звёздах, циклах, кликах,
  гиперрёбрах и случайных графах `n = 4..10`;
- корректность каждого узла построенного плана;
- цепочка из 64 отношений и `all(64)`;
- парсер: корректные запросы, комментарии, все виды ошибок;
- демо-запросы.

## Структура проекта

```text
DpHyp/
├── CMakeLists.txt
├── include/               # заголовочные файлы
│   ├── nodeset.h          # битовые множества
│   ├── hypergraph.h       # гиперрёбра, валидация, связность
│   ├── query.h            # гиперграф + кардинальности
│   ├── costmodel.h        # селективность и кардинальность
│   ├── plan.h             # арена планов и dpTable
│   ├── dphyp.h            # ядро алгоритма
│   ├── plan_print.h       # печать плана
│   ├── parser.h           # текстовый формат
│   └── demo.h             # демо-запросы
├── src/                   # реализации
│   ├── hypergraph.cpp
│   ├── costmodel.cpp
│   ├── dphyp.cpp
│   ├── plan_print.cpp
│   ├── parser.cpp
│   ├── demo.cpp
│   └── main.cpp           # CLI
├── examples/fig2.txt      # пример запроса
├── docs/
│   ├── ALGORITHM.md       # подробная сводка по алгоритму
│   └── img/               # псевдокод и иллюстрации
└── tests/                 # CTest + brute-force оракул
```

## Ограничения

- Нет SES/TES-оптимизаций и агрессивных отсечений.
- Поддерживаются только inner joins.
- Нет generalized hypergraph `(u, v, w)` с предикатами на ребре.
- Стоимостная модель упрощённая: `card1 * card2 * ∏ sel`.
- Сложность экспоненциальна по числу отношений; практически — небольшие
  запросы (до ~15–20 отношений без специальных отсечений).
- Связный гиперграф не всегда допускает дерево соединений без декартова
  произведения; в таком случае возвращается «плана нет».

## Источник

G. Moerkotte, T. Neumann. **Dynamic Programming Strikes Back**.
_Proceedings of the 2008 ACM SIGMOD International Conference on Management of
Data_, pp. 539–552.

Фрагменты статьи в `docs/img/` приведены для учебных целей; права на них
принадлежат авторам и ACM.
