#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "avl.h"

int init_avl(avl *tree) {
    avlnode_t *root = malloc(sizeof(avlnode_t));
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

avlnode_t* _find(avl *tree,int key) {
    avlnode_t *cur = tree->root->left;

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

int get(avl *tree, int key, void *buf, size_t bytes) {
    avlnode_t *node = _find(tree, key);
    if (node==NULL) return -1;

    memcpy(buf, node->value, bytes);
    return 1;
}

int _height(avlnode_t *node) {
    if (node==NULL) return 0;
    avlnode_t *l = node->left;
    avlnode_t *r = node->right;

    if (l == NULL && r == NULL) return 1;
    else if (l == NULL) return r->height + 1;
    else if (r == NULL) return l->height + 1;
    else return (l->height >= r->height) ? l->height + 1 : r->height + 1;
}

int _balance_factor(avlnode_t *node) {
    if (node==NULL) return 0;

    int l = _height(node->left);
    int r= _height(node->right);
    return l-r;
}

void _rebalance(avlnode_t *node) {
    int balance_factor = _balance_factor(node);
    avlnode_t *p = node->parent;
    int p_type = node->parent_type;

    if (balance_factor > 1) {
        if (_balance_factor(node->left) >= 0) {
            // left left
            avlnode_t *l = node->left;
            avlnode_t *l_r_granchild = l->right;

            node->left = l_r_granchild;
            if (l_r_granchild != NULL) {
                l_r_granchild->parent = node;
                l_r_granchild->parent_type = 0;
            }

            l->right = node;
            node->parent = l;
            node->parent_type = 1;

            l->parent = p;
            l->parent_type = p_type;
            if (p_type == 0) p->left = l;
            else p->right = l;

            node->height = _height(node);
            l->height = _height(l);
        } else {
            // left right
            avlnode_t *l = node->left;
            avlnode_t *l_r_granchild = l->right;
            avlnode_t *l_r_l_ggc = l_r_granchild->left;
            avlnode_t *l_r_r_ggc = l_r_granchild->right;

            // link 1:
            l->right = l_r_l_ggc;
            if (l_r_l_ggc != NULL) {
                l_r_l_ggc->parent = l;
                l_r_l_ggc->parent_type = 1;
            }

            // link 2:
            l_r_granchild->left = l;
            l->parent = l_r_granchild;
            l->parent_type = 0;

            // link 3:
            node->left = l_r_r_ggc;
            if (l_r_r_ggc != NULL) {
                l_r_r_ggc->parent = node;
                l_r_r_ggc->parent_type = 0;
            }

            // link 4:
            l_r_granchild->right = node;
            node->parent = l_r_granchild;
            node->parent_type = 1;

            // link 5:
            l_r_granchild->parent = p;
            l_r_granchild->parent_type = p_type;
            if (p_type == 0) p->left = l_r_granchild;
            else p->right = l_r_granchild;

            node->height = _height(node);
            l->height = _height(l);
            l_r_granchild->height = _height(l_r_granchild);
        }
    } else if (balance_factor < -1) {
        if (_balance_factor(node->right) <= 0) {
            // right right
            avlnode_t *r = node->right;
            avlnode_t *r_l_granchild = r->left;

            node->right = r_l_granchild;
            if (r_l_granchild != NULL) {
                r_l_granchild->parent = node;
                r_l_granchild->parent_type = 1;
            }

            r->left = node;
            node->parent = r;
            node->parent_type = 0;

            r->parent = p;
            r->parent_type = p_type;
            if (p_type == 0) p->left = r;
            else p->right = r;

            node->height = _height(node);
            r->height = _height(r);
        } else {
            // right left
            avlnode_t *r = node->right;
            avlnode_t *r_l_granchild = r->left;
            avlnode_t *r_l_r_ggc = r_l_granchild->right;
            avlnode_t *r_l_l_ggc = r_l_granchild->left;

            // link 1:
            r->left = r_l_r_ggc;
            if (r_l_r_ggc != NULL) {
                r_l_r_ggc->parent = r;
                r_l_r_ggc->parent_type = 0;
            }

            // link 2:
            r_l_granchild->right = r;
            r->parent = r_l_granchild;
            r->parent_type = 1;

            // link 3:
            node->right = r_l_l_ggc;
            if (r_l_l_ggc != NULL) {
                r_l_l_ggc->parent = node;
                r_l_l_ggc->parent_type = 1;
            }

            // link 4:
            r_l_granchild->left = node;
            node->parent = r_l_granchild;
            node->parent_type = 0;

            // link 5:
            r_l_granchild->parent = p;
            r_l_granchild->parent_type = p_type;
            if (p_type == 0) p->left = r_l_granchild;
            else p->right = r_l_granchild;

            node->height = _height(node);
            r->height = _height(r);
            r_l_granchild->height = _height(r_l_granchild);
        }
    }
}

int _create_and_link_node(avlnode_t *parent, int parent_type, int key, void *value, size_t bytes) {
    avlnode_t *node;
    node = malloc(sizeof(avlnode_t));
    if (node==NULL) return -1;
    void *buf = malloc(bytes);
    if (buf==NULL) {free(node); return -1;}

    memcpy(buf, value, bytes);
    node->value = buf;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    
    node->parent = parent;
    node->parent_type = parent_type;
    if (parent_type==0) {
        parent->left = node;
    } else {
        parent->right = node;
    }
    return 1;
}

// -1 = unsucc, //1= insert, //0 = replace
int _dfs_insert(avlnode_t *node, int key, void* value, size_t bytes) {
    int res = 0;
    if (key ==node->key) {
        //replace
        void *old = node->value;
        void *new = malloc(bytes);
        if (new==NULL) return -1;

        memcpy(new, value, bytes);
        node->value = new;
        free(old);
        return 0;
    }  
    
    if (key<node->key){
        if (node->left!=NULL) {res = _dfs_insert(node->left, key, value, bytes);}
        else {res = _create_and_link_node(node, 0, key, value, bytes);}

    } else {
        if (node->right!=NULL) {res = _dfs_insert(node->right, key, value, bytes);}
        else {res = _create_and_link_node(node, 1, key, value, bytes);}
    }

    if (res==1) {
        node->height = _height(node);
        _rebalance(node);
        return 1;
    }
    return res;
}

int insert(avl *tree, int key, void *value, size_t bytes) {
    avlnode_t *root = tree->root;
    avlnode_t *cur = tree->root->left;

    if (cur==NULL) return _create_and_link_node(root, 0, key, value, bytes);

    int res = _dfs_insert(cur, key, value, bytes);
    return (res==-1) ? -1 : 1;
}

int _dfs_del(avlnode_t *node, int key) {
    if (node==NULL) return -1;
    
    if (key==node->key) {
        avlnode_t *l = node->left;
        avlnode_t *r = node->right;
        avlnode_t *p = node->parent;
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
            // count num nodes from cur to predecessor
            avlnode_t *pre = node->left;
            
            int node_count =1;
            avlnode_t **stack = NULL;
            while (pre->right!=NULL) {pre = pre->right; node_count++;}

            if (node_count>1) {
                // create the node stack
                stack = malloc(sizeof(avlnode_t *) * (node_count-1));
                if (stack==NULL) return -1;   

                pre = node->left;
                int idx =0;
                while (pre->right!=NULL) {stack[idx]=pre; idx++; pre = pre->right;}
            }

            // Do the unlinking
            avlnode_t *pre_parent = pre->parent;

            if (pre->left!= NULL) {
                pre->left->parent = pre_parent;
                pre->left->parent_type = (pre == node->left) ? 0 : 1;
            }

            if (pre ==node->left) node->left = pre->left;
            else pre_parent->right = pre->left; //null or not both cases work

            // Free old stuff
            void *old = node->value;
            node->value = pre->value;
            
            // Update
            node->key = pre->key;
            free(old);
            free(pre);

            // Rebalance nodes in stack
            if (stack!=NULL) {
                for (int i=node_count-2; i>-1; i--) {
                    stack[i]->height = _height(stack[i]);
                    _rebalance(stack[i]);
                }
                free(stack);
            }
            node->height = _height(node);
            _rebalance(node);
        }
        return 1;
    }

    int res;
    if (key<node->key) {
        res = _dfs_del(node->left, key);
    } else {
        res = _dfs_del(node->right, key);
    }

    if (res==1) {
        node->height = _height(node);
        _rebalance(node);
    }
    return res;
}

int del(avl *tree, int key) {
    return _dfs_del(tree->root->left, key);
}

void _dfs_free(avlnode_t *node) {
    if (node==NULL) return;
    _dfs_free(node->left);
    _dfs_free(node->right);

    free(node->value);
    free(node);
}

void destroy_tree(avl *tree) {
    _dfs_free(tree->root);
}

void _print_inorder(avlnode_t *n) {
    if (n==NULL) return;
    _print_inorder(n->left);
    printf("  key=%d val=%d\n", n->key, *(int *)n->value);
    _print_inorder(n->right);
}

void print_avl(avl *tree) {
    _print_inorder(tree->root->left);
    printf("\n");
}
