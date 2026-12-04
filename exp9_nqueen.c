#include <stdio.h>
#include <stdlib.h>

int board[20], n, count = 0;

int safe(int row, int col) {
    int i;

    for(i = 0; i < row; i++) {
        if(board[i] == col ||
           abs(board[i]-col) == abs(i-row))
            return 0;
    }

    return 1;
}

void solve(int row) {
    int col, i, j;

    if(row == n) {
        count++;
        printf("\nSolution %d:\n", count);

        for(i = 0; i < n; i++) {
            for(j = 0; j < n; j++)
                printf("%c ", board[i] == j ? 'Q' : '.');
            printf("\n");
        }
        return;
    }

    for(col = 0; col < n; col++) {
        if(safe(row, col)) {
            board[row] = col;
            solve(row+1);
        }
    }
}

int main() {
    printf("Enter number of queens: ");
    scanf("%d", &n);

    if(n < 1 || n > 20) {
        printf("Invalid size.\n");
        return 0;
    }

    solve(0);

    if(count == 0)
        printf("No solution exists.\n");
    else
        printf("\nTotal solutions = %d\n", count);

    return 0;
}