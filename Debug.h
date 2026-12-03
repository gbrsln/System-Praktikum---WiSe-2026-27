#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>

#define DEBUG_LOG(...) do { \
    fprintf(sdterr, "[DEBUG] "); \
    fprintf(sdterr, __VA_ARGS__); \
    fprintf(sdterr, "\n"); \
} while (0)

#endif

