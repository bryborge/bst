#include <stdio.h>

#include "inc/bst.h"

int main(void) {
    bst_t *tree = bst_create();
    printf("This my tree: %p\n", tree);

    return 0;
}
