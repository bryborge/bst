#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "include/bst.h"

static void test_create_returns_empty_tree(void **state) {
    (void)state;

    bst_t *tree = bst_create();

    assert_non_null(tree);
    assert_int_equal(bst_size(tree), 0);
}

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
}

static void test_insert_duplicate_keys_increases_size(void **state) {
	(void)state;

	bst_t *tree = bst_create();
	bst_insert(tree, 42);
	bst_insert(tree, 42);

	assert_int_equal(bst_size(tree), 2);
}

static void test_size_of_null_tree_is_zero(void **state) {
    (void)state;

    assert_int_equal(bst_size(NULL), 0);
}

static void test_height_of_null_tree_is_zero(void **state) {
	(void)state;

	assert_int_equal(bst_height(NULL), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_returns_empty_tree),
        cmocka_unit_test(test_insert_into_null_tree_returns_error),
        cmocka_unit_test(test_insert_into_empty_tree_increases_size),
        cmocka_unit_test(test_size_of_null_tree_is_zero),
		cmocka_unit_test(test_height_of_null_tree_is_zero),
		cmocka_unit_test(test_insert_duplicate_keys_increases_size),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
