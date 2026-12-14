#include <stdlib.h>

#include "include/bst.h"

struct node {
    int key;
    struct node *left, *right;
};

struct bst {
    struct node *root;
};

/* Helper Prototypes ------------------------------------------------------ */

static struct node *insert_subtree(struct node *node, struct node *new_node);
static void free_subtree(struct node *node);
static size_t subtree_size(const struct node *node);
static size_t subtree_height(const struct node *node);

/* Public Functions ------------------------------------------------------- */

bst_t *bst_create() {
    bst_t *tree = malloc(sizeof *tree);
    if (tree == NULL) return NULL;

    tree->root = NULL;

    return tree;
}

int bst_insert(bst_t *tree, int key) {
    if (tree == NULL) return -1;

    struct node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) return -1;

    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    tree->root = insert_subtree(tree->root, new_node);

    return 0;
}

void bst_destroy(bst_t *tree) {
	if (tree == NULL) return;
	if (tree->root != NULL) free_subtree(tree->root);

	free(tree);
}

bool bst_contains(const bst_t *tree, int key, size_t *comparisons) {
    size_t count = 0;

    if (tree == NULL || tree->root == NULL) {
        if (comparisons != NULL) *comparisons = 0;
        return false;
    }

    const struct node *current = tree->root;
    while (current->key != key) {
        count++;

        if (current->key > key) {
            current = current->left;
        } else {
            current = current->right;
        }

        if (current == NULL) {
            if (comparisons != NULL) *comparisons = count;
            return false;
        }
    }

    count++;

    if (comparisons != NULL) *comparisons = count;
    return true;
}

size_t bst_size(const bst_t *tree) {
    if (tree == NULL) return 0;

    return subtree_size(tree->root);
}

size_t bst_height(const bst_t *tree) {
	if (tree == NULL) return 0;

	return subtree_height(tree->root);
}

/* Helper Functions ------------------------------------------------------- */

/**
 * Place a new node onto an existing one recursively.
 */
static struct node *insert_subtree(struct node *node, struct node *new_node) {
    if (node == NULL) return new_node;

    if (new_node->key < node->key) {
        node->left = insert_subtree(node->left, new_node);
    } else {
        node->right = insert_subtree(node->right, new_node);
    }

    return node;
}

/**
 * Free subtrees before freeing the node, recursively.
 */
static void free_subtree(struct node *node) {
	if (node->left != NULL) free_subtree(node->left);
	if (node->right != NULL) free_subtree(node->right);

	free(node);
}

/**
 * Count the number of nodes in a subtree recursively.
 */
static size_t subtree_size(const struct node *node) {
    if (node == NULL) return 0;

    return 1 + subtree_size(node->left) + subtree_size(node->right);
}

/**
 * Measure the height of the subtree recursively.
 */
static size_t subtree_height(const struct node *node) {
	if (node == NULL) return 0;

	size_t left = subtree_height(node->left);
	size_t right = subtree_height(node->right);

	return 1 + (left > right ? left : right);
}

