#include "includes/file.h"

uint32_t file_size(const char *file_name)
{
    FILE *file = fopen(file_name, "rb");
    if(!file) abort_huffman(__func__, "FILE UNABLE TO ACCESS");
    fseek(file, 0, SEEK_END);
    uint32_t off = ftell(file);
    fclose(file);
    return off;
}
void gen_header(FILE *write, tablenode *ftable[], uint8_t len)
{
    if(!write) abort_huffman(__func__, "FILE UNABLE TO ACCESS");
    char format = 'h';
    fwrite(&format, 1, 1, write);
    fwrite(&len, sizeof(len), 1, write);
    for(uint8_t i = 0; i < len; i++)
    {
        fwrite(ftable[i], sizeof(*ftable[i]), 1, write);
    }
}
void gen_dest_name(const char *name_src, char *name_dest, int type)
{
    uint32_t len = strlen(name_src);
    char *p = strrchr(name_src, '.');
    if(!p) abort_huffman(__func__, "FILE WITH NO EXTENSION EXTENSION");
    if(type == 0)
    {
        if(strcmp(p, ".txt")) abort_huffman(__func__, "FILE WITH INCORRECT EXTENSION EXTENSION");
        strncpy(name_dest, name_src, (uint32_t)(p - name_src));
        name_dest[len - 4] = 0;
        strcat(name_dest, ".s");
    }
    else if(type == 1)
    {
        if(strcmp(p, ".s")) abort_huffman(__func__, "FILE WITH INCORRECT EXTENSION EXTENSION");
        strncpy(name_dest, name_src, (uint32_t)(p - name_src));
        name_dest[len - 2] = 0;
        strcat(name_dest, "_uncomp");
        strcat(name_dest, ".txt");
    }
}
void write_compressed(code_ele *hash[SIZE], const char *name_src, FILE *dest, int debug)
{
    if(!dest) abort_huffman(__func__, "DESTINATION FILE UNABLE TO ACCESS");
    FILE *file = fopen(name_src, "r");
    if(!file) abort_huffman(__func__, "SOURCE FILE UNABLE TO ACCESS");

    int t, j = 0, c_len = 0;
    unsigned char c = 0;
    while ((t = fgetc(file)) != EOF)
    {
        int64_t l = (int64_t)hash[t]->len - 1;
        code_t i = hash[t]->code;
        while (l >= 0)
        {
            c |= ((i >> l) & 1) << c_len;
            c_len++; l--;
            if(c_len == 8)
            {
                fwrite(&c, sizeof(c), 1, dest);
                c = 0; c_len = 0;
            }
            if(debug == 1)
            {
                printf("\033[34m%04X %3X\033[0m  ", i, hash[t]->len);
                if(!((j++ + 1)%8)) printf("\n");
            }
        }
    }
    if(c_len != 0)
        fwrite(&c, sizeof(c), 1, dest);
    fclose(file);
}
char decode_char(FILE *file, hnode *tree, unsigned char *c, int *bit)
{
    if(!file) abort_huffman(__func__, "SOURCE FILE UNABLE TO ACCESS");
    if(tree->next[0] == NULL && tree->next[1] == NULL)
    {
        return tree->c;
    }
    if(*bit == 8)
    {
        if(fread(c, 1, 1, file) != 1) abort_huffman(__func__, "UNABLE TO READ DATA");
        *bit = 0;
    }
    (*bit)++;
    return decode_char(file, tree->next[(*c >> (*bit - 1)) & 1], c, bit);
}
void decode(hnode *htree, FILE *file, const char *name_dest, uint32_t char_count, int debug)
{
    FILE *dest = fopen(name_dest, "w");
    if(!dest) abort_huffman(__func__, "DESTINATION FILE UNABLE TO ACCESS");
    if(!file) abort_huffman(__func__, "SOURCE FILE UNABLE TO ACCESS");
    unsigned char c = 0;
    int bit = 8;
    uint32_t i = 0;
    while (i < char_count)
    {
        char ch = decode_char(file, htree, &c, &bit);
        fputc(ch, dest);
        if(debug == 1)
            printf("%c", ch);
        i++;
    }
    fclose(dest);
}
FILE *gen_table(tablenode *ftable[], FILE *read)
{
    char format; uint8_t len;
    if(fread(&format, 1, 1, read) != 1) abort_huffman(__func__, "UNABLE TO READ FORMAT");;
    if(format != 'h') abort_huffman(__func__, "INCOMPATIBLE FORMAT: WIP");;
    if(fread(&len, sizeof(len), 1, read) != 1) abort_huffman(__func__, "UNABLE TO READ SIZE");;
    for(uint8_t i = 0; i < len; i++)
    {
        ftable[i] = malloc(sizeof(*ftable[i]));
        if(!ftable[i]) abort_huffman(__func__, "MEM ALLOCATION ERROR");;
        if(fread(ftable[i], sizeof(*ftable[i]), 1, read) != 1) abort_huffman(__func__, "UNABLE TO READ DATA");;
    }
    return read;
}