#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "helpers.h"

int main(int argc, char *argv[]) {
    //prelucreaza argumentele
    if (argc != 4)
        printf("You haven t entered suficient arguments\n");
    char task[4];
    strcpy(task, argv[1]);
    //printf("%s\n%s\n%s\n", task, argv[2], argv[3]);
    FILE *in = fopen(argv[2], "rt");
    FILE *out = fopen(argv[3], "wt");
    int no_sat;
    fscanf(in, "%d", &no_sat);
    int frec[no_sat];
    char **name = (char **)malloc(no_sat * sizeof(*name));
    if (!name) {
        printf("Malloc error satelite name\n");
        return -1;
    }
    read_input(no_sat, frec, name, in);
    //printf("%d\n", no_sat);
    heap_node *root = create_bt(no_sat, frec, name);
    switch (task[2])
    {
    case '1':
        bfs(root, out);    
        break;
    case '2':
        decode(root, in, out);
        break;
    case '3':
        codify(root, in, out);
        break;
    case '4':
        read_children_lca(root, in, out);
    default:
        break;
    }
    fclose(in);
    fclose(out);
    free_memory(root, name, no_sat);
    return 0;
}