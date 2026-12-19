#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
 
int naive_search(char *text, char *pat, int print) {
    int n = strlen(text), m = strlen(pat), count = 0;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) j++;
        if (j == m) { count++; if (print) printf("%d ", i); }
    }
    return count;
}
 
int rabin_karp(char *text, char *pat, int print) {
    int n = strlen(text), m = strlen(pat), d = 256, q = 101;
    int p = 0, t = 0, h = 1, count = 0;
    for (int i = 0; i < m - 1; i++) h = (h * d) % q;
    for (int i = 0; i < m; i++) {
        p = (d * p + pat[i]) % q;
        t = (d * t + text[i]) % q;
    }
    for (int i = 0; i <= n - m; i++) {
        if (p == t && strncmp(text + i, pat, m) == 0) {      /* verify on hash match */
            count++;
            if (print) printf("%d ", i);
        }
        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0) t += q;
        }
    }
    return count;
}
 
int main() {
    char *text = "ABABDABACDABABCABABABABCABAB", *pat = "ABABCABAB";
    printf("Naive      : "); naive_search(text, pat, 1);
    printf("\nRabin-Karp : "); rabin_karp(text, pat, 1);
 
    int n = 1000000;
    char *big = malloc(n + 1);
    for (int i = 0; i < n; i++) big[i] = 'A' + rand() % 2;
    big[n] = '\0';
    char *pat2 = "ABBABABBAB";
 
    clock_t s = clock();
    int c1 = naive_search(big, pat2, 0);
    double t1 = (double)(clock() - s) / CLOCKS_PER_SEC;
    s = clock();
    int c2 = rabin_karp(big, pat2, 0);
    double t2 = (double)(clock() - s) / CLOCKS_PER_SEC;
 
    printf("\n\nText length = %d, matches: naive = %d, Rabin-Karp = %d\n", n, c1, c2);
    printf("Naive time      : %.6f s\n", t1);
    printf("Rabin-Karp time : %.6f s\n", t2);
    return 0;
}
