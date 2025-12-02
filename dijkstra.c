#include "dijkstra.h"

pnode *dijkstra(int source_id, int target_id, int V, int N, vertex **graph)
{
    int total_states = V * N;

    tnode *min_heap = malloc(sizeof(tnode) * total_states);
    int *heap_index = malloc(sizeof(int) * total_states);

    // init all states
    for (int v = 0; v < V; v++)
    {
        for (int i = 0; i < N; i++)
        {
            int linear_idx = (v * N) + i;

            min_heap[linear_idx].label = v;
            min_heap[linear_idx].step_index = i;
            min_heap[linear_idx].distance = INT_MAX;
            min_heap[linear_idx].pred_vertex = -1;
            heap_index[linear_idx] = linear_idx;
            graph[v]->dists[i] = INT_MAX;
            graph[v]->pred[i] = -1;
        }
    }

    // init source and swap
    int src_idx = (source_id * N);
    min_heap[src_idx].distance = 0;
    graph[source_id]->dists[0] = 0;
    swap(&min_heap[0], &min_heap[src_idx]);
    int temp = (min_heap[src_idx].label * N) + min_heap[src_idx].step_index;
    heap_index[temp] = src_idx;
    int source_node_state = (source_id * N);
    heap_index[source_node_state] = 0;

    int heap_size = total_states;

    while (heap_size > 0)
    {
        // add top node to set S
        tnode u_node = min_heap[0];
        min_heap[0] = min_heap[heap_size - 1];
        int moved_top_state = (min_heap[0].label * N) + min_heap[0].step_index;
        heap_index[moved_top_state] = 0;

        heap_size--;
        // downward heapify to resort
        heapify_down(min_heap, heap_index, 0, heap_size, N);

        if (u_node.distance == INT_MAX)
            break;

        int u = u_node.label;
        int u_step = u_node.step_index;

        // iterate through all outgoing edges
        vertex *u_ptr = graph[u];
        for (int i = 0; i < u_ptr->num_outgoing; i++)
        {
            edge *e = u_ptr->edges[i];
            int v = e->end;

            // calculate weight based on step
            int weight = e->weights[u_step];
            int v_next_step = (u_step + 1) % N;

            int new_dist = u_node.distance + weight;

            // Check against current best distance for state
            if (new_dist < graph[v]->dists[v_next_step])
            {
                // Update graph storage
                graph[v]->dists[v_next_step] = new_dist;
                graph[v]->pred[v_next_step] = e->start;

                // Update Heap
                int linear_id = (v * N) + v_next_step;

                int current_heap_pos = heap_index[linear_id];

                // If it's still in the heap (pos < heap_size), update it
                if (current_heap_pos < heap_size)
                {
                    min_heap[current_heap_pos].distance = new_dist;
                    min_heap[current_heap_pos].pred_vertex = u;
                    min_heap[current_heap_pos].pred_step = u_step;

                    // update
                    heapify_up(min_heap, heap_index, current_heap_pos, N);
                }
            }
        }
    }

    free(min_heap);
    free(heap_index);

    return reconstruct_path(source_id, target_id, V, N, graph);
}

void swap(tnode *a, tnode *b)
{
    tnode temp = *a;
    *a = *b;
    *b = temp;
}

void heapify_up(tnode *arr, int *heap_index, int idx, int N)
{
    while (idx > 0)
    {
        int parent_idx = (idx - 1) / 2;

        if (arr[idx].distance < arr[parent_idx].distance)
        {
            int idx_state = (arr[idx].label * N) + arr[idx].step_index;
            int parent_state = (arr[parent_idx].label * N) + arr[parent_idx].step_index;

            heap_index[idx_state] = parent_idx;
            heap_index[parent_state] = idx;

            swap(&arr[idx], &arr[parent_idx]);
            idx = parent_idx;
        }
        else
        {
            break;
        }
    }
}

void heapify_down(tnode *arr, int *heap_index, int idx, int n, int N)
{
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < n && arr[left].distance < arr[smallest].distance)
        smallest = left;

    if (right < n && arr[right].distance < arr[smallest].distance)
        smallest = right;

    if (smallest != idx)
    {
        // REPLACED STATE_INDEX(...)
        int idx_state = (arr[idx].label * N) + arr[idx].step_index;
        int small_state = (arr[smallest].label * N) + arr[smallest].step_index;

        heap_index[idx_state] = smallest;
        heap_index[small_state] = idx;

        swap(&arr[idx], &arr[smallest]);
        heapify_down(arr, heap_index, smallest, n, N);
    }
}

pnode *reconstruct_path(int source_id, int end_node, int V, int N, vertex **graph)
{
    int final_min_dist = INT_MAX;
    int current_step = -1;

    for (int i = 0; i < N; i++)
    {
        if (graph[end_node]->dists[i] < final_min_dist)
        {
            final_min_dist = graph[end_node]->dists[i];
            current_step = i;
        }
    }

    if (current_step == -1 || final_min_dist == INT_MAX)
    {
        return NULL;
    }

    // trace path backwards
    pnode *path_head = NULL;
    int current_v = end_node;

    // loop until find source
    while (current_v != -1)
    {
        // add vertex to start of listt
        pnode *new_node = malloc(sizeof(pnode));
        new_node->label = current_v;
        new_node->next = path_head;
        path_head = new_node;

        if (current_v == source_id && current_step == 0)
        {
            break;
        }

        // Get the predecessor vertex ID (u) from the stored array
        int pred_v = graph[current_v]->pred[current_step];

        // If predecessor is -1, path didn't trace back to the source.
        if (pred_v == -1)
        {
            free_path(path_head);
            return NULL;
        }

        // Calculate the predecessor step
        int pred_step = (current_step - 1 + N) % N;
        current_v = pred_v;
        current_step = pred_step;
    }

    return path_head;
}

void free_path(pnode *head)
{
    if (!head)
        return;

    free_path(head->next);
    free(head);
}

void print_path(pnode *head)
{
    if (head == NULL)
    {
        printf("No path\n");
        return;
    }

    pnode *current = head;
    while (current != NULL)
    {
        printf("%d", current->label);
        if (current->next != NULL)
        {
            printf(" ");
        }

        current = current->next;
    }
    printf("\n");
}