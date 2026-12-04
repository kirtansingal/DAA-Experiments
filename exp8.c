#include <stdio.h>
#include <time.h>

#define MAX 100

typedef struct {
    int weight;
    int profit;
    float ratio;
} Item;

void sortItems(Item items[], int n) {
    Item temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (items[j].ratio < items[j + 1].ratio) {
                temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

int greedyKnapsack(Item items[], int n, int capacity) {
    int totalProfit = 0;
    int totalWeight = 0;

    sortItems(items, n);

    for (int i = 0; i < n; i++) {
        if (totalWeight + items[i].weight <= capacity) {
            totalWeight += items[i].weight;
            totalProfit += items[i].profit;
        }
    }

    return totalProfit;
}

int max(int a, int b) {
    return a > b ? a : b;
}

int dynamicKnapsack(Item items[], int n, int capacity) {
    int dp[MAX + 1][MAX + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (items[i - 1].weight <= w)
                dp[i][w] = max(
                    items[i - 1].profit +
                    dp[i - 1][w - items[i - 1].weight],
                    dp[i - 1][w]
                );
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    return dp[n][capacity];
}

int main() {
    int n, capacity;
    Item items[MAX], copy[MAX];
    clock_t start, end;
    double greedyTime, dpTime;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each item:\n");

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &items[i].weight, &items[i].profit);
        items[i].ratio = (float)items[i].profit / items[i].weight;
        copy[i] = items[i];
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    start = clock();
    int greedyProfit = greedyKnapsack(items, n, capacity);
    end = clock();

    greedyTime = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    int dpProfit = dynamicKnapsack(copy, n, capacity);
    end = clock();

    dpTime = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nGreedy Profit: %d\n", greedyProfit);
    printf("Dynamic Programming Profit: %d\n", dpProfit);

    printf("\nGreedy Time: %f seconds\n", greedyTime);
    printf("Dynamic Programming Time: %f seconds\n", dpTime);

    return 0;
}