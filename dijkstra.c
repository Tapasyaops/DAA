#include <stdio.h>
#define V 6
#define INF 9999
 
int min_vertex(int dist[], int done[]) {
    int min = INF, idx = -1;
    for (int v = 0; v < V; v++)
        if (!done[v] && dist[v] <= min) { min = dist[v]; idx = v; }
    return idx;
}
 
void dijkstra(int g[V][V], int src) {
    int dist[V], done[V] = {0};
    for (int i = 0; i < V; i++) dist[i] = INF;
    dist[src] = 0;
    for (int count = 0; count < V - 1; count++) {
        int u = min_vertex(dist, done);
        done[u] = 1;
        for (int v = 0; v < V; v++)
            if (!done[v] && g[u][v] && dist[u] + g[u][v] < dist[v])
                dist[v] = dist[u] + g[u][v];
    }
    printf("Vertex   Distance from source %c\n", 'A' + src);
    for (int i = 0; i < V; i++)
        printf("  %c         %d\n", 'A' + i, dist[i]);
}
 
int main() {
    int graph[V][V] = {
        {0, 4, 2, 0, 0, 0},     /* A */
        {0, 0, 5, 10, 0, 0},    /* B */
        {0, 0, 0, 0, 3, 0},     /* C */
        {0, 0, 0, 0, 0, 11},    /* D */
        {0, 0, 0, 4, 0, 0},     /* E */
        {0, 0, 0, 0, 0, 0}      /* F */
    };
    dijkstra(graph, 0);
    return 0;
}
