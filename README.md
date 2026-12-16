# Binary Search Tree

An academic exploration of the binary search tree data structure in C.

```
     Balanced: O(log n)             Worst case: O(n)

             .-.                     .-.
            ( 4 )                   ( 1 )
             '-'                     '-'\
           /     \                       .-.
         /         \                    ( 2 )
     .-.             .-.                 '-'\
    ( 2 )           ( 6 )                    .-.
     '-'             '-'                    ( 3 )
    /   \           /   \                    '-'\
 .-.     .-.     .-.     .-.                     .-.
( 1 )   ( 3 )   ( 5 )   ( 7 )                   ( 4 )
 '-'     '-'     '-'     '-'                     '-'\
                                                     .-.
                                                    ( 5 )
                                                     '-'
```

## Overview

A binary search tree is a "rooted tree" data structure comprised of nodes who's relationships to each other are determined by the following rules:

1. All nodes on the left subtree of a given root node contains values less than the root node's value.
2. All nodes on the right subtree of a given root node contains values greater than (or equal to) the root node's value.

Depending on the application, node keys may be strictly unique, but that is not always the case. For binary search trees allowing duplicate keys, duplicates fall to the right subtree of a node, as stated in rule 2 above.

### Properties

| Operation | Average                | Worst Case |
|-----------|------------------------|------------|
| Search    | $\Theta(log \space n)$ | $O(n)$     |
| Insert    | $\Theta(log \space n)$ | $O(n)$     |
| Delete    | $\Theta(log \space n)$ | $O(n)$     |

### Use Cases

Binary search trees are ideal for situations where you need to maintain a dynamic, sorted dataset while performing fast lookups, insertions, deletions, and range-queries. Hash tables offer faster exact lookups, but they do not preserve order like binary search trees do.

## Getting Started

These instructions will get you a copy of the project up and running on your local machine for development and testing purposes.

### Prerequisites

- A "C" Compiler, such as [GCC](https://gcc.gnu.org/).
- [GNU Make](https://www.gnu.org/software/make/) - A build-automation tool used to build programs from source.

### Installing

For details on how the final executables are built, what "C" standard is used, etc, refer to the Makefile at the root of the project.

The project can be compiled with the following GNU Make command:

```sh
make
```

Object files are compiled from source and can be found in the `obj/` directory. The final executables can be found in `bin/`.

To remove all compiled files, run:

```sh
make clean
```

### Running

The `treestats` program reads from stdin, and there are several data sets in `data/` you can use to experiment explore the binary search tree library.

```sh
./bin/treestats < data/sample.txt
```

## Tests

### Prerequisites

- [cmocka](https://cmocka.org/) - A lightweight unit test framework for C.
- [gcovr](https://gcovr.com/en/stable/) - Manages `gcov` and generates summarized test coverage results.

### Running

The unit test suite can be run with the following GNU Make command:

```sh
make test
```

The test coverage report can be found in the `coverage/` directory and viewed in a web browser.

## Resources

-  [Wikipedia: Binary search tree](https://en.wikipedia.org/wiki/Binary_search_tree)
-  [GeeksForGeeks: Binary search tree](https://www.geeksforgeeks.org/dsa/binary-search-tree-data-structure/)
