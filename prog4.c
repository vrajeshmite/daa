// fractional knapsack problem in c
#include <stdio.h>

void knapsack(int n, float weight[], float profit[], float capacity)
{
    float x[20], tp = 0;
    int i, j;
    float M;

    M = capacity; // 20

    // Initialize result vector
    for (i = 0; i < n; i++)
        x[i] = 0.0;

    // Greedy selection
    for (i = 0; i < n; i++)
    {
        if (weight[i] > M)
            break;
        else
        {
            x[i] = 1.0;
            tp = tp + profit[i];
            M = M - weight[i];
        }
    }

    // Take fraction if needed
    if (i < n)
    {
        x[i] = M / weight[i];
        tp = tp + (x[i] * profit[i]);
    }

    // Output
    printf("\nThe result vector is:\n");
    for (i = 0; i < n; i++)
        printf("%f\t", x[i]);

    printf("\nMaximum profit is: %f\n", tp);
}

int main()
{
    float weight[20], profit[20], capacity;
    int num, i, j;
    float ratio[20], temp;

    printf("\nEnter the no. of objects: ");
    scanf("%d", &num);

    printf("\nEnter the wts and profits of each object:\n");
    for (i = 0; i < num; i++)
    {
        scanf("%f %f", &weight[i], &profit[i]);
    }

    printf("\nEnter the capacity of knapsack: ");
    scanf("%f", &capacity);

    // Calculate ratio
    for (i = 0; i < num; i++)
    {
        ratio[i] = profit[i] / weight[i];
    }

    // Sort based on ratio (descending)
    for (i = 0; i < num; i++)
    {
        for (j = i + 1; j < num; j++)
        {
            if (ratio[i] < ratio[j])
            {

                temp = ratio[i];
                ratio[i] = ratio[j];
                ratio[j] = temp;

                temp = weight[i];
                weight[i] = weight[j];
                weight[j] = temp;

                temp = profit[i];
                profit[i] = profit[j];
                profit[j] = temp;
            }
        }
    }

    // Call knapsack function
    knapsack(num, weight, profit, capacity);

    return 0;
}
