#include "a9.h"

int main(int argc, char **argv)
{
    if (argc != 2)
        return -1;

    int V;
    int N;

    FILE *file = fopen(argv[1], "r");

    fscanf(file, "%d %d", &V, &N);

    vertex **graph = (vertex **)malloc(V * sizeof(vertex *));
    for (int i = 0; i < V; i++)
    {
        graph[i] = malloc(sizeof(vertex));
        graph[i]->label = i;
        graph[i]->num_outgoing = 0;
        graph[i]->edges = NULL;

        graph[i]->dists = malloc(N * sizeof(int));
        graph[i]->pred = malloc(N * sizeof(int));
    }

    get_input(file, graph, V, N);

    fclose(file);

    int source_id;
    int target_id;

    while (scanf("%d %d", &source_id, &target_id) == 2)
    {
        pnode *path = dijkstra(source_id, target_id, V, N, graph);
        print_path(path);
        free_path(path);
    }

    free_graph(graph, V);
    free(graph);

    return 0;
}
