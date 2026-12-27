#ifndef TREE_H
#define TREE_H
#include <inttypes.h>
#include "table.h"
#include "include.h"
typedef struct hnode
{
    struct hnode *next[2];
    char c;
    uint32_t fre;
} hnode;
void free_htree(hnode *head);
void print_htree(hnode *head, uint8_t d);
hnode *make_htree(tablenode *ftable[]);
uint32_t char_count(tablenode *ftable[]);
#endif