#include "includes/tree.h"
typedef struct lnode
{
    struct lnode *next;
    struct hnode *value;
} lnode;


void free_htree(hnode *head)
{
    if(!head) return;
    free_htree(head->next[0]);
    free_htree(head->next[1]);
    free(head);
}

lnode *insert_lnode(lnode *head, hnode *hnew)
{
    lnode *new = malloc(sizeof(*new));
    if(!new) abort_huffman(__func__, "MEMEORY ALLOCATION ERROR");
    new->value = hnew, new->next = NULL;
    if(!head) 
    {
        return new;
    }

    if(head->value->fre > new->value->fre)
    {
        new->next = head;
        return new;
    }

    lnode *prev = head, *t = head->next;
    while(t && t->value->fre <= new->value->fre)
    {
        prev = prev->next;
        t = t->next;
    }
    prev->next = new;
    new->next = t;
    return head;
}

void print_list(lnode *head)
{
    if(!head) return; 
    printf("\033[35m'%c': %d\033[0m\n", head->value->c, head->value->fre);
    print_list(head->next);
}
void print_htree(hnode *head, uint8_t d)
{
    if(!head) return;
    for(uint8_t i = 0; i < d; i++) printf("\t");
    if(head->c) printf("\033[38;5;208m%c': %d\n\033[0m", head->c, head->fre);
    else printf("\033[38;5;208mGoing inside :> %d\033[0m\n", head->fre);
    print_htree(head->next[0], d + 1), print_htree(head->next[1], d + 1);
}
hnode *make_htree(tablenode *ftable[])
{
    lnode *lhead = NULL;
    uint8_t len = 0;
    for(uint8_t i = 0; ftable[i]; i++) {
        hnode *hnew = malloc(sizeof(*hnew));
        if(!hnew) abort_huffman(__func__, "MEMEORY ALLOCATION ERROR 1");
        hnew->c = ftable[i]->c, hnew->fre = ftable[i]->fre, hnew->next[0] = hnew->next[1] = NULL;
        lhead = insert_lnode(lhead, hnew);
        len ++;
    }
    if(!lhead) return NULL;
    while (len > 1)
    {
        hnode *s1 = lhead->value, *s2 = lhead->next->value;
        hnode *hnew = malloc(sizeof(*hnew));
        if(!hnew) abort_huffman(__func__, "MEMEORY ALLOCATION ERROR 2");
        hnew->c = 0; hnew->fre = s1->fre + s2->fre, hnew->next[0] = s1, hnew->next[1] = s2;
        lnode *temp1 = lhead, *temp2 = lhead->next;
        lhead = lhead->next->next;
        free(temp1); free(temp2);
        lhead = insert_lnode(lhead, hnew);
        len--;
    }
    hnode *res = lhead->value;
    free(lhead);
    return res;
}
