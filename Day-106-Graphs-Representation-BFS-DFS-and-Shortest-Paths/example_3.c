/* Day 106 · Graphs: Representation, BFS, DFS and Shortest Paths
 * Dijkstra's shortest path in a distribution network
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <limits.h>

#define V 6

int main(void)
{
    const char *bus[V] = {"Grid S/S", "Bus A", "Bus B", "Bus C", "Bus D", "Campus"};
    /* cable lengths in hundreds of metres (0 = no direct cable) */
    int w[V][V] = {
        {0, 4, 2, 0, 0, 0},
        {4, 0, 1, 5, 0, 0},
        {2, 1, 0, 8, 10, 0},
        {0, 5, 8, 0, 2, 6},
        {0, 0, 10, 2, 0, 3},
        {0, 0, 0, 6, 3, 0},
    };
    int dist[V], prev[V], done[V] = {0};
    for (int i = 0; i < V; i++) { dist[i] = INT_MAX; prev[i] = -1; }
    dist[0] = 0;

    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++)                       /* closest vertex not yet finished */
            if (!done[i] && dist[i] != INT_MAX && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1) break;
        done[u] = 1;
        for (int v = 0; v < V; v++)                       /* relax the edges of u */
            if (w[u][v] && !done[v] && dist[u] + w[u][v] < dist[v]) {
                dist[v] = dist[u] + w[u][v];
                prev[v] = u;
            }
    }

    for (int t = 1; t < V; t++) {
        int path[V], len = 0;
        for (int v = t; v != -1; v = prev[v]) path[len++] = v;
        printf("%-7s distance %2d:", bus[t], dist[t]);
        for (int i = len - 1; i >= 0; i--) printf(" %s%s", bus[path[i]], i ? " ->" : "");
        printf("\n");
    }
    return 0;
}
