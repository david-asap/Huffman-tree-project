#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "helpers.h"

// void print_arr(minHeap *minHeap, char *mess) {
// 	printf("%s\n", mess);
// 	for(int i = 0; i < minHeap->size; i++)
// 		printf("%d %s\n", minHeap->arr[i]->freq, minHeap->arr[i]->name);
// }

//Reas the input
void read_input(int no_sat, int frec[], char **name, FILE *in) {
    for (int i = 0; i < no_sat; i++) {
		char buffer[256];
		fscanf(in, "%d%255s", &frec[i], buffer);
		name[i] = strdup(buffer);
		if (!name[i]) {
			printf("Malloc error statelite name2\n");
			for (int j = 0; j < i; j++)
				free(name[j]);
			free(name);
		}
	}
}

//Creates the min heap
minHeap *create_min_heap(int no_sat) {
	minHeap *create = (minHeap *)malloc(sizeof(*create));
	if (!create)
		printf("Malloc error min heap\n");
	create->capacity = no_sat;
	create->size = 0;
	create->arr = (heap_node **)malloc(create->capacity * sizeof(heap_node *));
	if (!create->arr) {
		printf("Malloc error min heap\n");
		free(create);
		return NULL;
	}
	return create;
}

//Creates a node
heap_node *create_node(int frec, char *name) {
	heap_node *node = (heap_node *)malloc(sizeof(*node));
	node->freq = frec;
	node->name = strdup(name);
	if (!node->name) {
		printf("Malloc error copying name\n");
		free(node);
	}
	node->left = node->right = NULL;
	return node;
}

void swap_nodes(heap_node **n1, heap_node **n2) {
	heap_node *aux = *n1;
	*n1 = *n2;
	*n2 = aux;
}

//checks if needs swap for alphabetical order
int compare_strings(minHeap *minHeap, int left, int right) {
	if (minHeap->arr[left]->freq == minHeap->arr[right]->freq) {
		int mini;
		if (strlen(minHeap->arr[left]->name) > strlen(minHeap->arr[right]->name))
			mini = strlen(minHeap->arr[right]->name);
		else
			mini = strlen(minHeap->arr[left]->name);
		if (strncmp(minHeap->arr[left]->name, minHeap->arr[right]->name, mini) > 0)
			return 1;
	}
	return 0;
}

//sort the nodes (parent and his children) in alphabetical order
void check_parent_and_children(minHeap *minHeap, int parent, int left, int right) {
	if (compare_strings(minHeap, left, right))
		swap_nodes(&minHeap->arr[left], &minHeap->arr[right]);
	if (compare_strings(minHeap, parent, left)) {
		swap_nodes(&minHeap->arr[parent], &minHeap->arr[left]);
		if (compare_strings(minHeap, left, right))
				swap_nodes(&minHeap->arr[left], &minHeap->arr[right]);
	}
}

void sort_min_heap(minHeap *minHeap, int parent) {
	int mini = parent;
	int left = GO_LEFT(parent);
	int right = GO_RIGHT(parent);

	//checks if the parent is the smallest
	if (left < minHeap->size && minHeap->arr[mini]->freq > minHeap->arr[left]->freq)
		mini = left;
	if (right < minHeap->size && minHeap->arr[mini]->freq > minHeap->arr[right]->freq)
		mini = right;

	if (mini != parent) {
		swap_nodes(&minHeap->arr[mini], &minHeap->arr[parent]);
		sort_min_heap(minHeap, mini);
	}
	//checks the alphabetic order
	if (left < minHeap->size && right < minHeap->size) {
		if (minHeap->arr[left]->freq > minHeap->arr[right]->freq)
			swap_nodes(&minHeap->arr[left], &minHeap->arr[right]);
		else
			check_parent_and_children(minHeap, parent, left, right);
	}
}

int is_one_minHeap(minHeap *minHeap) {
	return (minHeap->size == 1 ? 1 : 0);
}

//inster a node on last pos and rebuild the min-heap
void insert_minHeap(minHeap *minHeap, heap_node *new_node) {
	minHeap->size++;
	minHeap->arr[minHeap->size - 1] = new_node;
	qsort(minHeap->arr, minHeap->size,
		sizeof(minHeap->arr[0]), compareHeapNodes);
	sort_min_heap(minHeap, 0);
}

