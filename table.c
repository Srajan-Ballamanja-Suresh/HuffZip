#include "includes/table.h"
tablenode *find_tablenode(tablenode *ftable[], char c)
{
    for(uint32_t i = 0; ftable[i]; i++) {
        if(ftable[i]->c == c) return ftable[i];
    }
    return NULL;
} 
void populate_ftable(tablenode *ftable[], const char *filename)
{
    uint32_t n = 0;
    tablenode *t = NULL;
    FILE *file = fopen(filename, "r");
    if(!file) abort_huffman(__func__, "UNABLE TO ACCESS FILE");
    uint32_t i;
    while((i = fgetc(file)) != EOF) {
        if((t = find_tablenode(ftable, (char) i))) {
            t->fre++;
        } else {
            t = malloc(sizeof(*t));
            if(!t) abort_huffman(__func__, "MEMORY ALLOCATION ERROR");
            t->c = (char) i;
            t->fre = 1;
            ftable[n++] = t;
        }
    }
    fclose(file);
}
int sort_tnode(const void *a,const void *b)
{
    if ((*(const tablenode **)a)->fre - (*(const tablenode **)b)->fre) return (*(const tablenode **)a)->fre - (*(const tablenode **)b)->fre;
    else return (*(const tablenode **)a)->c - (*(const tablenode **)b)->c;
}
uint8_t len_ftable(tablenode *ftable[])
{
    uint8_t i = 0;
    while(*(ftable++)) i++;
    return i;
}
void sort_ftable(tablenode *ftable[])
{
    qsort(ftable, len_ftable(ftable), sizeof(*ftable), sort_tnode);
}
void print_ftable(tablenode *ftable[])
{
    for(uint32_t i = 0; ftable[i]; i++)
    {
        printf("\033[36m'%c': %d\033[0m\n", ftable[i]->c, ftable[i]->fre);
    }
}
void free_table(tablenode *ftable[])
{
    while(*ftable) free(*(ftable++));
}
uint32_t char_count(tablenode *ftable[])
{
    uint32_t i = 0;
    while(*ftable)
    {
        i+= (*ftable)->fre;
        ftable++;
    } 
    return i;
}