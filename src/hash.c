#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hash.h"

int init_table(hashtable_t *t, size_t slots, size_t elem_size) {
    tableentry_t *arr = (tableentry_t *) malloc(sizeof(tableentry_t) * slots);
    if (arr==NULL) {
        return -1;
    }

    for (int i=0;i<slots;i++) {
        arr[i] = (tableentry_t) {.key=0,.free=1,.buf=NULL};
    }
    
    t->slots = arr;
    t->elem_size = elem_size;
    t->cap = slots;
    t->len = 0;
    return 0;

}

int hash(int k, int i, hashtable_t *t) {
    return ((k % t->cap) + (i*i + i)/2) % t->cap;
}

int probe_free(int key, hashtable_t *t) {
    int hash_key, found=0;
    for (int i=0;i< ((t->cap<MAX_REPROBE) ? t->cap : MAX_REPROBE); i++) {
        hash_key = hash(key, i, t);
        if (t->slots[hash_key].free==1) {
            found=1;
            break;
        }
    }

    if (!found){
        return -1;
    }

    return hash_key;
}

int probe_key(int key, hashtable_t *t) {
    int hash_key, found=0;
    for (int i=0;i< ((t->cap<MAX_REPROBE) ? t->cap : MAX_REPROBE); i++) {
        hash_key = hash(key, i, t);
        if (t->slots[hash_key].free==0 && t->slots[hash_key].key==key) {
            found=1;
            break;
        }
    }

    if (!found){
        return -1;
    }

    return hash_key;
}


int resize(hashtable_t *t) {
    tableentry_t *new_t = malloc(sizeof(tableentry_t) * t->cap * 2);
    if (new_t == NULL) {
        return -1;
    }
    for (size_t i=0;i<t->cap*2;i++) {
        new_t[i] = (tableentry_t) {.key=0,.free=1,.buf=NULL};
    }

    tableentry_t *old_buf = t->slots;
    t->slots = new_t;
    t->cap *= 2;

    for (int i=0;i<t->cap/2;i++) {
        if (old_buf[i].free==0) {
            int new_key = probe_free(old_buf[i].key, t);
            if (new_key==-1) return -1;

            t->slots[new_key].key =  old_buf[i].key;
            t->slots[new_key].free = 0;
            t->slots[new_key].buf = old_buf[i].buf;
        }
    }
    free(old_buf);
    return 1;
}


int insert(int key, hashtable_t *t, void* value) {
    if (t->cap== t->len) {
        int res = resize(t); 
        if (res==-1) return -1;
    }

    int hash_key = probe_free(key,t);
    if (hash_key==-1) {
        return -1;
    }

    void *buf = malloc(t->elem_size);
    if (buf==NULL) {
        return -1;
    }
    memcpy(buf, value, t->elem_size);
    t->slots[hash_key].buf = buf;
    t->slots[hash_key].free = 0;
    t->slots[hash_key].key = key;
    t->len++;
    return 1;
}

void* get(int key, hashtable_t *t){
    int hash_key = probe_key(key,t);
    if (hash_key==-1) {
        return NULL;
    }
    
    void *tmp = malloc(t->elem_size);
    if (tmp==NULL){
        return NULL;
    }
    memcpy(tmp, t->slots[hash_key].buf, t->elem_size);
    return tmp;
}

int delete(int key, hashtable_t *t){
    int hash_key = probe_key(key,t);
    if (hash_key==-1) {
        return -1;
    }

    free(t->slots[hash_key].buf);
    t->slots[hash_key].free=1;
    t->len--;
    return 1;
}

void print_table(hashtable_t *t) {
    printf("cap=%zu len=%zu\n", t->cap, t->len);
    for (size_t i=0;i<t->cap;i++) {
        if (t->slots[i].free) {
            printf("  [%zu] -\n", i);
        } else {
            printf("  [%zu] key=%d val=%d\n", i, t->slots[i].key, *(int *)t->slots[i].buf);
        }
    }
    printf("\n");
}