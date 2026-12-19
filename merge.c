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
 
int main() {
    int small[10];
    srand(time(NULL));
    printf("Original: ");
    for (int i = 0; i < 10; i++) { small[i] = rand() % 10000; printf("%d ", small[i]); }
    merge_sort(small, 0, 9);
    printf("\nSorted  : ");
    for (int i = 0; i < 10; i++) printf("%d ", small[i]);
 
    int sizes[] = {10000, 50000, 100000, 500000};
    printf("\n\n%10s %12s\n", "n", "Time (s)");
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int *a = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) a[i] = rand();
        clock_t t = clock();
        merge_sort(a, 0, n - 1);
        printf("%10d %12.6f\n", n, (double)(clock() - t) / CLOCKS_PER_SEC);
        free(a);
    }
    return 0;
}
