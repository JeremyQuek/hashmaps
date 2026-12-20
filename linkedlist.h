typedef struct listnode {
    int key;
    void *value;
    struct listnode *next;
    struct listnode *prev;
} listnode_t;

typedef struct {
    listnode_t *head;
    listnode_t *tail;
} linkedlist_t;

int init_list(linkedlist_t *ll);
void destroy_list(linkedlist_t *ll);
int delete(linkedlist_t *ll, int key);
listnode_t* find(linkedlist_t *ll, int key);
int insert(linkedlist_t *ll, int key, void* value, size_t bytes);