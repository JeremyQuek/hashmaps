#include <stdio.h>
#include "closedhash.h"

int main(void) {
    hashtable_t t;
    init_table(&t, 4, sizeof(int));

    for (int k=1;k<=3;k++) {
        int v = k*10;
        put(&t, k, &v);
    }
    print_table(&t);

    int v = 50;
    put(&t, 5, &v);
    print_table(&t);

    v = 100;
    put(&t, 1, &v);
    print_table(&t);

    int out;
    if (get(&t, 5, &out) == 1) printf("get 5 -> %d\n\n", out);

    del(&t, 2);
    print_table(&t);

    destroy_table(&t);
    return 0;
}
