#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "input.h"

#define STATE_INDEX(label, step, N) ((label) * (N) + (step))

typedef struct _tnode
{
    int label;      // Vertex ID
    int step_index; // Current step % N
    long long distance;
    int pred_vertex; // Label of predecessor
    int pred_step;   // Step of predecessor
} tnode;

typedef struct _pnode
{
    int label;
    struct _pnode *next;
} pnode;

// Function Prototypes
pnode *dijkstra(int source_id, int target_id, int V, int N, vertex **graph);
void swap(tnode *a, tnode *b);
void heapify_up(tnode *arr, int *heap_index, int idx, int N);
void heapify_down(tnode *arr, int *heap_index, int idx, int n, int N);
pnode *reconstruct_path(int source_id, int end_node, int V, int N, vertex **graph);
void free_path(pnode *head);
void print_path(pnode *head);