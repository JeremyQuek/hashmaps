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

## Running

```sh
mkdir -p out
make hash     # demo for the open addressing table
make test     # tests for the open addressing table
make test2    # tests for the chaining table
```
