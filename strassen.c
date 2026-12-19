#include <stdio.h>
#include <stdlib.h>
#include <time.h>
 
void classical(int n, int *A, int *B, int *C) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int sum = 0;
            for (int k = 0; k < n; k++)
                sum += A[i * n + k] * B[k * n + j];
            C[i * n + j] = sum;
        }
}
 
void add(int s, int *A, int *B, int *C) { for (int i = 0; i < s; i++) C[i] = A[i] + B[i]; }
void sub(int s, int *A, int *B, int *C) { for (int i = 0; i < s; i++) C[i] = A[i] - B[i]; }
 
void strassen(int n, int *A, int *B, int *C) {
    if (n <= 16) { classical(n, A, B, C); return; }
    int m = n / 2, s = m * m;
    int *mem = malloc(17 * s * sizeof(int));
    int *A11 = mem, *A12 = A11 + s, *A21 = A12 + s, *A22 = A21 + s;
    int *B11 = A22 + s, *B12 = B11 + s, *B21 = B12 + s, *B22 = B21 + s;
    int *M1 = B22 + s, *M2 = M1 + s, *M3 = M2 + s, *M4 = M3 + s;
    int *M5 = M4 + s, *M6 = M5 + s, *M7 = M6 + s, *T1 = M7 + s, *T2 = T1 + s;
 
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++) {
            A11[i*m+j] = A[i*n+j];       A12[i*m+j] = A[i*n+j+m];
            A21[i*m+j] = A[(i+m)*n+j];   A22[i*m+j] = A[(i+m)*n+j+m];
            B11[i*m+j] = B[i*n+j];       B12[i*m+j] = B[i*n+j+m];
            B21[i*m+j] = B[(i+m)*n+j];   B22[i*m+j] = B[(i+m)*n+j+m];
        }
 
    add(s, A11, A22, T1); add(s, B11, B22, T2); strassen(m, T1, T2, M1);
    add(s, A21, A22, T1);                       strassen(m, T1, B11, M2);
    sub(s, B12, B22, T2);                       strassen(m, A11, T2, M3);
    sub(s, B21, B11, T2);                       strassen(m, A22, T2, M4);
    add(s, A11, A12, T1);                       strassen(m, T1, B22, M5);
    sub(s, A21, A11, T1); add(s, B11, B12, T2); strassen(m, T1, T2, M6);
    sub(s, A12, A22, T1); add(s, B21, B22, T2); strassen(m, T1, T2, M7);
 
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++) {
            int k = i * m + j;
            C[i*n+j]         = M1[k] + M4[k] - M5[k] + M7[k];
            C[i*n+j+m]       = M3[k] + M5[k];
            C[(i+m)*n+j]     = M2[k] + M4[k];
            C[(i+m)*n+j+m]   = M1[k] - M2[k] + M3[k] + M6[k];
        }
    free(mem);
}
 
int main() {
    int sizes[] = {64, 128, 256, 512};                /* n must be a power of 2 */
    printf("%6s %16s %16s %8s\n", "n", "Classical (s)", "Strassen (s)", "Match");
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int *A = malloc(n*n*sizeof(int)), *B = malloc(n*n*sizeof(int));
        int *C1 = malloc(n*n*sizeof(int)), *C2 = malloc(n*n*sizeof(int));
        for (int i = 0; i < n*n; i++) { A[i] = rand() % 10; B[i] = rand() % 10; }
 
        clock_t t = clock();
        classical(n, A, B, C1);
        double t1 = (double)(clock() - t) / CLOCKS_PER_SEC;
        t = clock();
        strassen(n, A, B, C2);
        double t2 = (double)(clock() - t) / CLOCKS_PER_SEC;
 
        int same = 1;
        for (int i = 0; i < n*n; i++) if (C1[i] != C2[i]) same = 0;
        printf("%6d %16.4f %16.4f %8s\n", n, t1, t2, same ? "Yes" : "No");
        free(A); free(B); free(C1); free(C2);
    }
    return 0;
}
