#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
 
int naive_search(char *text, char *pat) {
    int n = strlen(text), m = strlen(pat), count = 0;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) j++;
        if (j == m) count++;
    }
    return count;
}
 
int rabin_karp(char *text, char *pat) {
    int n = strlen(text), m = strlen(pat), d = 256, q = 101;
    int p = 0, t = 0, h = 1, count = 0;
    for (int i = 0; i < m - 1; i++) h = (h * d) % q;
    for (int i = 0; i < m; i++) {
        p = (d * p + pat[i]) % q;
        t = (d * t + text[i]) % q;
    }
    for (int i = 0; i <= n - m; i++) {
        if (p == t && strncmp(text + i, pat, m) == 0) count++;
        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0) t += q;
        }
    }
    return count;
}
 
void compute_lps(char *pat, int m, int lps[]) {
    int len = 0, i = 1;
    lps[0] = 0;
    while (i < m) {
        if (pat[i] == pat[len]) lps[i++] = ++len;
        else if (len != 0) len = lps[len - 1];
        else lps[i++] = 0;
    }
}
 
int kmp(char *text, char *pat) {
    int n = strlen(text), m = strlen(pat), count = 0;
    int *lps = malloc(m * sizeof(int));
    compute_lps(pat, m, lps);
    int i = 0, j = 0;
    while (i < n) {
        if (text[i] == pat[j]) { i++; j++; }
        if (j == m) { count++; j = lps[j - 1]; }
        else if (i < n && text[i] != pat[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    free(lps);
    return count;
}
 
int main() {
    char *pat = "AAAAAAAAAAAAAAAAAAAAB";                 /* worst case for naive search */
    int sizes[] = {100000, 500000, 1000000, 2000000};
    printf("%12s %12s %16s %10s\n", "Text length", "Naive (s)", "Rabin-Karp (s)", "KMP (s)");
    for (int k = 0; k < 4; k++) {
        int n = sizes[k];
        char *text = malloc(n + 1);
        memset(text, 'A', n);
        text[n] = '\0';
 
        clock_t s = clock();
        int c1 = naive_search(text, pat);
        double t1 = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock();
        int c2 = rabin_karp(text, pat);
        double t2 = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock();
        int c3 = kmp(text, pat);
        double t3 = (double)(clock() - s) / CLOCKS_PER_SEC;
 
        printf("%12d %12.6f %16.6f %10.6f   (matches: %d %d %d)\n", n, t1, t2, t3, c1, c2, c3);
        free(text);
    }
    return 0;
}
