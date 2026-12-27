#include "includes/file.h"
#include <unistd.h> 


void huffman_compress(const char *name_src, const char *name_dest, int debug)
{
    //writing part
    tablenode *ftable[SIZE] = {NULL};
    populate_ftable(ftable, name_src);
    sort_ftable(ftable);
    uint8_t len = len_ftable(ftable);
    
    hnode *htree = make_htree(ftable);
    if(!htree) abort_huffman(__func__, "FILE IS EMPTY");
    code_ele *codes = gen_codes(htree, len);
    code_ele *hash[SIZE] = {NULL};
    hash_codes(hash, codes, len);
    if(debug)
    {
        printf("\n");
        print_ftable(ftable);
        printf("\n");
        print_htree(htree, 0);
        printf("\n");
        print_codes(codes, len);
        printf("\n");
    }

    FILE *dest = fopen(name_dest, "wb");
    if(!dest) abort_huffman(__func__, "UNABLE TO ACCESS FILE");
    gen_header(dest, ftable, len);
    write_compressed(hash, name_src, dest, debug);
    fclose(dest);
    free_codes(codes);
    free_table(ftable);
    free_htree(htree);

}
void huffman_decompress(const char *name_src, const char *name_dest, int debug)
{
    //reading part
    tablenode *ftable_[SIZE] = {NULL};
    FILE *src = fopen(name_src, "rb");
    if(!src) abort_huffman(__func__, "UNABLE TO ACCESS FILE");;
    gen_table(ftable_, src);
    hnode *htree_ = make_htree(ftable_);
    if(debug)
    {
        printf("\n");
        print_ftable(ftable_);
        printf("\n");
        printf("\033[33mCharacters in file: %u\033[0m\n", char_count(ftable_));
    }
    if(!htree_) abort_huffman(__func__, "FILE IS EMPTY");;
    decode(htree_, src, name_dest, char_count(ftable_), debug);
    fclose(src);
    free_table(ftable_);
    free_htree(htree_);
}
int main(int argc, char *argv[])
{
    int opt;
    char mode = 0;       
    int debug = 0;
    while ((opt = getopt(argc, argv, "de0")) != -1) {
        switch (opt) {
            case 'd':
            case 'e':
                if (mode != 0) {
                    fprintf(stdout, "\033[21mError: Options -d, -e are mutually exclusive.\033[0m\n");
                    fprintf(stdout, "\033[21mUsage: huffman (-d | -e) [-0] name_src [name_dest]\033[0m\n");
                    exit(EXIT_FAILURE);
                }
                mode = opt;
                break;
            case '0':
                debug = 1;
                break;
            default:
                fprintf(stdout, "\033[21mUsage: huffman (-d | -e) [-0] name_src [name_dest]\033[0m\n");
                exit(EXIT_FAILURE);
        }
    }
    if (mode == 0) {
        fprintf(stdout, "\033[21mError: Must specify one of -d, -e.\033[0m\n");
        fprintf(stdout, "\033[21mUsage: huffman (-d | -e) [-0] name_src [name_dest]\033[0m\n");
        exit(EXIT_FAILURE);
    }
    int remaining_args = argc - optind;
    if (remaining_args < 1 || remaining_args > 2) {
        fprintf(stdout, "\033[21mError: Invalid number of file arguments.\033[0m\n");
        fprintf(stdout, "\033[21mUsage: huffman (-d | -e) [-0] name_src [name_dest]\033[0m\n");
        exit(EXIT_FAILURE);
    }
    const char *name_src = argv[optind];
    if(mode == 'e')
    {
        char name_dest_arr[strlen(name_src)], *name_dest;
        if(remaining_args == 2)
        {
            name_dest = argv[optind + 1];
        } else {
            name_dest = name_dest_arr;
            gen_dest_name(name_src, name_dest, 0);
        }
        huffman_compress(name_src, name_dest, debug);
        exit(EXIT_SUCCESS);
    }
    if(mode == 'd')
    {
        char name_dest_arr[strlen(name_src) + 50], *name_dest;
        if(remaining_args == 2)
        {
            name_dest = argv[optind + 1];
        } else {
            name_dest = name_dest_arr;
            gen_dest_name(name_src, name_dest, 1);
        }
        huffman_decompress(name_src, name_dest, debug);
        exit(EXIT_SUCCESS);
    }
}