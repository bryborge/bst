#include <stdlib.h>

#include "inc/bst.h"

struct bst {
    struct node *root;
};

bst_t *bst_create() {
    bst_t *tree = malloc(sizeof *tree);
    if (tree == NULL) return NULL;

    tree->root = NULL;

    return tree;
}
