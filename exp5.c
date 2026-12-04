#include <stdio.h>
#include <limits.h>

int m[20][20], s[20][20];

void printParenthesis(int i, int j) {
    if (i == j) {
        printf("A%d", i);
        return;
    }

    printf("(");
    printParenthesis(i, s[i][j]);
    printParenthesis(s[i][j] + 1, j);
    printf(")");
}

int matrixChain(int p[], int n) {
    int i, j, k, len, cost;

    for (i = 1; i < n; i++)
        m[i][i] = 0;

    for (len = 2; len < n; len++) {
        for (i = 1; i < n - len + 1; i++) {
            j = i + len - 1;
            m[i][j] = INT_MAX;

            for (k = i; k < j; k++) {
                cost = m[i][k] + m[k + 1][j]
                       + p[i - 1] * p[k] * p[j];

                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    return m[1][n - 1];
}

int main() {
    int n, i;
    int p[20];

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter dimensions array:\n");
    for (i = 0; i <= n; i++)
        scanf("%d", &p[i]);

    int minimum = matrixChain(p, n + 1);

    printf("\nOptimal Parenthesization: ");
    printParenthesis(1, n);

    printf("\nMinimum Scalar Multiplications: %d\n", minimum);

    if (n == 3) {
        int cost1 = p[0] * p[1] * p[2]
                  + p[0] * p[2] * p[3];

        int cost2 = p[1] * p[2] * p[3]
                  + p[0] * p[1] * p[3];

        printf("\n(A1A2)A3 Multiplications: %d", cost1);
        printf("\nA1(A2A3) Multiplications: %d\n", cost2);
    }

    return 0;
}