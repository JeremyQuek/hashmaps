#include <string.h>
typedef struct node {
    int key;
    int height;
    void *value;
    struct node *left;
    struct node *right;
    struct node *parent;
    int parent_type;  //0:left, 1: right

} avlnode_t;

typedef struct {
    avlnode_t *root;
} avl;

void print_avl(avl *tree);

int init_avl(avl *tree);
int del(avl *tree, int key);
int get(avl *tree, int key, void *buf, size_t bytes);
int insert(avl *tree, int key, void *value, size_t bytes);
void destroy_tree(avl *tree);
