#include <stdio.h>
 
struct Item { int value, weight; };
 
void sort_by_ratio(struct Item it[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if ((double)it[j].value / it[j].weight < (double)it[j + 1].value / it[j + 1].weight) {
                struct Item t = it[j]; it[j] = it[j + 1]; it[j + 1] = t;
            }
}
 
double greedy_fractional(struct Item it[], int n, int W) {
    double total = 0;
    for (int i = 0; i < n; i++) {
        if (it[i].weight <= W) { total += it[i].value; W -= it[i].weight; }
        else { total += (double)it[i].value * W / it[i].weight; break; }
    }
    return total;
}
 
int greedy_01(struct Item it[], int n, int W) {
    int total = 0;
    for (int i = 0; i < n; i++)
        if (it[i].weight <= W) { total += it[i].value; W -= it[i].weight; }
    return total;
}
 
int knapsack_dp(struct Item it[], int n, int W) {
    int dp[n + 1][W + 1];
    for (int i = 0; i <= n; i++)
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0) dp[i][w] = 0;
            else if (it[i - 1].weight <= w) {
                int take = it[i - 1].value + dp[i - 1][w - it[i - 1].weight];
                dp[i][w] = take > dp[i - 1][w] ? take : dp[i - 1][w];
            } else dp[i][w] = dp[i - 1][w];
        }
    return dp[n][W];
}
 
int main() {
    struct Item items[] = {{60, 10}, {100, 20}, {120, 30}};
    int n = 3, W = 50;
    sort_by_ratio(items, n);
    printf("Capacity = %d, Items (value, weight): (60,10) (100,20) (120,30)\n\n", W);
    printf("Greedy (fractional)  : %.2f\n", greedy_fractional(items, n, W));
    printf("Greedy (0/1)         : %d\n", greedy_01(items, n, W));
    printf("Dynamic Programming  : %d\n", knapsack_dp(items, n, W));
    return 0;
}
