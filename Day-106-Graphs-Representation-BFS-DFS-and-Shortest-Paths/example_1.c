/* Day 106 · Graphs: Representation, BFS, DFS and Shortest Paths
 * Adjacency matrix with BFS and DFS
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

#define V 7

int adj[V][V];

void add_edge(int u, int v) { adj[u][v] = adj[v][u] = 1; }

void bfs(int start)
{
    int visited[V] = {0}, dist[V], queue[V], head = 0, tail = 0;
    visited[start] = 1;
    dist[start] = 0;
    queue[tail++] = start;
    printf("BFS from %d:", start);
    while (head < tail) {
        int u = queue[head++];
        printf(" %d(d=%d)", u, dist[u]);
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] + 1;
                queue[tail++] = v;
            }
    }
    printf("\n");
}

void dfs(int u, int *visited)
{
    visited[u] = 1;
    printf(" %d", u);
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !visited[v]) dfs(v, visited);
}

int main(void)
{
    add_edge(0, 1); add_edge(0, 2); add_edge(1, 3); add_edge(2, 3);
    add_edge(3, 4); add_edge(5, 6);                 /* 5-6 is a separate component */
    bfs(0);

    int visited[V] = {0}, components = 0;
    for (int s = 0; s < V; s++)
        if (!visited[s]) {
            printf("component %d (DFS):", ++components);
            dfs(s, visited);
            printf("\n");
        }
    return 0;
}
