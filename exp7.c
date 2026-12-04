#include <stdio.h>
#include <limits.h>
#include <time.h>

#define MAX 100
#define INF INT_MAX

struct Edge {
    int src, dest, weight;
};

void bellmanFord(struct Edge edges[], int V, int E, int source) {
    int dist[MAX];

    for (int i = 0; i < V; i++)
        dist[i] = INF;

    dist[source] = 0;

    for (int i = 1; i < V; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;

            if (dist[u] != INF && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;

        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected\n");
            return;
        }
    }

    printf("\nBellman-Ford Distances:\n");
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF)
            printf("%d -> INF\n", i);
        else
            printf("%d -> %d\n", i, dist[i]);
    }
}

int minDistance(int dist[], int visited[], int V) {
    int min = INF, index = -1;

    for (int i = 0; i < V; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            index = i;
        }
    }

    return index;
}

void dijkstra(int graph[MAX][MAX], int V, int source) {
    int dist[MAX], visited[MAX];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[source] = 0;

    for (int i = 0; i < V - 1; i++) {
        int u = minDistance(dist, visited, V);

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != 0 &&
                dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\nDijkstra Distances:\n");
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF)
            printf("%d -> INF\n", i);
        else
            printf("%d -> %d\n", i, dist[i]);
    }
}

int main() {
    int V, E, source;
    struct Edge edges[MAX];
    int graph[MAX][MAX] = {0};
    clock_t start, end;
    double bellmanTime, dijkstraTime;

    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    printf("Enter source destination weight:\n");

    for (int i = 0; i < E; i++) {
        scanf("%d %d %d",
              &edges[i].src,
              &edges[i].dest,
              &edges[i].weight);

        graph[edges[i].src][edges[i].dest] = edges[i].weight;
    }

    printf("Enter source vertex: ");
    scanf("%d", &source);

    start = clock();
    bellmanFord(edges, V, E, source);
    end = clock();

    bellmanTime = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    dijkstra(graph, V, source);
    end = clock();

    dijkstraTime = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nBellman-Ford Time: %f seconds\n", bellmanTime);
    printf("Dijkstra Time: %f seconds\n", dijkstraTime);

    return 0;
}