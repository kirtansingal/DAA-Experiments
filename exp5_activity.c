#include <stdio.h>

int main() {
    int n, s[100], f[100], i, j, temp;
    int selected[100], count = 0;

    printf("Enter number of activities: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter start and finish time: ");
        scanf("%d%d", &s[i], &f[i]);
    }

    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(f[i] > f[j]) {
                temp = f[i]; f[i] = f[j]; f[j] = temp;
                temp = s[i]; s[i] = s[j]; s[j] = temp;
            }
        }
    }

    selected[count++] = 0;
    int last = 0;

    for(i = 1; i < n; i++) {
        if(s[i] >= f[last]) {
            selected[count++] = i;
            last = i;
        }
    }

    printf("\nSelected activities:\n");
    for(i = 0; i < count; i++) {
        j = selected[i];
        printf("Activity %d: (%d, %d)\n", j+1, s[j], f[j]);
    }

    printf("Maximum activities = %d\n", count);

    return 0;
}