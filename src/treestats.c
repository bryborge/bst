#include <stdio.h>

#include "include/bst.h"

int main(void) {
    bst_t *tree = bst_create();

    if (tree == NULL) {
        fprintf(stderr, "treestats: out of memory\n");
        return 1;
    }

    bst_insert(tree, 42);
    bst_insert(tree, 24);

    if (bst_size(tree) == 0) {
        printf("empty tree\n");
    } else {
        printf("node count: %zu\n", bst_size(tree));
        printf("tree height: %zu\n", bst_height(tree));
    }

    return 0;
}
