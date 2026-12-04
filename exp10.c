#include <stdio.h>
#include <stdlib.h>

int board[20][20];
int n;

int isSafe(int row, int col) {
    int i, j;

    for (i = 0; i < col; i++)
        if (board[row][i])
            return 0;

    for (i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return 0;

    for (i = row, j = col; i < n && j >= 0; i++, j--)
        if (board[i][j])
            return 0;

    return 1;
}

int solveNQueens(int col) {
    if (col >= n)
        return 1;

    for (int i = 0; i < n; i++) {
        if (isSafe(i, col)) {
            board[i][col] = 1;

            if (solveNQueens(col + 1))
                return 1;

            board[i][col] = 0;
        }
    }

    return 0;
}

void printBoard() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j])
                printf("Q ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

int main() {
    printf("Enter number of queens: ");
    scanf("%d", &n);

    if (n < 1 || n > 20) {
        printf("Invalid value of N\n");
        return 0;
    }

    if (solveNQueens(0)) {
        printf("\nSolution:\n");
        printBoard();
    } else {
        printf("No solution exists\n");
    }

    return 0;
}