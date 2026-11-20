#ifndef CHECK_H
#define CHECK_H

#include <iostream>

inline int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << __FILE__ << ":" << __LINE__                         \
                      << ": CHECK failed: " #cond "\n";                      \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

inline int checkResult()
{
    if (g_failures == 0) {
        std::cout << "OK\n";
        return 0;
    }
    std::cerr << g_failures << " failure(s)\n";
    return 1;
}

#endif // CHECK_H
