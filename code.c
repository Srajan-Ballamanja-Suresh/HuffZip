#include "includes/code.h"
#include "includes/include.h"
void get_code(code_ele *codes, code_ele code, hnode *node, int *i)
{
    if(node->next[0] == NULL && node->next[1] == NULL)
    {
        code.c = node->c;
        codes[(*i)++] = code; 
        return;
    }
    code.len++;
    if(code.len > MAX_DEPTH) abort_huffman(__func__, "Code depth exceeds max depth");
    code.code = code.code << 1;
    get_code(codes, code, node->next[0], i);
    code.code = code.code | 1;
    get_code(codes, code, node->next[1], i); 
}

code_ele *gen_codes(hnode *head, uint8_t len)
{
    code_ele *codes = malloc(len*sizeof(*codes));
    if(!codes) abort_huffman(__func__, "MEM ALLOCATION ERROR codes var");
    for(uint8_t i = 0; i < len; i++)
    {
        codes[i].code = 0;
        codes[i].len = 0;
    }
    int i = 0;
    get_code(codes, (code_ele){0, 0, 0}, head, &i);
    return codes;
}

//temporary funtion to speed up searching if we are using chars
//hashed in such a way that hash[c] gives the pointer to the code type of c
void hash_codes(code_ele *hash[SIZE], code_ele *codes, uint8_t len)
{
    for(uint8_t i = 0; i < len; i++)
        hash[codes[i].c] = codes + i;
}

void print_codes(const code_ele *codes, uint8_t len)
{
    for(uint8_t i = 0; i < len; i++)
        printf("\033[32m%c: %X %u\033[0m\n", codes[i].c, codes[i].code, codes[i].len);
}

void free_codes(code_ele *codes)
{
    free(codes);
}