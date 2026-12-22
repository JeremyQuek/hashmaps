#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "orderedmap.h"

static int fails = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } \
} while (0)

typedef struct {
    int x, y;
    char name[16];
} point_t;

// walks the tree and checks every AVL invariant: keys in order, stored
// heights correct, balance factor within 1, parent links consistent.
// returns the subtree height, or -1 if something is broken
static int check_node(avlnode_t *n, avlnode_t *parent, int parent_type,
                      long lo, long hi, int *count) {
    if (n == NULL) return 0;
    if (n->parent != parent || n->parent_type != parent_type) return -1;
    if (n->key <= lo || n->key >= hi) return -1;

    int lh = check_node(n->left, n, 0, lo, n->key, count);
    int rh = check_node(n->right, n, 1, n->key, hi, count);
    if (lh < 0 || rh < 0) return -1;
    if (lh - rh > 1 || rh - lh > 1) return -1;

    int h = (lh > rh ? lh : rh) + 1;
    if (n->height != h) return -1;

    (*count)++;
    return h;
}

// returns the number of keys if the tree is valid, -1 otherwise
static int check_avl(orderedmap *m) {
    int count = 0;
    int h = check_node(m->root->left, m->root, 0, (long) INT_MIN - 1, (long) INT_MAX + 1, &count);
    return h < 0 ? -1 : count;
}

static void collect(avlnode_t *n, int *keys, int *idx) {
    if (n == NULL) return;
    collect(n->left, keys, idx);
    keys[(*idx)++] = n->key;
    collect(n->right, keys, idx);
}

static void test_basic(void) {
    orderedmap m;
    CHECK(init_avl(&m) == 1, "init_avl");
    CHECK(check_avl(&m) == 0, "empty map is valid");

    int v = 42, out = 0;
    CHECK(get(&m, 7, &out, sizeof(int)) == -1, "get on empty map fails");
    CHECK(del(&m, 7) == -1, "del on empty map fails");

    CHECK(insert(&m, 7, &v, sizeof(int)) == 1, "insert 7");
    CHECK(get(&m, 7, &out, sizeof(int)) == 1 && out == 42, "get 7 returns 42");
    CHECK(get(&m, 8, &out, sizeof(int)) == -1, "get missing key fails");

    CHECK(del(&m, 7) == 1, "del 7");
    CHECK(get(&m, 7, &out, sizeof(int)) == -1, "get after del fails");
    CHECK(del(&m, 7) == -1, "del twice fails");
    CHECK(check_avl(&m) == 0, "map empty again");

    destroy_tree(&m);
}

static void test_replace(void) {
    orderedmap m;
    init_avl(&m);

    int v = 1, out = 0;
    insert(&m, 3, &v, sizeof(int));
    v = 2;
    CHECK(insert(&m, 3, &v, sizeof(int)) == 1, "insert existing key");
    CHECK(check_avl(&m) == 1, "replace doesn't add a node");
    CHECK(get(&m, 3, &out, sizeof(int)) == 1 && out == 2, "get returns replaced value");

    destroy_tree(&m);
}

// each of these insertion orders forces one rotation case at the root
static void test_rotations(void) {
    int cases[4][3] = {
        {3, 2, 1},  // left left
        {3, 1, 2},  // left right
        {1, 2, 3},  // right right
        {1, 3, 2},  // right left
    };
    const char *names[4] = {"left left", "left right", "right right", "right left"};

    for (int c = 0; c < 4; c++) {
        orderedmap m;
        init_avl(&m);
        for (int i = 0; i < 3; i++) {
            int v = cases[c][i];
            insert(&m, cases[c][i], &v, sizeof(int));
        }
        CHECK(check_avl(&m) == 3, names[c]);
        CHECK(m.root->left->key == 2, names[c]);
        destroy_tree(&m);
    }
}

static void test_sequential(void) {
    orderedmap m;
    init_avl(&m);

    // sorted inserts would make a plain BST a linked list
    int n = 1000;
    for (int k = 0; k < n; k++) {
        int v = k * 10;
        insert(&m, k, &v, sizeof(int));
    }
    CHECK(check_avl(&m) == n, "valid after sorted inserts");
    CHECK(m.root->left->height <= 15, "height stays logarithmic");

    // delete in reverse order, checking as we go
    for (int k = n - 1; k >= n / 2; k--) {
        CHECK(del(&m, k) == 1, "del sorted key");
    }
    CHECK(check_avl(&m) == n / 2, "valid after sorted deletes");

    destroy_tree(&m);
}

static void test_mixed(void) {
    orderedmap m;
    init_avl(&m);

    // pseudo random order so deletes hit leaves, one child and two child nodes
    int n = 500;
    for (int i = 0; i < n; i++) {
        int k = (i * 37) % n;
        int v = k * 10;
        insert(&m, k, &v, sizeof(int));
    }
    CHECK(check_avl(&m) == n, "valid after shuffled inserts");

    for (int i = 0; i < n; i++) {
        int k = (i * 113) % n;
        if (k % 3 == 0) {
            CHECK(del(&m, k) == 1, "del shuffled key");
            if (check_avl(&m) < 0) {
                CHECK(0, "invalid after delete");
                break;
            }
        }
    }

    for (int k = 0; k < n; k++) {
        int out = -1;
        int found = get(&m, k, &out, sizeof(int)) == 1;
        CHECK(found == (k % 3 != 0), "only non multiples of 3 remain");
        if (found) CHECK(out == k * 10, "remaining key keeps its value");
    }

    destroy_tree(&m);
}

static void test_ordered(void) {
    orderedmap m;
    init_avl(&m);

    int keys[] = {50, -3, 70, 20, 0, 60, 80, -100, 40};
    int n = sizeof(keys) / sizeof(keys[0]);
    for (int i = 0; i < n; i++) {
        insert(&m, keys[i], &keys[i], sizeof(int));
    }

    int got[16], idx = 0;
    collect(m.root->left, got, &idx);
    CHECK(idx == n, "in order walk sees every key");
    for (int i = 1; i < idx; i++) {
        CHECK(got[i - 1] < got[i], "keys come out sorted");
    }

    destroy_tree(&m);
}

static void test_struct(void) {
    orderedmap m;
    init_avl(&m);

    point_t a = {1, 2, "origin"};
    insert(&m, 5, &a, sizeof(point_t));
    a.x = 99; // map should hold its own copy

    point_t out;
    CHECK(get(&m, 5, &out, sizeof(point_t)) == 1, "get struct");
    CHECK(out.x == 1 && out.y == 2 && strcmp(out.name, "origin") == 0,
          "struct value round-trips");

    destroy_tree(&m);
}

int main(void) {
    test_basic();
    test_replace();
    test_rotations();
    test_sequential();
    test_mixed();
    test_ordered();
    test_struct();

    if (fails == 0) {
        printf("all tests passed\n");
    } else {
        printf("%d check(s) failed\n", fails);
    }
    return fails != 0;
}
