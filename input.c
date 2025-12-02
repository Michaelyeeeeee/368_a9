#include "input.h"

void get_input(FILE *file, vertex **graph, int V, int N)
{
    int start;
    int end;

    while (fscanf(file, "%d %d", &start, &end) == 2)
    {
        // create new edge
        edge *new_edge = malloc(sizeof(edge));
        new_edge->start = start;
        new_edge->end = end;
        new_edge->period = N;

        new_edge->weights = malloc(N * sizeof(int));

        for (int i = 0; i < N; i++)
        {
            fscanf(file, " %d", &new_edge->weights[i]);
        }

        // create new vertex
        vertex *source = graph[start];
        source->edges = realloc(source->edges, (source->num_outgoing + 1) * sizeof(edge *));
        source->edges[source->num_outgoing] = new_edge;
        source->num_outgoing++;
    }
}

void free_graph(vertex **graph, int V)
{
    if (graph == NULL)
        return;

    for (int i = 0; i < V; i++)
    {
        vertex *v = graph[i];
        if (v != NULL)
        {
            if (v->dists)
                free(v->dists);
            if (v->pred)
                free(v->pred);

            if (v->edges)
            {
                for (int j = 0; j < v->num_outgoing; j++)
                {
                    edge *e = v->edges[j];
                    if (e)
                    {
                        if (e->weights)
                            free(e->weights);
                        free(e);
                    }
                }
                free(v->edges);
            }

            free(v);
        }
    }
}
