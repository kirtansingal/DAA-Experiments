#include <stdio.h>

int a[100], x[100], n, target;

void subset(int index, int sum) {
    int i;

    if(sum == target) {
        printf("{ ");
        for(i = 0; i < index; i++)
            if(x[i])
                printf("%d ", a[i]);
        printf("}\n");
        return;
    }

    if(index == n || sum > target)
        return;

    x[index] = 1;
    subset(index+1, sum+a[index]);

    x[index] = 0;
    subset(index+1, sum);
}

int main() {
    int i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements in ascending order: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter target sum: ");
    scanf("%d", &target);

    printf("Subsets are:\n");
    subset(0, 0);

    return 0;
}