#include <stdlib.h>
#include <string.h>
#include "linkedlist.h"

int init_list(linkedlist_t *ll) {
    listnode_t *head = malloc(sizeof(listnode_t));
    if (head==NULL) return -1;

    listnode_t *tail = malloc(sizeof(listnode_t));
    if (tail==NULL) {free(head); return -1;}

    head->next = tail;
    head->prev = NULL;

    tail->prev = head;
    tail->next = NULL;

    ll->head = head;
    ll->tail = tail;
    return 1;
}

int insert(linkedlist_t *ll, int key, void* value, size_t bytes) {
    listnode_t *prev_node = ll->tail->prev;
    listnode_t *next_node = ll->tail;

    listnode_t *new_node = malloc(sizeof(listnode_t));
    if (new_node==NULL) {
        return -1;
    }
    new_node->key = key;
    void *buf =malloc(bytes);
    if (buf==NULL) {
        free(new_node);
        return -1;
    }   
    memcpy(buf, value, bytes);
    new_node->value = buf;

    prev_node->next = new_node;
    new_node->prev = prev_node;

    next_node->prev = new_node;
    new_node->next = next_node;
    return 1;
}

int delete(linkedlist_t *ll, int key){
    listnode_t *node = find(ll, key);
    if (node==NULL) {
        return -1;
    }

    listnode_t *prev_node = node->prev;
    listnode_t *next_node = node->next;

    prev_node->next = next_node;
    next_node->prev = prev_node;

    free(node->value);
    free(node);
    return 1;
}

listnode_t* find(linkedlist_t *ll, int key){
    listnode_t *e;
    for (e=ll->head->next; e!=ll->tail; e=e->next) {
        if (e->key == key) {
            return e;
        }
    }
    return NULL;
}

void destroy_list(linkedlist_t *ll) {
    listnode_t *e = ll->head->next;
    while (e != ll->tail) {
        listnode_t *next = e->next;
        free(e->value);
        free(e);
        e = next;
    }
    free(ll->head);
    free(ll->tail);
}