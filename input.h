#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct _edge
{
    int start;
    int end;
    int *weights;
    int period;
} edge;

typedef struct _vertex
{
    int label;
    int num_outgoing;
    edge **edges; // array of outgoing edges
    int *dists;   // array for minimum cost at each step number
    int *pred;    // array for predecessor at each step number
} vertex;

void get_input(FILE *file, vertex **graph, int V, int N);
void free_graph(vertex **graph, int V);