heap_node *remove_min(minHeap *minHeap) {
	heap_node *temp = minHeap->arr[0];
	minHeap->arr[0] = minHeap->arr[minHeap->size - 1];
	--minHeap->size;
	sort_min_heap(minHeap, 0);

  return temp;
}

//Compare function for quicksort
int compareHeapNodes(const void *p1, const void *p2) {
    const heap_node * const *n1 = p1;
    const heap_node * const *n2 = p2;
    if ((*n1)->freq < (*n2)->freq) return -1;
    if ((*n1)->freq > (*n2)->freq) return  1;
	int mini;
	if (strlen((*n1)->name) < strlen((*n2)->name))
		mini = strlen((*n1)->name);
	else
		mini = strlen((*n2)->name);
	if (strncmp((*n1)->name, (*n2)->name, mini) > 0)
		return 1;
	return -1;
}

//Creates the binary tree
heap_node *create_bt(int no_sat, int frec[], char **name) {
	minHeap *minHeap = create_min_heap(no_sat);
	for (int i = 0 ; i < minHeap->capacity; i++)
		minHeap->arr[i] = create_node(frec[i], name[i]);
	minHeap->size = no_sat;
	//builds the min heap
	qsort(minHeap->arr, minHeap->size,
		sizeof(minHeap->arr[0]), compareHeapNodes);
	sort_min_heap(minHeap, 0);
	//print_arr(minHeap, "Initial arr");
	while(!is_one_minHeap(minHeap)) {
		//extract the first 2 minimums
		heap_node *left = remove_min(minHeap);
		heap_node *right = remove_min(minHeap);

		//concatenate the names
		size_t first_str = strlen(left->name);
		size_t sec_str = strlen(right->name);
		char *aux = malloc(first_str + sec_str + 1);
		if (!aux) {
			printf("Malloc error aux name\n");
		}
		memcpy(aux, left->name, first_str);
		memcpy(aux + first_str, right->name, sec_str + 1);
		heap_node *new = create_node(left->freq + right->freq, aux);
		free(aux);
		new->left = left;
		new->right = right;
		insert_minHeap(minHeap, new);
	}
	heap_node *root = minHeap->arr[0];

	//free the minHeap
	free(minHeap->arr);
	free(minHeap);
	
	return root;
}

void bfs(heap_node *root, FILE *out) {
    if (!root) return;

    Queue *q = createQueue();
    enqueue(q, root);
	enqueue(q, NULL);
    while (!isEmpty(q)) {
        heap_node *curr = dequeue(q);
		//checks for node level
		if (curr == NULL) {
			fprintf(out, "\n");
			if (!isEmpty(q))
				enqueue(q, NULL);
		} else {
			fprintf(out, "%d-%s ", curr->freq, curr->name);
			//add children in queue
			if (curr->left)
				enqueue(q, curr->left);
			if (curr->right)
				enqueue(q, curr->right);
		}
    }

    freeQueue(q);
    fprintf(out, "\n");
}

void free_node(heap_node *node) {
	free(node->name);
	if (node->left)
		node->left = NULL;
	if (node->right)
		node->right = NULL;
	free(node);
}

void free_bt(heap_node* root) {
	if (!root) return;

    Queue *q = createQueue();
    enqueue(q, root);
	while(!isEmpty(q)) {
		heap_node *curr = dequeue(q);
		if (curr->left)
			enqueue(q, curr->left);
		if (curr->right)
			enqueue(q, curr->right);
		free_node(curr);
	}
	freeQueue(q);
}

int is_leaf(heap_node *node) {
	if (!node->left && !node->right)
		return 1;
	return 0;
}

//TASK 2
void decode(heap_node *root, FILE *in, FILE *out) {
	int no_cod;
	fscanf(in, "%d", &no_cod);
	//iterate through every codification
	for (int i = 0; i < no_cod; i++) {
		heap_node *node = root;
		char buff[1001];
		fscanf(in, "%s", buff);
	int length = strlen(buff);
	//finds the path
		for (int j = 0; j < length; j++) {
			if (is_leaf(node) && j < length) {
				fprintf(out, "%s ", node->name);
				node = root;
			}
			switch (buff[j])
			{
			case '0':
				if (node->left)
					node = node->left;
				break;
			case '1':
				if (node->right)
					node = node->right;
				break;
			default:
				fprintf (out ,"Invalid codification\n");
				break;
			}
		}
		if (is_leaf(node)) {
			fprintf(out, "%s\n", node->name);
		} else fprintf(out, "\n");
	}
}

