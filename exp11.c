#include <stdio.h>

#define MAX 100

int n, capacity;
int weight[MAX], profit[MAX];
int bestBT = 0, bestBB = 0;

void backtrack(int i, int w, int p) {
    if (w <= capacity && p > bestBT)
        bestBT = p;

    if (i == n)
        return;

    if (w + weight[i] <= capacity)
        backtrack(i + 1, w + weight[i], p + profit[i]);

    backtrack(i + 1, w, p);
}

typedef struct {
    int level;
    int profit;
    int weight;
    float bound;
} Node;

float bound(Node u) {
    if (u.weight >= capacity)
        return 0;

    float result = u.profit;
    int totalWeight = u.weight;
    int j = u.level + 1;

    while (j < n && totalWeight + weight[j] <= capacity) {
        totalWeight += weight[j];
        result += profit[j];
        j++;
    }

    if (j < n)
        result += (capacity - totalWeight) *
                  ((float)profit[j] / weight[j]);

    return result;
}

void branchAndBound() {
    Node queue[10000];
    int front = 0, rear = 0;

    Node u, v;
    u.level = -1;
    u.profit = 0;
    u.weight = 0;
    u.bound = bound(u);

    queue[rear++] = u;

    while (front < rear) {
        u = queue[front++];

        if (u.level == n - 1)
            continue;

        v.level = u.level + 1;
        v.weight = u.weight + weight[v.level];
        v.profit = u.profit + profit[v.level];

        if (v.weight <= capacity && v.profit > bestBB)
            bestBB = v.profit;

        v.bound = bound(v);

        if (v.bound > bestBB)
            queue[rear++] = v;

        v.weight = u.weight;
        v.profit = u.profit;
        v.bound = bound(v);

        if (v.bound > bestBB)
            queue[rear++] = v;
    }
}

int dynamicProgramming() {
    int dp[MAX + 1][MAX + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (weight[i - 1] <= w) {
                int a = profit[i - 1] +
                        dp[i - 1][w - weight[i - 1]];
                int b = dp[i - 1][w];
                dp[i][w] = a > b ? a : b;
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][capacity];
}

int main() {
    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter capacity: ");
    scanf("%d", &capacity);

    printf("Enter weights:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &weight[i]);

    printf("Enter profits:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &profit[i]);

    backtrack(0, 0, 0);
    branchAndBound();

    printf("Backtracking: %d\n", bestBT);
    printf("Branch and Bound: %d\n", bestBB);
    printf("Dynamic Programming: %d\n", dynamicProgramming());

    return 0;
}