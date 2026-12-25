# Day 106 · Graphs: Representation, BFS, DFS and Shortest Paths

_Data Structures in C_

## Graphs
A **graph** is a set of **vertices** (nodes) connected by **edges**. Edges can be **directed** (one-way) or undirected, and **weighted** (distance, cost, impedance) or not.
Examples: road maps, power grid buses and lines, computer networks, social networks, course prerequisites.

## Representation
| | Adjacency matrix `adj[V][V]` | Adjacency list (array of linked lists) |
|---|---|---|
| Memory | O(V²) | O(V + E) |
| Is there an edge u–v? | O(1) | O(degree) |
| Visit all neighbours | O(V) | O(degree) |
| Best for | dense, small graphs | sparse, large graphs |

## Traversals
- **BFS** (breadth-first, uses a **queue**): visits by distance; gives **shortest paths in unweighted graphs**.
- **DFS** (depth-first, uses **recursion/stack**): goes deep first; used for connectivity, cycle detection, topological sort, mazes.
Both are O(V + E) with adjacency lists.

## Shortest paths with weights
**Dijkstra's algorithm** (non-negative weights): repeatedly pick the unvisited vertex with the smallest known distance and relax its edges. O(V²) with arrays, O((V + E) log V) with a heap.

Other famous algorithms: Bellman-Ford (negative weights), Floyd-Warshall (all pairs), Prim and Kruskal (minimum spanning tree), topological sort.

## Examples

### Example 1: Adjacency matrix with BFS and DFS  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Adjacency lists, cycle detection and topological order of courses  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

#define N 6

typedef struct Edge { int to; struct Edge *next; } Edge;
Edge *adj[N];
const char *course[N] = {"Maths-I", "Physics", "Circuits", "Machines", "Power Systems", "Microgrids"};

void add_edge(int from, int to)          /* directed: 'from' must be taken before 'to' */
{
    Edge *e = malloc(sizeof *e);
    if (!e) exit(1);
    e->to = to;
    e->next = adj[from];
    adj[from] = e;
}

int state[N];            /* 0 = new, 1 = on the current DFS path, 2 = finished */
int order[N], pos = N;

int dfs(int u)           /* returns 1 if a cycle is found */
{
    state[u] = 1;
    for (Edge *e = adj[u]; e; e = e->next) {
        if (state[e->to] == 1) return 1;                 /* back edge: cycle */
        if (state[e->to] == 0 && dfs(e->to)) return 1;
    }
    state[u] = 2;
    order[--pos] = u;                                    /* finished: put in front */
    return 0;
}

int main(void)
{
    add_edge(0, 2); add_edge(1, 2); add_edge(2, 3); add_edge(2, 4);
    add_edge(3, 5); add_edge(4, 5);

    int cycle = 0;
    for (int u = 0; u < N && !cycle; u++)
        if (state[u] == 0) cycle = dfs(u);

    if (cycle) printf("prerequisites contain a cycle!\n");
    else {
        printf("a valid order to take the courses:\n");
        for (int i = 0; i < N; i++) printf("  %d. %s\n", i + 1, course[order[i]]);
    }
    for (int u = 0; u < N; u++)
        for (Edge *e = adj[u]; e; ) { Edge *n = e->next; free(e); e = n; }
    return 0;
}
```

### Example 3: Dijkstra's shortest path in a distribution network  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Find the shortest path (number of hops) between two vertices with BFS and print it.
2. Detect a cycle in an undirected graph.
3. Solve a maze stored as a 2D grid with BFS.
4. Find a minimum spanning tree with Prim's algorithm (connecting buses with the least cable).
5. Count the islands of 1s in a binary matrix with DFS.

---

[⬅ Day 105](../Day-105-Hash-Tables/README.md) · [🏠 Home](../README.md) · [Day 107 ➡](../Day-107-Tricky-C-Output-Questions-Explained/README.md)