//TASK 3
int DFS(const char *leaf, heap_node *node, char **code, int depth) {
    if (!node) return 0;
	//checks if found leaf
    if (!node->left && !node->right && strcmp(node->name, leaf) == 0) {
        char *tmp = realloc(*code, depth + 2);
        if (!tmp) return 0;
        *code = tmp;
        (*code)[depth] = '\0';
        return 1;
    }
	char *tmp = realloc(*code, depth + 2);
	if (!tmp) return 0;
	*code = tmp;
    (*code)[depth] = '0';
    if (DFS(leaf, node->left, code, depth + 1))
        return 1;
    (*code)[depth] = '1';
    if (DFS(leaf, node->right, code, depth + 1))
        return 1;
    return 0;
}

void codify(heap_node *root, FILE *in, FILE *out) {
    int no_leafs;
    fscanf(in, "%d", &no_leafs);
    for (int i = 0; i < no_leafs; i++) {
        char leaf[256];
        fscanf(in, "%255s", leaf);
        char *code = malloc(sizeof(*code));
        if (!code) continue;
        if (DFS(leaf, root, &code, 0))
            fprintf(out, "%s", code);
        else
            fprintf(out, "Invalid leaf: %s\n", leaf);
        free(code);
    }
	fprintf(out, "\n");
}

//TASK4
//Associate a name with a node
heap_node* findNode(heap_node* root, const char* name) {
    if (!root) return NULL;
    if (strcmp(root->name, name) == 0) 
        return root;
    heap_node *res = findNode(root->left, name);
    if (res) return res;
    return findNode(root->right, name);
}

//finds common ancestor of 2 nodes
heap_node* find_nodeByName(heap_node* root, heap_node* n1, heap_node* n2)
{
    if (!root) return NULL;
    if (root == n1 || root == n2)
        return root;

    heap_node *L = find_nodeByName(root->left,  n1, n2);
    heap_node *R = find_nodeByName(root->right, n1, n2);

    if (L && R) return root;
    return L ? L : R;
}

//Function for TASK 4
void read_children_lca(heap_node *root, FILE *in, FILE *out) {
	int no_satelits;
	fscanf(in, "%d", &no_satelits);
	char first_name[256];
	fscanf(in, "%s", first_name);
	heap_node *first_node = findNode(root, first_name);
	for (int i = 0; i < no_satelits - 1; i++) {
		char sec_name[256];
		fscanf(in, "%s", sec_name);
		heap_node *sec_node = findNode(root, sec_name);
		heap_node *lca = find_nodeByName(root, first_node, sec_node);
		first_node = lca;
	}
	fprintf(out, "%s\n", first_node->name);
}

//auxiliar functions
Queue *createQueue(void) {
    Queue *q = malloc(sizeof *q);
    if (!q) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}
    q->front = q->rear = NULL;
    return q;
}

int isEmpty(Queue *q) {
    return q->front == NULL;
}

void enqueue(Queue *q, heap_node *tree_node) {
    QueueNode *qn = malloc(sizeof *qn);
    if (!qn) {
		perror("malloc");
		return; 
	}
    qn->tree_node = tree_node;
    qn->next = NULL;
    if (q->rear) {
        q->rear->next = qn;
    } else {
        q->front = qn;
    }
    q->rear = qn;
}

heap_node*dequeue(Queue *q) {
    if (isEmpty(q)) return NULL;
    QueueNode *qn = q->front;
    heap_node *res = qn->tree_node;
    q->front = qn->next;
    if (!q->front) q->rear = NULL;
    free(qn);
    return res;
}

void freeQueue(Queue *q) {
    while (!isEmpty(q))
        dequeue(q);
    free(q);
}

void free_memory(heap_node *root, char **name, int no_sat) {
	free_bt(root);
    for (int i = 0; i < no_sat; i++)
        free(name[i]);
    free(name); 
} 
