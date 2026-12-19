#include <stdio.h>
#include <time.h>
 
int values[]  = {40, 42, 25, 12, 30, 22, 18, 10};
int weights[] = { 4,  7,  5,  3,  6,  5,  4,  2};
int n = 8, W = 20, best = 0;
long nodes = 0;
 
void solve(int i, int cur_w, int cur_v) {
    nodes++;
    if (cur_w > W) return;                      /* infeasible: backtrack */
    if (cur_v > best) best = cur_v;
    if (i == n) return;
    solve(i + 1, cur_w + weights[i], cur_v + values[i]);    /* take item i */
    solve(i + 1, cur_w, cur_v);                              /* skip item i */
}
 
int main() {
    clock_t t = clock();
    solve(0, 0, 0);
    double time_taken = (double)(clock() - t) / CLOCKS_PER_SEC;
    printf("Maximum value (Backtracking) : %d\n", best);
    printf("Nodes explored               : %ld\n", nodes);
    printf("Time taken                   : %.6f s\n", time_taken);
    return 0;
}
