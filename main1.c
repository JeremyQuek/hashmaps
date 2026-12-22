#include <stdio.h>
#include "hash.h"

int main(void) {
    hashtable_t t;
    init_table(&t, 4, sizeof(int));

    for (int k=1;k<=3;k++) {
        int v = k*10;
        insert(k, &t, &v);
    }
    print_table(&t);

    // 5 collides with 1 (5 % 4 == 1)
    int v = 50;
    insert(5, &t, &v);
    print_table(&t);

    // table is full, so this one triggers a resize
    v = 60;
    insert(6, &t, &v);
    print_table(&t);

    delete(2, &t);
    print_table(&t);

    return 0;
}
