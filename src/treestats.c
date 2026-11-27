#include <stdio.h>

#include "inc/bst.h"

int main(void) {
    bst_t *tree = bst_create();
    printf("This my tree: %p\n", tree);

    printf("Tree size: %zu\n", bst_size(tree));
    bst_insert(tree, 42);
    printf("Tree size: %zu\n", bst_size(tree));

    return 0;
}
