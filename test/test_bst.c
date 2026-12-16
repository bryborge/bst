#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "bst.h"

/* "Create" Tests --------------------------------------------------------- */

static void test_create_returns_empty_tree(void **state) {
    (void)state;

    bst_t *tree = bst_create();

    assert_non_null(tree);
    assert_int_equal(bst_size(tree), 0);

    bst_destroy(tree);
}

/* "Insert" Tests --------------------------------------------------------- */

static void test_insert_into_null_tree_returns_error(void **state) {
    (void)state;

    assert_int_equal(bst_insert(NULL, 42), -1);
}

static void test_insert_into_empty_tree_increases_size(void **state) {
    (void)state;

    bst_t *tree = bst_create();

    assert_non_null(tree);
    assert_int_equal(bst_insert(tree, 42), 0);
    assert_int_equal(bst_size(tree), 1);

    bst_destroy(tree);
}

static void test_insert_duplicate_keys_increases_size(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    assert_non_null(tree);

    bst_insert(tree, 42);
    bst_insert(tree, 42);

    assert_int_equal(bst_size(tree), 2);

    bst_destroy(tree);
}

/* "Remove" Tests --------------------------------------------------------- */

static void test_remove_key_not_in_tree_returns_error(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 3);

    assert_int_equal(bst_remove(tree, 4), -1);

    bst_destroy(tree);
}

static void test_remove_key_in_tree_returns_success(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 3);

    assert_int_equal(bst_remove(tree, 3), 0);

    bst_destroy(tree);
}

static void test_remove_key_with_children_returns_success(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 4);
    bst_insert(tree, 2);
    bst_insert(tree, 6);
    bst_insert(tree, 1);
    bst_insert(tree, 3);
    bst_insert(tree, 5);
    bst_insert(tree, 7);

    assert_int_equal(bst_remove(tree, 2), 0);

    bst_destroy(tree);
}

/* "Destroy" Tests -------------------------------------------------------- */

static void test_destroy_null_tree_does_not_crash(void **state) {
    (void)state;

    bst_destroy(NULL);

    assert_true(true);
}

static void test_destroy_empty_tree_does_not_crash(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_destroy(tree);

    assert_true(true);
}

static void test_destroy_populated_tree_does_not_crash(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 42);
    bst_insert(tree, 1);
    bst_insert(tree, 99);
    bst_destroy(tree);

    assert_true(true);
}

/* "Contains" Tests ------------------------------------------------------- */

static void test_contains_returns_false_when_tree_is_null(void **state) {
    (void)state;

    assert_true(bst_contains(NULL, 3, NULL) == false);
}

static void test_contains_returns_false_when_tree_root_is_null(void **state) {
    (void)state;

    bst_t *tree = bst_create();

    assert_true(bst_contains(tree, 3, NULL) == false);

    bst_destroy(tree);
}

static void test_contains_returns_false_when_key_not_found(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 4);

    assert_true(bst_contains(tree, 3, NULL) == false);

    bst_destroy(tree);
}

static void test_contains_returns_true_when_key_found(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 3);

    assert_true(bst_contains(tree, 3, NULL) == true);

    bst_destroy(tree);
}

static void test_contains_sets_comparisons_when_key_not_found(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 4);

    size_t comparisons;
    bst_contains(tree, 3, &comparisons);

    assert_true(comparisons == 3);

    bst_destroy(tree);
}

static void test_contains_sets_comparisons_when_key_found(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 3);

    size_t comparisons;
    bst_contains(tree, 2, &comparisons);

    assert_true(comparisons == 2);

    bst_destroy(tree);
}

/* "Size" and "Height" Tests ---------------------------------------------- */

static void test_size_of_null_tree_is_zero(void **state) {
    (void)state;

    assert_int_equal(bst_size(NULL), 0);
}

static void test_size_of_empty_tree_is_zero(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    assert_non_null(tree);

    assert_int_equal(bst_size(tree), 0);

    bst_destroy(tree);
}

static void test_height_of_null_tree_is_zero(void **state) {
    (void)state;

    assert_int_equal(bst_height(NULL), 0);
}

static void test_height_of_empty_tree_is_zero(void **state) {
    (void)state;

    bst_t *tree = bst_create();

    assert_non_null(tree);
    assert_int_equal(bst_height(tree), 0);

    bst_destroy(tree);
}

static void test_height_of_left_skewed_tree(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    assert_non_null(tree);

    bst_insert(tree, 10);
    bst_insert(tree, 9);
    bst_insert(tree, 8);
    bst_insert(tree, 7);

    assert_int_equal(bst_size(tree), 4);
    assert_int_equal(bst_height(tree), 4);

    bst_destroy(tree);
}

static void test_height_of_right_skewed_tree(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    assert_non_null(tree);

    bst_insert(tree, 1);
    bst_insert(tree, 2);
    bst_insert(tree, 3);
    bst_insert(tree, 4);

    assert_int_equal(bst_size(tree), 4);
    assert_int_equal(bst_height(tree), 4);

    bst_destroy(tree);
}

static void test_height_of_balanced_tree(void **state) {
    (void)state;

    bst_t *tree = bst_create();
    assert_non_null(tree);

    /*
     * Construct a balanced tree:
     *       4
     *     /   \
     *    2     6
     *   / \   / \
     *  1   3 5   7
     */
    bst_insert(tree, 4);
    bst_insert(tree, 2);
    bst_insert(tree, 6);
    bst_insert(tree, 1);
    bst_insert(tree, 3);
    bst_insert(tree, 5);
    bst_insert(tree, 7);

    assert_int_equal(bst_size(tree), 7);
    assert_int_equal(bst_height(tree), 3);

    bst_destroy(tree);
}

/* Runner ----------------------------------------------------------------- */

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_returns_empty_tree),
        cmocka_unit_test(test_insert_into_null_tree_returns_error),
        cmocka_unit_test(test_insert_into_empty_tree_increases_size),
        cmocka_unit_test(test_insert_duplicate_keys_increases_size),
        cmocka_unit_test(test_remove_key_not_in_tree_returns_error),
        cmocka_unit_test(test_remove_key_in_tree_returns_success),
        cmocka_unit_test(test_remove_key_with_children_returns_success),
        cmocka_unit_test(test_destroy_null_tree_does_not_crash),
        cmocka_unit_test(test_destroy_empty_tree_does_not_crash),
        cmocka_unit_test(test_destroy_populated_tree_does_not_crash),
        cmocka_unit_test(test_contains_returns_false_when_tree_is_null),
        cmocka_unit_test(test_contains_returns_false_when_tree_root_is_null),
        cmocka_unit_test(test_contains_returns_false_when_key_not_found),
        cmocka_unit_test(test_contains_returns_true_when_key_found),
        cmocka_unit_test(test_contains_sets_comparisons_when_key_not_found),
        cmocka_unit_test(test_contains_sets_comparisons_when_key_found),
        cmocka_unit_test(test_size_of_null_tree_is_zero),
        cmocka_unit_test(test_size_of_empty_tree_is_zero),
        cmocka_unit_test(test_height_of_null_tree_is_zero),
        cmocka_unit_test(test_height_of_empty_tree_is_zero),
        cmocka_unit_test(test_height_of_left_skewed_tree),
        cmocka_unit_test(test_height_of_right_skewed_tree),
        cmocka_unit_test(test_height_of_balanced_tree),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
