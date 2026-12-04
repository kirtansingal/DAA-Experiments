#include <stdio.h>

int main() {
    int n, w[100], p[100], dp[101][1001];
    int i, j, capacity, totalWeight = 0;
    float ratio[100], temp;
    int profit[100], weight[100], greedy = 0;

    printf("Enter number of items: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter weight and profit: ");
        scanf("%d%d", &w[i], &p[i]);
        ratio[i] = (float)p[i] / w[i];
        profit[i] = p[i];
        weight[i] = w[i];
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(ratio[i] < ratio[j]) {
                temp = ratio[i]; ratio[i] = ratio[j]; ratio[j] = temp;
                j = weight[i]; weight[i] = weight[j]; weight[j] = j;
                j = profit[i]; profit[i] = profit[j]; profit[j] = j;
            }
        }
    }

    for(i = 0; i < n; i++) {
        if(totalWeight + weight[i] <= capacity) {
            totalWeight += weight[i];
            greedy += profit[i];
        }
    }

    for(i = 0; i <= n; i++) {
        for(j = 0; j <= capacity; j++) {
            if(i == 0 || j == 0)
                dp[i][j] = 0;
            else if(w[i-1] <= j) {
                int a = p[i-1] + dp[i-1][j-w[i-1]];
                int b = dp[i-1][j];
                dp[i][j] = a > b ? a : b;
            } else
                dp[i][j] = dp[i-1][j];
        }
    }

    printf("\nGreedy Profit = %d\n", greedy);
    printf("DP Maximum Profit = %d\n", dp[n][capacity]);

    return 0;
}