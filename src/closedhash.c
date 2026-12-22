#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "closedhash.h"

int init_table(hashtable_t *t, size_t slots, size_t elem_size) {
    if (slots == 0) return -1;
    tableentry_t *arr = (tableentry_t *) malloc(sizeof(tableentry_t) * slots);
    if (arr==NULL) {
        return -1;
    }

    for (size_t i=0;i<slots;i++) {
        int res = init_list(&arr[i]);
        if (res==-1) {
            for (size_t j=0;j<i;j++) {
                destroy_list(&arr[j]);
            }
            free(arr);
            return -1;
        }
    }
    
    t->slots = arr;
    t->elem_size = elem_size;
    t->cap = slots;
    t->len = 0;
    return 0;
}

int hash(hashtable_t *t, int k) {
    return (k+t->cap) % t->cap;
}

listnode_t* probe_key(hashtable_t *t, int key) {
    linkedlist_t *ll = &t->slots[hash(t, key)];
    listnode_t *res = find(ll, key);
    return res;
}

int get(hashtable_t *t, int key, void* buf) {
    listnode_t *node= probe_key(t, key);
    if (node==NULL) return -1;
    
    memcpy(buf, node->value, t->elem_size);
    return 1;
}

int put(hashtable_t *t, int key, void* value) {
    listnode_t *node= probe_key(t, key);
    if (node!=NULL) {
        //replace 
        memcpy(node->value, value, t->elem_size);
        return 1;
    }

    int slot = hash(t, key);
    int res = insert(&t->slots[slot], key, value, t->elem_size);
    if (res==-1) return -1;
    t->len++;
    return 1;
}

int del(hashtable_t *t, int key) {
    listnode_t *node= probe_key(t, key);
    if (node==NULL) {
        return -1;
    }
    int slot = hash(t, key);
    int res =  delete(&t->slots[slot], key);
    if (res==-1) return -1;
    t->len--;
    return 1;
}

void destroy_table(hashtable_t *t) {
    for (size_t i=0;i<t->cap;i++) {
        destroy_list(&t->slots[i]);
    }
    free(t->slots);
}

void print_table(hashtable_t *t) {
    printf("cap=%zu len=%zu\n", t->cap, t->len);
    for (size_t i=0;i<t->cap;i++) {
        printf("  [%zu]", i);
        for (listnode_t *n=t->slots[i].head->next;n!=t->slots[i].tail;n=n->next) {
            printf(" -> key=%d val=%d", n->key, *(int *)n->value);
        }
        printf("\n");
    }
    printf("\n");
}
