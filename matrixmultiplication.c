#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
 
#define N 10
int m[N][N], s[N][N];
 
void matrix_chain(int p[], int n) {
    for (int i = 1; i <= n; i++) m[i][i] = 0;
    for (int L = 2; L <= n; L++)
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost < m[i][j]) { m[i][j] = cost; s[i][j] = k; }
            }
        }
}
 
void print_parens(int i, int j) {
    if (i == j) { printf("A%d", i); return; }
    printf("(");
    print_parens(i, s[i][j]);
    print_parens(s[i][j] + 1, j);
    printf(")");
}
 
/* multiply (p x q) by (q x r) matrix */
double *mult(double *A, double *B, int p, int q, int r) {
    double *C = calloc(p * r, sizeof(double));
    for (int i = 0; i < p; i++)
        for (int k = 0; k < q; k++)
            for (int j = 0; j < r; j++)
                C[i * r + j] += A[i * q + k] * B[k * r + j];
    return C;
}
 
int main() {
    int p[] = {30, 35, 15, 5, 10, 20, 25};
    int n = 6;
    matrix_chain(p, n);
    printf("Optimal parenthesization : ");
    print_parens(1, n);
    printf("\nMinimum multiplications  : %d\n", m[1][n]);
 
    /* effect of parenthesization on actual running time */
    int d[] = {500, 50, 500, 50, 500};
    double *M[4];
    for (int i = 0; i < 4; i++) {
        M[i] = malloc(d[i] * d[i + 1] * sizeof(double));
        for (int k = 0; k < d[i] * d[i + 1]; k++) M[i][k] = rand() % 10;
    }
    clock_t t = clock();
    double *x = mult(mult(mult(M[0], M[1], d[0], d[1], d[2]), M[2], d[0], d[2], d[3]),
                     M[3], d[0], d[3], d[4]);                     /* ((A1A2)A3)A4 */
    double t1 = (double)(clock() - t) / CLOCKS_PER_SEC;
 
    t = clock();
    double *y = mult(mult(M[0], M[1], d[0], d[1], d[2]),
                     mult(M[2], M[3], d[2], d[3], d[4]), d[0], d[2], d[4]);   /* (A1A2)(A3A4) */
    double t2 = (double)(clock() - t) / CLOCKS_PER_SEC;
 
    printf("\nResult check : %.0f %.0f (both orders give the same product)\n", x[0], y[0]);
    printf("((A1A2)A3)A4 : 37500000 multiplications, time = %.4f s\n", t1);
    printf("(A1A2)(A3A4) : 150000000 multiplications, time = %.4f s\n", t2);
    return 0;
}
