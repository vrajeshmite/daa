//  quick sort algorithm in c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

    int partition(int arr[], int low, int high)
{
    int pivot = arr[low];
    int i = low + 1;
    int j = high;
    int temp;

    while (1)
    {
        while (arr[i] <= pivot && i <= high)
            i++;

        while (arr[j] > pivot)
            j--;

        if (i < j)
        {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        else
        {
            temp = arr[low];
            arr[low] = arr[j];
            arr[j] = temp;
            return j;
        }
    }
}

void QuickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int j = partition(arr, low, high);
        QuickSort(arr, low, j - 1);
        QuickSort(arr, j + 1, high);
    }
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d\t", arr[i]);
}

int main()
{
    int n;
    clock_t start, end;
    double Total_Time;

    printf("Enter the size of array:\n");
    scanf("%d", &n);
    int arr[n];

    srand(time(0));

    printf("\n Original Array:\n");

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000;

    printArray(arr, n);
    start = clock();
    QuickSort(arr, 0, n - 1);
    end = clock();
    Total_Time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\n\nSorted Array:\n");
    printArray(arr, n);
    printf("\n Cpu time taken = %f seconds", Total_Time);

    return 0;
}
