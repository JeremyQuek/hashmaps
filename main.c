#include <stdio.h>
#include "hash.h"

void dump(hashtable_t *t) {
    printf("cap=%zu len=%zu\n", t->cap, t->len);
    for (size_t i=0;i<t->cap;i++) {
        if (t->slots[i].free) {
            printf("  [%zu] -\n", i);
        } else {
            printf("  [%zu] key=%d val=%d\n", i, t->slots[i].key, *(int *)t->slots[i].buf);
        }
    }
    printf("\n");
}

int main(void) {
    hashtable_t t;
    init_table(&t, 4, sizeof(int));

    for (int k=1;k<=3;k++) {
        int v = k*10;
        insert(k, &t, &v);
    }
    dump(&t);

    // 5 collides with 1 (5 % 4 == 1)
    int v = 50;
    insert(5, &t, &v);
    dump(&t);

    // table is full, so this one triggers a resize
    v = 60;
    insert(6, &t, &v);
    dump(&t);

    delete(2, &t);
    dump(&t);

    return 0;
}
