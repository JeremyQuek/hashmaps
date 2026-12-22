#include <stdio.h>
#include "orderedmap.h"

int main(void) {
    orderedmap m;
    init_bst(&m);

    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i=0;i<7;i++) {
        int v = keys[i]*10;
        insert(&m, keys[i], &v, sizeof(int));
    }
    print_bst(&m);

    int v = 1;
    insert(&m, 40, &v, sizeof(int));
    print_bst(&m);

    int out;
    if (get(&m, 60, &out, sizeof(int)) == 1) printf("get 60 -> %d\n\n", out);

    del(&m, 20);
    del(&m, 30);
    del(&m, 50);
    print_bst(&m);

    return 0;
}
