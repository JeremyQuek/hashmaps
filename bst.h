#include <string.h>
typedef struct node {
    int key;
    void *value;
    struct node *left;
    struct node *right;
    struct node *parent;
    int parent_type;  //0:left, 1: right

} node_t;

typedef struct {
    node_t *root;
} bst;


void print_bst(bst *tree);

int init_bst(bst *tree);
int del(bst *tree, int key);
int get(bst *tree, int key, void *buf, size_t bytes);
int insert(bst *tree, int key, void *value, size_t bytes);
void destroy_tree(bst *tree);