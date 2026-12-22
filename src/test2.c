#include <stdio.h>
#include <string.h>
#include "closedhash.h"

static int fails = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } \
} while (0)

typedef struct {
    int x, y;
    char name[16];
} point_t;

static void test_init(void) {
    hashtable_t t;
    CHECK(init_table(&t, 0, sizeof(int)) == -1, "init_table with 0 slots fails");
    CHECK(init_table(&t, 8, sizeof(int)) == 0, "init_table");
    CHECK(t.cap == 8 && t.len == 0, "cap and len after init");
    destroy_table(&t);
}

static void test_basic(void) {
    hashtable_t t;
    init_table(&t, 8, sizeof(int));

    int v = 42, out = 0;
    CHECK(put(&t, 7, &v) == 1, "put 7");
    CHECK(t.len == 1, "len after put");
    CHECK(get(&t, 7, &out) == 1 && out == 42, "get 7 returns 42");
    CHECK(get(&t, 8, &out) == -1, "get missing key fails");

    CHECK(del(&t, 7) == 1, "del 7");
    CHECK(t.len == 0, "len after del");
    CHECK(get(&t, 7, &out) == -1, "get after del fails");
    CHECK(del(&t, 7) == -1, "del twice fails");
    CHECK(del(&t, 0) == -1, "del key 0 on empty table fails");

    destroy_table(&t);
}

static void test_replace(void) {
    hashtable_t t;
    init_table(&t, 8, sizeof(int));

    int v = 1, out = 0;
    put(&t, 3, &v);
    v = 2;
    CHECK(put(&t, 3, &v) == 1, "put existing key");
    CHECK(t.len == 1, "replace doesn't grow len");
    CHECK(get(&t, 3, &out) == 1 && out == 2, "get returns replaced value");

    destroy_table(&t);
}

static void test_collisions(void) {
    hashtable_t t;
    init_table(&t, 4, sizeof(int));

    // 1, 5, 9 and 13 all land in slot 1 when cap is 4
    int keys[] = {1, 5, 9, 13};
    for (int i = 0; i < 4; i++) {
        int v = keys[i] * 100;
        CHECK(put(&t, keys[i], &v) == 1, "put colliding key");
    }
    CHECK(t.len == 4, "len after colliding puts");

    // remove from the middle and both ends of the chain
    CHECK(del(&t, 5) == 1, "del middle of chain");
    CHECK(del(&t, 1) == 1, "del head of chain");
    CHECK(del(&t, 13) == 1, "del tail of chain");

    int out = 0;
    CHECK(get(&t, 9, &out) == 1 && out == 900, "remaining key still found");
    CHECK(get(&t, 5, &out) == -1, "deleted key gone");
    CHECK(t.len == 1, "len after chain deletes");

    destroy_table(&t);
}

static void test_many(void) {
    hashtable_t t;
    init_table(&t, 7, sizeof(int));

    // far more keys than slots, so every chain gets long
    int n = 200;
    for (int k = 0; k < n; k++) {
        int v = k * 10;
        CHECK(put(&t, k, &v) == 1, "put many");
    }
    CHECK(t.len == (size_t) n, "len after many puts");

    for (int k = 0; k < n; k += 2) {
        CHECK(del(&t, k) == 1, "del even key");
    }
    for (int k = 0; k < n; k++) {
        int out = -1;
        int found = get(&t, k, &out) == 1;
        CHECK(found == (k % 2 == 1), "only odd keys remain");
        if (found) CHECK(out == k * 10, "odd key keeps its value");
    }

    destroy_table(&t);
}

static void test_negative_keys(void) {
    hashtable_t t;
    init_table(&t, 8, sizeof(int));

    int keys[] = {-1, -8, -9, -1000};
    for (int i = 0; i < 4; i++) {
        int v = keys[i];
        CHECK(put(&t, keys[i], &v) == 1, "put negative key");
    }
    for (int i = 0; i < 4; i++) {
        int out = 0;
        CHECK(get(&t, keys[i], &out) == 1 && out == keys[i], "get negative key");
    }

    destroy_table(&t);
}

static void test_struct(void) {
    hashtable_t t;
    init_table(&t, 8, sizeof(point_t));

    point_t a = {1, 2, "origin"};
    put(&t, 5, &a);
    a.x = 99; // table should hold its own copy

    point_t out;
    CHECK(get(&t, 5, &out) == 1, "get struct");
    CHECK(out.x == 1 && out.y == 2 && strcmp(out.name, "origin") == 0,
          "struct value round-trips");

    destroy_table(&t);
}

int main(void) {
    test_init();
    test_basic();
    test_replace();
    test_collisions();
    test_many();
    test_negative_keys();
    test_struct();

    if (fails == 0) {
        printf("all tests passed\n");
    } else {
        printf("%d check(s) failed\n", fails);
    }
    return fails != 0;
}
