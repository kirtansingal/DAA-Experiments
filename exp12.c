#include <stdio.h>

#define MAX 100

int n, W;
int wt[MAX], val[MAX];
int maxBT = 0, maxBB = 0;

void bt(int i, int weight, int value) {
    if (weight > W)
        return;

    if (value > maxBT)
        maxBT = value;

    if (i == n)
        return;

    bt(i + 1, weight + wt[i], value + val[i]);
    bt(i + 1, weight, value);
}

typedef struct {
    int level;
    int weight;
    int value;
    float bound;
} Node;

float getBound(Node u) {
    if (u.weight >= W)
        return 0;

    float result = u.value;
    int total = u.weight;
    int j = u.level + 1;

    while (j < n && total + wt[j] <= W) {
        total += wt[j];
        result += val[j];
        j++;
    }

    if (j < n)
        result += (W - total) * ((float)val[j] / wt[j]);

    return result;
}

void bb() {
    Node q[10000];
    int front = 0, rear = 0;

    Node u, v;

    u.level = -1;
    u.weight = 0;
    u.value = 0;
    u.bound = getBound(u);

    q[rear++] = u;

    while (front < rear) {
        u = q[front++];

        if (u.level == n - 1)
            continue;

        v.level = u.level + 1;
        v.weight = u.weight + wt[v.level];
        v.value = u.value + val[v.level];

        if (v.weight <= W && v.value > maxBB)
            maxBB = v.value;

        v.bound = getBound(v);

        if (v.bound > maxBB)
            q[rear++] = v;

        v.weight = u.weight;
        v.value = u.value;
        v.bound = getBound(v);

        if (v.bound > maxBB)
            q[rear++] = v;
    }
}

int dp() {
    int table[MAX + 1][MAX + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                table[i][w] = 0;
            else if (wt[i - 1] <= w) {
                int x = val[i - 1] +
                        table[i - 1][w - wt[i - 1]];
                int y = table[i - 1][w];

                table[i][w] = x > y ? x : y;
            } else {
                table[i][w] = table[i - 1][w];
            }
        }
    }

    return table[n][W];
}

int main() {
    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    printf("Enter weights:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &wt[i]);

    printf("Enter values:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &val[i]);

    bt(0, 0, 0);
    bb();

    printf("\nBacktracking Result = %d\n", maxBT);
    printf("Branch and Bound Result = %d\n", maxBB);
    printf("Dynamic Programming Result = %d\n", dp());

    return 0;
}