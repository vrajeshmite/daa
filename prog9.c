// 0-1 Knapsack problem using Dynamic Programming in C
#include <stdio.h>

int max(int a, int b)
{
    if (a > b)
        return a;
    else
        return b;
}

int main()
{
    int i, j, n, m;
    int p[10], w[10];
    int dp[10][10];

    printf("Enter the number of objects: ");
    scanf("%d", &n);

    printf("Enter the knapsack capacity: ");
    scanf("%d", &m);

    printf("Enter profit and weight:\n");

    for (i = 1; i <= n; i++)
    {
        scanf("%d%d", &p[i], &w[i]);
    }

    // Initialize first row and column
    for (i = 0; i <= n; i++)
        dp[i][0] = 0;

    for (j = 0; j <= m; j++)
        dp[0][j] = 0;

    // Dynamic Programming Table
    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= m; j++)
        {
            if (w[i] <= j)
            {
                dp[i][j] = max(dp[i - 1][j],
                    p[i] + dp[i - 1][j - w[i]]);
            }
            else
            {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }

    printf("\nMaximum Profit = %d", dp[n][m]);

    return 0;
}
