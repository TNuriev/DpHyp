#ifndef DEMO_H
#define DEMO_H

#include "query.h"

// Гиперграф с рис. 2 статьи: два треугольника и гиперребро между ними.
query demoFig2();

// Цепочка R0 - R1 - ... - R(n-1).
query demoChain(int n);

// Звезда: R0 соединено с каждым из остальных отношений.
query demoStar(int n);

// Полный граф.
query demoClique(int n);

// Гиперребро между двумя связными парами отношений.
query demoHyper();

#endif // DEMO_H
