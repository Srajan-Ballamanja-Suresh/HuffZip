#ifndef INCLUDE_H
#define INCLUDE_H
#include <stdlib.h>
#include <stdio.h>
static inline void abort_huffman(const char *caller, const char *msg)
{
    printf("\n\n\033[31m%s: %s\033[0m\n\n",caller, msg);
    exit(EXIT_FAILURE);
}
#endif