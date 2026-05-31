// TSP Held-Karp Algorithm in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
typedef long long ll;
ll INFLL = LLONG_MAX / 4;
ll minll(ll a, ll b)
{
    return a < b ? a : b;
}
void generate_complete_graph(int n, int **g, int maxW)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            g[i][j] = (i == j) ? 0 : (rand() % maxW + 1);
}
int tsp_held_karp(int n, int **graph, ll *best_cost_out)
{
    int N = 1 << n;
    ll **dp = (ll **)malloc(N * sizeof(ll *));
    for (int i = 0; i < N; i++)
    {
        dp[i] = (ll *)malloc(n * sizeof(ll));
        for (int j = 0; j < n; j++)
            dp[i][j] = INFLL;
    }
    dp[1][0] = 0; // Start at node 0
    for (int mask = 1; mask < N; mask++)
    {
        for (int u = 0; u < n; u++)
        {
            if (!(mask & (1 << u)))
                continue;
            if (dp[mask][u] == INFLL)
                continue;
            for (int v = 0; v < n; v++)
            {
                if (mask & (1 << v))
                    continue;
                int nextMask = mask | (1 << v);
                if (dp[nextMask][v] > dp[mask][u] + graph[u][v])
                {
                    dp[nextMask][v] = dp[mask][u] + graph[u][v];
                }
            }
        }
    }
    ll best = INFLL;
    for (int u = 1; u < n; u++)
    {
        if (dp[N - 1][u] + graph[u][0] < best)
        {
            best = dp[N - 1][u] + graph[u][0];
        }
    }
    *best_cost_out = best;
    for (int i = 0; i < N; i++)
        free(dp[i]);
    free(dp);
    return 0;
}
int main()
{
    srand((unsigned)time(NULL));
    int sizes[] = {4, 8, 12, 16, 20};
    int m = sizeof(sizes) / sizeof(sizes[0]);
    printf("TSP Held-Karp Results (Exact)\n");
    printf("n\tTime(seconds)\tBest Cost\n");
    for (int i = 0; i < m; i++)
    {
        int n = sizes[i];
        int **graph = (int **)malloc(n * sizeof(int *));
        for (int j = 0; j < n; j++)
        {
            graph[j] = (int *)malloc(n * sizeof(int));
        }
        generate_complete_graph(n, graph, 100);
        ll best_cost = 0;
        clock_t start = clock();
        tsp_held_karp(n, graph, &best_cost);
        clock_t end = clock();
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("%d\t%.6f\t%lld\n", n, time_taken, best_cost);
        for (int j = 0; j < n; j++)
            free(graph[j]);
        free(graph);
    }
    return 0;
}
