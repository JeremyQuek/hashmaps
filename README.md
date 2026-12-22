# Hashtable Implementation

I wrote two hash tables in C, written to see how collision handling works up close.

- `hash.c` uses open addressing with quadratic probing. Keys live directly in the array, and the table doubles when it fills up.
- `closedhash.c` uses chaining. Each slot is a doubly linked list (`linkedlist.c`), and colliding keys get appended to it.

Keys are `int`s. Values can be any type: you give the table the value's size and it stores a copy.

```c
#include "closedhash.h"

hashtable_t t;
init_table(&t, 8, sizeof(int));

int v = 42, out;
put(&t, 7, &v);
get(&t, 7, &out);   // out == 42
del(&t, 7);

destroy_table(&t);
```

The open addressing version has its own API in `hash.h` (`insert`, `get`, `delete`, `print_table`).

## Ordered map

There's also an ordered map (`orderedmap.h`), which is an AVL tree (`avl.c`, `avl.h`). It uses the same key/value scheme and keeps keys sorted. A plain unbalanced BST lives in `bst.c` / `bst.h`.

```c
#include "orderedmap.h"

orderedmap m;
init_avl(&m);

int v = 42, out;
insert(&m, 7, &v, sizeof(int));
get(&m, 7, &out, sizeof(int));   // out == 42
del(&m, 7);
print_avl(&m);                   // prints keys in order

destroy_tree(&m);
```

## Running

```sh
mkdir -p out
make main1    # demo for the open addressing table
make test1    # tests for the open addressing table
make main2    # demo for the chaining table
make test2    # tests for the chaining table
make main3    # demo for the ordered map (AVL)
make test3    # tests for the ordered map (AVL)
```
