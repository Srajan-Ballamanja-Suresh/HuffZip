#ifndef CODE_H
#define CODE_H
#include <inttypes.h>
#include "tree.h"
#include "include.h"
typedef uint32_t code_t;
#define MAX_DEPTH ((u_int32_t) -1)
typedef uint8_t code_len_t;
typedef struct code_ele
{
    unsigned char c;
    code_t code;
    code_len_t len;
} code_ele;
void get_code(code_ele *codes, code_ele code, hnode *node, int *i);
code_ele *gen_codes(hnode *head, uint8_t len);
void hash_codes(code_ele *hash[SIZE], code_ele *codes, uint8_t len);
void print_codes(const code_ele *codes, uint8_t len);
void free_codes(code_ele *codes);
#endif