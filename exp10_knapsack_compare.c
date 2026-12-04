#include <stdio.h>

int n, W, wt[20], val[20];
int best = 0, dp[21][1001];

void backtrack(int i, int weight, int profit) {
    if(i == n) {
        if(profit > best)
            best = profit;
        return;
    }

    backtrack(i+1, weight, profit);

    if(weight + wt[i] <= W)
        backtrack(i+1, weight+wt[i], profit+val[i]);
}

int bound(int i, int weight, int profit) {
    int j, b = profit, remaining = W-weight;

    for(j = i; j < n; j++) {
        if(wt[j] <= remaining) {
            remaining -= wt[j];
            b += val[j];
        } else {
            b += val[j] * remaining / wt[j];
            break;
        }
    }

    return b;
}

void branchBound(int i, int weight, int profit) {
    if(weight > W)
        return;

    if(profit > best)
        best = profit;

    if(i == n || bound(i, weight, profit) <= best)
        return;

    branchBound(i+1, weight+wt[i], profit+val[i]);
    branchBound(i+1, weight, profit);
}

int main() {
    int i, j, dpBest;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each item:\n");

    for(i = 0; i < n; i++)
        scanf("%d%d", &wt[i], &val[i]);

    printf("Enter capacity: ");
    scanf("%d", &W);

    backtrack(0, 0, 0);
    printf("\nBacktracking Profit = %d\n", best);

    best = 0;
    branchBound(0, 0, 0);
    printf("Branch and Bound Profit = %d\n", best);

    for(i = 0; i <= n; i++) {
        for(j = 0; j <= W; j++) {
            if(i == 0 || j == 0)
                dp[i][j] = 0;
            else if(wt[i-1] <= j) {
                int a = val[i-1] + dp[i-1][j-wt[i-1]];
                int b = dp[i-1][j];
                dp[i][j] = a > b ? a : b;
            } else
                dp[i][j] = dp[i-1][j];
        }
    }

    dpBest = dp[n][W];

    printf("Dynamic Programming Profit = %d\n", dpBest);

    return 0;
}