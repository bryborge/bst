#ifndef BST_H
#define BST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct bst bst_t;

/**
 * Create a new, empty binary search tree. If memory cannot be allocated for
 * it, the function returns NULL.
 *
 * @return A pointer to the new tree, or NULL.
 */
bst_t *bst_create(void);

/**
 * Add a new node, with the value key, to the binary search tree.
 *
 * @param tree The tree to insert into.
 * @param key  The key to insert.
 *
 * @return 0 on success, otherwise -1.
 */
int bst_insert(bst_t *tree, int key);

/**
 * Remove the first node found with the given key. If the node is a leaf (no
 * children), the node gets removed and nothing takes its place. If the node
 * has children, the appropriate child gets linked to the target's parent node
 * before the target node is removed.
 *
 * @param tree The tree to remove from.
 * @param key  The key to remove.
 *
 * @return 0 on success, otherwise -1.
 */
int bst_remove(bst_t *tree, int key);

/**
 * Destroy a binary search tree. If the tree is NULL, nothing happens.
 *
 * @param tree The tree to destroy.
 */
void bst_destroy(bst_t *tree);

/**
 * Determines whether or not the key is in the given tree, and how many node
 * comparisons the search took, regardless if the key was found. If the tree is
 * NULL, it returns false and records 0 comparisons.
 *
 * @param tree        The tree to search in.
 * @param key         The key to search for.
 * @param comparisons The number of nodes compared during search.
 *
 * @return true if the key is found, false otherwise.
 */
bool bst_contains(const bst_t *tree, int key, size_t *comparisons);

/**
 * Counts the number of keys in a binary search tree (including duplicates). If
 * the tree is NULL, it is counted as empty (0).
 *
 * @param tree The tree to count.
 *
 * @return The number of stored keys.
 */
size_t bst_size(const bst_t *tree);

/**
 * Finds the height of the tree by its largest branch. If the tree is NULL, it
 * is assumed empty (0).
 *
 * @param tree The tree to measure.
 *
 * @return The height of the tree.
 */
size_t bst_height(const bst_t *tree);

#endif
