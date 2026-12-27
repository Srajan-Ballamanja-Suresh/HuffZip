#ifndef TABLE_H
#define TABLE_H
#include <stdlib.h>
#include <stdio.h>
#include "include.h"
#include <inttypes.h>
#define SIZE ((1 << sizeof(uint8_t)*8) + 1)
typedef struct tablenode
{
    char c;
    uint32_t fre;
} tablenode;
void populate_ftable(tablenode *ftable[], const char *filename);
uint8_t len_ftable(tablenode *ftable[]);
void sort_ftable(tablenode *ftable[]);
void print_ftable(tablenode *ftable[]);
void free_table(tablenode *ftable[]);
uint32_t char_count(tablenode *ftable[]);
#endif