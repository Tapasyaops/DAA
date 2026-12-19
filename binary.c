#include <stdio.h>
#include <stdlib.h>
#include <time.h>
 
int binary_iter(int a[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (a[mid] == key)
            return mid;
        else if (a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}
 
int binary_rec(int a[], int low, int high, int key) {
    if (low > high)
        return -1;
    int mid = (low + high) / 2;
    if (a[mid] == key)
        return mid;
    else if (a[mid] < key)
        return binary_rec(a, mid + 1, high, key);
    return binary_rec(a, low, mid - 1, key);
}
 
int main() {
    int sizes[] = {1000, 10000, 100000, 1000000};
    int reps = 200000;
    volatile int r;
    printf("%10s %18s %18s\n", "n", "Iterative (us)", "Recursive (us)");
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int *a = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) a[i] = 2 * i;
        int key = a[n - 1];                    /* worst-case style search */
 
        clock_t t = clock();
        for (int i = 0; i < reps; i++) r = binary_iter(a, n, key);
        double t1 = (double)(clock() - t) / CLOCKS_PER_SEC / reps * 1e6;
 
        t = clock();
        for (int i = 0; i < reps; i++) r = binary_rec(a, 0, n - 1, key);
        double t2 = (double)(clock() - t) / CLOCKS_PER_SEC / reps * 1e6;
 
        printf("%10d %18.4f %18.4f\n", n, t1, t2);
        free(a);
        (void)r;
    }
    return 0;
}
