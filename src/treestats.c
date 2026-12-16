/**
 * @file  treestats.c
 * @brief Read space-delimited integer keys from stdin into a BST and print
 *        the tree's characteristics.
 */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bst.h"

/* Helper Declarations ----------------------------------------------------- */

static const char *parse_key(const char *token, int *key);
static bool token_truncated(const char *token);

/* Main -------------------------------------------------------------------- */

int main(void) {
    bst_t *tree = bst_create();
    char token[32];
    int key;

    if (tree == NULL) {
        fprintf(stderr, "treestats: out of memory\n");
        return 1;
    }

    while (scanf("%31s", token) == 1) {
        const char *err;

        if (token_truncated(token)) {
            err = "longer than 32 characters";
        } else {
            err = parse_key(token, &key);
        }

        if (err != NULL) {
            fprintf(stderr, "treestats: invalid key '%s': %s\n", token, err);
            bst_destroy(tree);
            return 1;
        }

        if (bst_insert(tree, key) != 0) {
            fprintf(stderr, "treestats: out of memory\n");
            bst_destroy(tree);
            return 1;
        }
    }

    if (ferror(stdin)) {
        fprintf(stderr, "treestats: error reading input\n");
        bst_destroy(tree);
        return 1;
    }

    if (bst_size(tree) == 0) {
        printf("tree is empty\n");
    } else {
        printf("Tree size: %zu\n", bst_size(tree));
        printf("Tree height: %zu\n", bst_height(tree));
    }

    bst_destroy(tree);

    return 0;
}

/* Helper Functions -------------------------------------------------------- */

/**
 * Report whether scanf stopped mid-token because the buffer filled.
 */
static bool token_truncated(const char *token) {
    if (strlen(token) < 31) return false;

    int next = getchar();
    return next != EOF && !isspace(next);
}

/**
 * Parse an entire token as a base-10 int.
 */
static const char *parse_key(const char *token, int *key) {
    char *end;

    errno = 0;
    long value = strtol(token, &end, 10);

    /* Non-digits (e.g. "-"), or digits followed by anything ("14abc"). */
    if (end == token || *end != '\0') return "not an integer";

    /* Out of range. */
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return "out of range for int";
    }

    *key = (int)value;
    return NULL;
}
