#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "bst.h"

int init_bst(bst *tree) {
    node_t *root = malloc(sizeof(node_t));
    if (root==NULL) return -1;
    
    root->left = NULL;
    root->right = NULL;
    root->parent = NULL;

    //sentimental
    root->value = 0; 
    root->value = NULL;
    root->parent_type = 0;
    root->key =0;

    tree->root = root;
    return 1;
}

node_t* _find(bst *tree,int key) {
    node_t *cur = tree->root->left;

    while(cur!=NULL) {
        if (key ==cur->key) {
            return cur;
        } else if (key<cur->key) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return NULL;
}

int _create_and_link_node(node_t *parent, int parent_type, int key, void *value, size_t bytes) {
    node_t *node;
    node = malloc(sizeof(node_t));
    if (node==NULL) return -1;
    void *buf = malloc(bytes);
    if (buf==NULL) {free(node); return -1;}

    memcpy(buf, value, bytes);
    node->value = buf;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    
    node->parent = parent;
    node->parent_type = parent_type;
    if (parent_type==0) {
        parent->left = node;
    } else {
        parent->right = node;
    }
    return 1;
}

int insert(bst *tree, int key, void *value, size_t bytes) {
    node_t *root = tree->root;
    node_t *cur = tree->root->left;

    if (cur==NULL) {
        return _create_and_link_node(root, 0, key, value, bytes);
    }

    while (1) {
        if (key ==cur->key) {
            //replace
            void *old = cur->value;
            void *new = malloc(bytes);
            if (new==NULL) return -1;

            memcpy(new, value, bytes);
            cur->value = new;
            free(old);
            return 1;
        } else if (key<cur->key){
            if (cur->left!=NULL) {
                cur=cur->left; 
                continue;
            }
            return _create_and_link_node(cur, 0, key, value, bytes);
        } else {
            if (cur->right!=NULL) {
                cur=cur->right; 
                continue;
            }
            return _create_and_link_node(cur, 1, key, value, bytes);
        }
    }
}


int get(bst *tree, int key, void *buf, size_t bytes) {
    node_t *node = _find(tree, key);
    if (node==NULL) return -1;

    memcpy(buf, node->value, bytes);
    return 1;
}


int del(bst *tree, int key) {
    node_t *node = _find(tree, key);
    if (node==NULL) return -1;

    node_t *l = node->left;
    node_t *r = node->right;
    node_t *p = node->parent;
    int p_type = node->parent_type;

    if (l==NULL && r==NULL) {
        if (p_type==0) p->left = NULL;
        else p->right = NULL;

        free(node->value);
        free(node);
    } else if (r==NULL) {
        if (p_type==0) p->left = l;
        else p->right = l;

        l->parent = p;
        l->parent_type = p_type;


        free(node->value);  
        free(node);
    } else if (l==NULL) {
        if (p_type==0) p->left = r;
        else p->right = r;

        r->parent = p;
        r->parent_type = p_type;

        free(node->value);  
        free(node);
    } else {
        node_t *pre = node->left;

        while (pre->right!=NULL) pre = pre->right;

        node_t *pre_parent = pre->parent;

        if (pre->left!= NULL) {
            pre->left->parent = pre_parent;
            pre->left->parent_type = (pre == node->left) ? 0 : 1;
        }

        if (pre ==node->left) node->left = pre->left;
        else pre_parent->right = pre->left; //null or not both cases work

        void *old = node->value;
        node->value = pre->value;

        node->key = pre->key;
        free(old);
        free(pre);
    }
    return 1;
}

void _dfs_free(node_t *node) {
    if (node==NULL) return;
    _dfs_free(node->left);
    _dfs_free(node->right);

    free(node->value);
    free(node);
}

void destroy_tree(bst *tree) {
    _dfs_free(tree->root);
}

void _print_inorder(node_t *n) {
    if (n==NULL) return;
    _print_inorder(n->left);
    printf("  key=%d val=%d\n", n->key, *(int *)n->value);
    _print_inorder(n->right);
}

void print_bst(bst *tree) {
    _print_inorder(tree->root->left);
    printf("\n");
}
