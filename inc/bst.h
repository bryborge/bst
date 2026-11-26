#ifndef BST_H
#define BST_H

typedef struct bst bst_t;

/**
 * Create a new, empty binary search tree. If memory cannot be allocated for
 * it, the function returns NULL.
 *
 * @return A pointer to the new tree, or NULL.
 */
bst_t *bst_create(void);

#endif
