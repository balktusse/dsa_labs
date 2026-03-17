#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "load_file.h"
#include <time.h>

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        /* Move elements of arr[0..i-1], that are
          greater than key, to one position ahead
          of their current position */
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    // Create temp arrays
    int L[n1], R[n2];

    // Copy data to temp arrays L[] and R[]
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    // Merge the temp arrays back into arr[l..r]
    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy the remaining elements of L[], if there are any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[], if there are any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        // Find the middle point
        int m = l + (r - l) / 2;

        // Sort first and second halves
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        // Merge the sorted halves
        merge(arr, l, m, r);
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    printf("\n[ ");
    for(int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf(" ]\n");
}

int main() {
    /*srand(time(NULL));

    int n = 20;
    int *arr = malloc(n*sizeof(int));

    for (int i = 0; i < n; i++){
        arr[i] = rand();
    }*/

    clock_t start, end;
    double cpu_time_used;

    int arr[] = {1,9,6,3,1,2,1,1,1,6,5,8};
    int arr2[] = {13,13,-27,13,0,26};
    int n = sizeof(arr)/sizeof(int);
    int n2 = sizeof(arr2)/sizeof(int);

    const char* file_name = "sorting_problems/test-100000-5-problem";
    int *a = load_file(file_name);
    int size = a[0];

    //printArray(a, size);

    //printArray(a, size);

    printArray(arr, n);
    printArray(arr2, n2);

    // Using Insertion Sort
    insertionSort(arr, n);
    mergeSort(arr2, 0, n2-1);

    start = clock();
    mergeSort(a, 0, size-1);
    //insertionSort(a, size);
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printArray(arr, n);
    printArray(arr2, n2);

    printArray(a, size);

    printf("Function took %f seconds to execute \n", cpu_time_used);

    free(a);
    return 0;
}