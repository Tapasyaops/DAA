#include <stdio.h>
#include <stdlib.h>
#include <time.h>
 
void merge(int a[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = malloc(n1 * sizeof(int)), *R = malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        a[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
    free(L);
    free(R);
}
 
void merge_sort(int a[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        merge_sort(a, l, m);
        merge_sort(a, m + 1, r);
        merge(a, l, m, r);
    }
}
 
int partition(int a[], int low, int high) {
    int pivot = a[high], i = low - 1, t;
    for (int j = low; j < high; j++) {
        if (a[j] <= pivot) {
            i++;
            t = a[i]; a[i] = a[j]; a[j] = t;
        }
    }
    t = a[i + 1]; a[i + 1] = a[high]; a[high] = t;
    return i + 1;
}
 
void quick_sort(int a[], int low, int high) {
    if (low < high) {
        int p = partition(a, low, high);
        quick_sort(a, low, p - 1);
        quick_sort(a, p + 1, high);
    }
}
 
int main() {
    int sizes[] = {10000, 50000, 100000, 500000};
    srand(time(NULL));
    printf("%10s %14s %14s\n", "n", "Merge (s)", "Quick (s)");
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int *a = malloc(n * sizeof(int)), *b = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) a[i] = b[i] = rand();   /* same elements */
 
        clock_t t = clock();
        merge_sort(a, 0, n - 1);
        double t1 = (double)(clock() - t) / CLOCKS_PER_SEC;
 
        t = clock();
        quick_sort(b, 0, n - 1);
        double t2 = (double)(clock() - t) / CLOCKS_PER_SEC;
 
        printf("%10d %14.6f %14.6f\n", n, t1, t2);
        free(a);
        free(b);
    }
    return 0;
}
