#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>

#define DEBUG_LOG(...) do { \
    fprintf(stderr, "[DEBUG] "); \
    fprintf(stderr, __VA_ARGS__); \
    fprintf(stderr, "\n"); \
} while (0)

#endif

