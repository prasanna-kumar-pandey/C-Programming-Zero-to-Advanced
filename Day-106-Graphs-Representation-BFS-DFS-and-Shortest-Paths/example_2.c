/* Day 106 · Graphs: Representation, BFS, DFS and Shortest Paths
 * Adjacency lists, cycle detection and topological order of courses
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
