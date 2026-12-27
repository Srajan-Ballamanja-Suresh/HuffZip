#ifndef FILE_H
#define FILE_H
#include "tree.h"
#include "table.h"
#include "code.h"

#include "include.h"
#include <inttypes.h>
#include <string.h>
uint32_t file_size(const char *file_name);
void gen_header(FILE *write, tablenode *ftable[], uint8_t len);
void gen_dest_name(const char *name_src, char *name_dest, int type);
void write_compressed(code_ele *hash[SIZE], const char *name_src, FILE *dest, int debug);
char decode_char(FILE *file, hnode *tree, unsigned char *c, int *bit);
void decode(hnode *htree, FILE *file, const char *name_dest, uint32_t char_count, int debug);
FILE *gen_table(tablenode *ftable[], FILE *read);
#endif