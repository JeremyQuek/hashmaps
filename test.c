#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

static int fails = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } \
} while (0)

typedef struct {
    int x, y;
    char name[16];
} point_t;

static void test_basic(void) {
    hashtable_t t;
    CHECK(init_table(&t, 8, sizeof(int)) == 0, "init_table");

    int v = 42;
    CHECK(insert(7, &t, &v) == 1, "insert 7");
    CHECK(t.len == 1, "len after insert");

    int *p = get(7, &t);
    CHECK(p != NULL && *p == 42, "get 7 returns 42");
    free(p);

    CHECK(get(8, &t) == NULL, "get missing key returns NULL");

    CHECK(delete(7, &t) == 1, "delete 7");
    CHECK(t.len == 0, "len after delete");
    CHECK(get(7, &t) == NULL, "get after delete returns NULL");
    CHECK(delete(7, &t) == -1, "delete twice fails");
    CHECK(delete(0, &t) == -1, "delete key 0 on empty table fails");
}

static void test_collisions(void) {
    hashtable_t t;
    init_table(&t, 8, sizeof(int));

    // 1, 9 and 17 all hash to slot 1 when cap is 8
    int keys[] = {1, 9, 17};
    for (int i = 0; i < 3; i++) {
        int v = keys[i] * 100;
        CHECK(insert(keys[i], &t, &v) == 1, "insert colliding key");
    }
    for (int i = 0; i < 3; i++) {
        int *p = get(keys[i], &t);
        CHECK(p != NULL && *p == keys[i] * 100, "get colliding key");
        free(p);
    }

    // deleting the first one must not hide the ones probed past it
    delete(1, &t);
    int *p = get(17, &t);
    CHECK(p != NULL && *p == 1700, "get key past a deleted slot");
    free(p);
}

static void test_resize(void) {
    hashtable_t t;
    init_table(&t, 4, sizeof(int));

    int n = 100;
    for (int k = 0; k < n; k++) {
        int v = k * 10;
        CHECK(insert(k, &t, &v) == 1, "insert during resize");
    }
    CHECK(t.len == (size_t) n, "len after 100 inserts");
    CHECK(t.cap >= (size_t) n, "cap grew");

    for (int k = 0; k < n; k++) {
        int *p = get(k, &t);
        CHECK(p != NULL && *p == k * 10, "get after resize");
        free(p);
    }

    for (int k = 0; k < n; k += 2) {
        CHECK(delete(k, &t) == 1, "delete even key");
    }
    for (int k = 0; k < n; k++) {
        int *p = get(k, &t);
        CHECK((k % 2 == 0) == (p == NULL), "only odd keys remain");
        free(p);
    }
}

static void test_struct(void) {
    hashtable_t t;
    init_table(&t, 8, sizeof(point_t));

    point_t a = {1, 2, "origin"};
    insert(5, &t, &a);
    a.x = 99; // table should hold its own copy

    point_t *p = get(5, &t);
    CHECK(p != NULL && p->x == 1 && p->y == 2 && strcmp(p->name, "origin") == 0,
          "struct value round-trips");
    free(p);
}

int main(void) {
    test_basic();
    test_collisions();
    test_resize();
    test_struct();

    if (fails == 0) {
        printf("all tests passed\n");
    } else {
        printf("%d check(s) failed\n", fails);
    }
    return fails != 0;
}

