#include <stdio.h>
#include <time.h>
 
struct Item { int value, weight; double ratio; };
struct Node { int level, value, weight; double bound; };
 
struct Item it[] = {{40,4,0},{42,7,0},{25,5,0},{12,3,0},{30,6,0},{22,5,0},{18,4,0},{10,2,0}};
int n = 8, W = 20;
struct Node queue[100000];
 
double bound(struct Node u) {
    if (u.weight > W) return 0;
    double b = u.value;
    int i = u.level + 1, w = u.weight;
    while (i < n && w + it[i].weight <= W) { w += it[i].weight; b += it[i].value; i++; }
    if (i < n) b += (W - w) * it[i].ratio;          /* fractional part */
    return b;
}
 
int knapsack_bnb(long *nodes) {                       /* FIFO branch and bound */
    int head = 0, tail = 0, best = 0;
    struct Node u, v;
    v.level = -1; v.value = 0; v.weight = 0; v.bound = bound(v);
    queue[tail++] = v;
    while (head < tail) {
        u = queue[head++];
        (*nodes)++;
        if (u.level == n - 1 || u.bound <= best) continue;
        v.level = u.level + 1;
        v.weight = u.weight + it[v.level].weight;     /* include next item */
        v.value  = u.value + it[v.level].value;
        if (v.weight <= W && v.value > best) best = v.value;
        v.bound = bound(v);
        if (v.weight <= W && v.bound > best) queue[tail++] = v;
        v.weight = u.weight; v.value = u.value;       /* exclude next item */
        v.bound = bound(v);
        if (v.bound > best) queue[tail++] = v;
    }
    return best;
}
 
int best_bt = 0;
void backtrack(int i, int w, int v, long *nodes) {
    (*nodes)++;
    if (w > W) return;
    if (v > best_bt) best_bt = v;
    if (i == n) return;
    backtrack(i + 1, w + it[i].weight, v + it[i].value, nodes);
    backtrack(i + 1, w, v, nodes);
}
 
int knapsack_dp() {
    int dp[W + 1];
    for (int w = 0; w <= W; w++) dp[w] = 0;
    for (int i = 0; i < n; i++)
        for (int w = W; w >= it[i].weight; w--)
            if (dp[w - it[i].weight] + it[i].value > dp[w])
                dp[w] = dp[w - it[i].weight] + it[i].value;
    return dp[W];
}
 
int main() {
    for (int i = 0; i < n; i++) it[i].ratio = (double)it[i].value / it[i].weight;
    for (int i = 0; i < n - 1; i++)                   /* sort by value/weight */
        for (int j = 0; j < n - i - 1; j++)
            if (it[j].ratio < it[j + 1].ratio) {
                struct Item t = it[j]; it[j] = it[j + 1]; it[j + 1] = t;
            }
    long nodes = 0, bt_nodes = 0;
    int reps = 20000, a = 0, b = 0;
    clock_t t = clock();
    for (int r = 0; r < reps; r++) { nodes = 0; a = knapsack_bnb(&nodes); }
    double t1 = (double)(clock() - t) / CLOCKS_PER_SEC / reps;
    t = clock();
    for (int r = 0; r < reps; r++) { bt_nodes = 0; best_bt = 0; backtrack(0, 0, 0, &bt_nodes); }
    double t3 = (double)(clock() - t) / CLOCKS_PER_SEC / reps;
    t = clock();
    for (int r = 0; r < reps; r++) b = knapsack_dp();
    double t2 = (double)(clock() - t) / CLOCKS_PER_SEC / reps;
 
    printf("Branch & Bound      : value = %d, nodes = %ld, time = %.8f s\n", a, nodes, t1);
    printf("Dynamic Programming : value = %d, time = %.8f s\n", b, t2);
    printf("Backtracking        : value = %d, nodes = %ld, time = %.8f s\n", best_bt, bt_nodes, t3);
    return 0;
}
