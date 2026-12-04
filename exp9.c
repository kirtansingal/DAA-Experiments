#include <stdio.h>

#define MAX 100

int set[MAX], subset[MAX];
int n, target, found = 0;

void sumOfSubsets(int index, int currentSum) {
    if (currentSum == target) {
        found = 1;
        printf("{ ");
        for (int i = 0; i < index; i++) {
            if (subset[i])
                printf("%d ", set[i]);
        }
        printf("}\n");
        return;
    }

    if (index == n || currentSum > target)
        return;

    subset[index] = 1;
    sumOfSubsets(index + 1, currentSum + set[index]);

    subset[index] = 0;
    sumOfSubsets(index + 1, currentSum);
}

int main() {
    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &set[i]);

    printf("Enter target sum: ");
    scanf("%d", &target);

    printf("\nSubsets with sum %d:\n", target);

    sumOfSubsets(0, 0);

    if (!found)
        printf("No subset found\n");

    return 0;
}