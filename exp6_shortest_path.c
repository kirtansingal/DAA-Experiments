#include <stdio.h>
#define INF 999999

int main() {
    int n, g[20][20], d1[20], d2[20];
    int visited[20] = {0};
    int i, j, k, src, min, u, v, w;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 for no edge):\n");

    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &g[i][j]);
            if(i != j && g[i][j] == 0)
                g[i][j] = INF;
        }
    }

    printf("Enter source vertex (0 to %d): ", n-1);
    scanf("%d", &src);

    for(i = 0; i < n; i++)
        d1[i] = d2[i] = INF;

    d1[src] = d2[src] = 0;

    for(i = 0; i < n-1; i++) {
        min = INF;
        u = -1;

        for(j = 0; j < n; j++) {
            if(!visited[j] && d1[j] < min) {
                min = d1[j];
                u = j;
            }
        }

        if(u == -1) break;

        visited[u] = 1;

        for(v = 0; v < n; v++) {
            if(g[u][v] != INF && d1[u] + g[u][v] < d1[v])
                d1[v] = d1[u] + g[u][v];
        }
    }

    for(k = 0; k < n-1; k++) {
        for(u = 0; u < n; u++) {
            for(v = 0; v < n; v++) {
                if(g[u][v] != INF && d2[u] != INF &&
                   d2[u] + g[u][v] < d2[v])
                    d2[v] = d2[u] + g[u][v];
            }
        }
    }

    for(u = 0; u < n; u++) {
        for(v = 0; v < n; v++) {
            if(g[u][v] != INF && d2[u] != INF &&
               d2[u] + g[u][v] < d2[v]) {
                printf("Negative weight cycle detected.\n");
                return 0;
            }
        }
    }

    printf("\nVertex\tDijkstra\tBellman-Ford\n");

    for(i = 0; i < n; i++) {
        printf("%d\t", i);

        if(d1[i] == INF) printf("INF\t\t");
        else printf("%d\t\t", d1[i]);

        if(d2[i] == INF) printf("INF\n");
        else printf("%d\n", d2[i]);
    }

    return 0;
}