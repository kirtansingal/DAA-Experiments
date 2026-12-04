#include <stdio.h>

struct Activity {
    int start;
    int finish;
};

void sortActivities(struct Activity a[], int n) {
    int i, j;
    struct Activity temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (a[j].finish > a[j + 1].finish) {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n, i;

    printf("Enter number of activities: ");
    scanf("%d", &n);

    struct Activity a[n];

    printf("Enter start and finish time of each activity:\n");
    for (i = 0; i < n; i++)
        scanf("%d %d", &a[i].start, &a[i].finish);

    sortActivities(a, n);

    printf("Selected activities:\n");

    printf("(%d, %d)\n", a[0].start, a[0].finish);
    int last = 0;

    for (i = 1; i < n; i++) {
        if (a[i].start >= a[last].finish) {
            printf("(%d, %d)\n", a[i].start, a[i].finish);
            last = i;
        }
    }

    return 0;
}