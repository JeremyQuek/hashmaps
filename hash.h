#include <stddef.h>
#define MAX_REPROBE 10000

typedef struct {
    int key;
    int free;
    void *buf;
} tableentry_t;

typedef struct { 
    size_t cap;
    size_t elem_size;
    size_t len;
    tableentry_t *slots;
} hashtable_t;


int init_table(hashtable_t *t, size_t slots, size_t elem_size);
int hash(int k, int i, hashtable_t *t);
int probe_free(int key, hashtable_t *t);
int probe_key(int key, hashtable_t *t);
int insert(int key, hashtable_t *t, void* value);
void* get(int key, hashtable_t *t);
int delete(int key, hashtable_t *t);
int resize(hashtable_t *t);
void print_table(hashtable_t *t);