#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define INF 1000000000
 
struct Edge { int u, v, w; };
 
void dijkstra(int n, int *g, int src, int dist[]) {
    int *done = calloc(n, sizeof(int));
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[src] = 0;
    for (int c = 0; c < n; c++) {
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!done[v] && (u == -1 || dist[v] < dist[u])) u = v;
        if (dist[u] == INF) break;
        done[u] = 1;
        for (int v = 0; v < n; v++)
            if (g[u * n + v] && dist[u] + g[u * n + v] < dist[v])
                dist[v] = dist[u] + g[u * n + v];
    }
    free(done);
}
 
void bellman_ford(int n, int m, struct Edge e[], int src, int dist[]) {
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[src] = 0;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < m; j++)
            if (dist[e[j].u] != INF && dist[e[j].u] + e[j].w < dist[e[j].v])
                dist[e[j].v] = dist[e[j].u] + e[j].w;
    }
}
 
int main() {
    int V[] = {100, 500, 1000, 2000}, E[] = {500, 5000, 20000, 40000};
    printf("%6s %8s %14s %18s %6s\n", "V", "E", "Dijkstra (s)", "Bellman-Ford (s)", "Same");
    for (int t = 0; t < 4; t++) {
        int n = V[t], m = E[t];
        int *g = calloc(n * n, sizeof(int));
        struct Edge *e = malloc(m * sizeof(struct Edge));
        int cnt = 0;
        while (cnt < m) {                                  /* random graph, no duplicate edges */
            int u = rand() % n, v = rand() % n, w = rand() % 20 + 1;
            if (u == v || g[u * n + v]) continue;
            g[u * n + v] = w;
            e[cnt].u = u; e[cnt].v = v; e[cnt].w = w; cnt++;
        }
        int *d1 = malloc(n * sizeof(int)), *d2 = malloc(n * sizeof(int));
 
        clock_t s = clock();
        dijkstra(n, g, 0, d1);
        double t1 = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock();
        bellman_ford(n, m, e, 0, d2);
        double t2 = (double)(clock() - s) / CLOCKS_PER_SEC;
 
        int same = 1;
        for (int i = 0; i < n; i++) if (d1[i] != d2[i]) same = 0;
        printf("%6d %8d %14.6f %18.6f %6s\n", n, m, t1, t2, same ? "Yes" : "No");
        free(g); free(e); free(d1); free(d2);
    }
    return 0;
}
