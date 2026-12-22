#include "linkedlist.h"
typedef linkedlist_t tableentry_t;

typedef struct {
    size_t cap;
    size_t len;
    size_t elem_size;
    tableentry_t *slots; 
} hashtable_t;

int del(hashtable_t *t, int key) ;
int get(hashtable_t *t, int key, void* buf);
int put(hashtable_t *t, int key, void* value) ;
void destroy_table(hashtable_t *t);
void print_table(hashtable_t *t);

int init_table(hashtable_t *t, size_t slots, size_t elem_size);
int hash(hashtable_t *t, int k);

listnode_t* probe_key(hashtable_t *t, int key);

