#ifndef HELPERS_H
#define HELPERS_H
/* Get the index of the parent */
#ifndef GO_UP
#define GO_UP(x) (((x) - 1) >> 1)
#endif
/* Get the index of the left child */
#ifndef GO_LEFT
#define GO_LEFT(x) (((x) << 1) + 1)
#endif
/* Get the index of the right child */
#ifndef GO_RIGHT
#define GO_RIGHT(x) (((x) << 1) + 2)
#endif

typedef struct heap_node heap_node;
struct heap_node
{
	int freq;
	char *name;
	heap_node *left, *right;
};

typedef struct minHeap minHeap;
struct minHeap
{
	int capacity;
	int size;
	heap_node **arr;
};

void print_arr(minHeap *minHeap, char *mess);

void read_input(int no_sat, int frec[], char **name,
				FILE *in);

minHeap *create_min_heap(int no_sat);

heap_node *create_node(int frec, char *name);

void swap_nodes(heap_node **n1, heap_node **n2);

int compare_strings(minHeap *minHeap, int left, int right);

void check_parent_and_children(minHeap *minHeap, int parent, int left, int right);

void sort_min_heap(minHeap *minHeap, int parent);

int is_one_minHeap(minHeap *minHeap);

void insert_minHeap(minHeap *minHeap, heap_node *new_node);

heap_node *remove_min(minHeap *minHeap);

int compareHeapNodes(const void *p1, const void *p2);

heap_node *create_bt(int no_sat, int frec[], char **name);


//DELETE
typedef struct QueueNode {
    heap_node *tree_node;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

Queue *createQueue(void);

int isEmpty(Queue *q);

void enqueue(Queue *q, heap_node *tree_node);

heap_node*dequeue(Queue *q);

void freeQueue(Queue *q);

void bfs(heap_node *root, FILE *out);

void free_node(heap_node *node);

void free_bt(heap_node *root);

int is_leaf(heap_node *node);

void decode(heap_node *root, FILE *in, FILE *out);

int DFS(const char *leaf, heap_node *node, char **code, int depth);

void codify(heap_node *root, FILE *in, FILE* out);

heap_node* findNode(heap_node* root, const char* name);

heap_node* find_nodeByName(heap_node* root, heap_node* n1, heap_node* n2);

void read_children_lca(heap_node *root, FILE *in, FILE *out);

void free_memory(heap_node *root, char **name, int no_sat);

#endif
