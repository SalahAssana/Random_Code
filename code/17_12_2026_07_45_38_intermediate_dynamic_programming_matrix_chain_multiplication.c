#include <stdio.h>
#include <stdlib.h>

// Function to find the minimum number of scalar multiplications needed
int minScalarMultiplications(int n, int* m) {
    // Create a table to store results of subproblems
    int** dp = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        dp[i] = (int*)malloc((n + 1) * sizeof(int));
    }

    // Fill the table in bottom-up manner
    for (int length = 2; length <= n; length++) {
        int minCost = m[0];
        for (int i = 1; i < length; i++) {
            dp[length][i] = INT_MAX;
            for (int j = 1; j <= i; j++) {
                int cost = m[j - 1] * m[i] * m[length];
                if (j == 1) {
                    cost += dp[i][0];
                } else {
                    cost += dp[i][j - 1];
                }
                if (cost < dp[length][i]) {
                    dp[length][i] = cost;
                }
            }
        }
    }

    // Return the minimum number of scalar multiplications needed
    int minCost = INT_MAX;
    for (int i = 1; i <= n; i++) {
        if (minCost > dp[n][i]) {
            minCost = dp[n][i];
        }
    }
    free(*dp);
    free(dp);

    return minCost;
}

// Function to print the order of matrix multiplications
void printOrder(int* p, int n) {
    for (int i = 1; i < n; i++) {
        printf("%d * %d * ", p[i - 1], p[i]);
    }
    printf("= \n");
}

// Main function to solve the matrix chain multiplication problem
int main() {
    // Input number of matrices and their dimensions
    int n;
    printf("Enter the number of matrices: ");
    scanf("%d", &n);
    int* m = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        printf("Enter the dimension of matrix %d: ", i + 1);
        scanf("%d", &m[i]);
    }

    // Find the minimum number of scalar multiplications needed
    int minCost = minScalarMultiplications(n, m);

    // Print the order of matrix multiplications
    int* p = (int*)malloc((n - 1) * sizeof(int));
    for (int i = 2; i <= n; i++) {
        if (m[i - 2] < m[0]) {
            p[i - 2] = 1;
        } else {
            p[i - 2] = 0;
        }
    }

    // Print the order of matrix multiplications
    printOrder(p, n);

    free(m);
    free(p);

    return 0;
}