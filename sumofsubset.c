#include <stdio.h>
 
int w[] = {5, 10, 12, 13, 15, 18};      /* sorted in increasing order */
int n = 6, target = 30;
int x[10];
 
void sum_of_subset(int i, int sum, int remaining) {
    if (sum == target) {
        printf("{ ");
        for (int k = 0; k < i; k++)
            if (x[k]) printf("%d ", w[k]);
        printf("}\n");
        return;
    }
    if (i == n || sum + w[i] > target || sum + remaining < target)
        return;                                         /* bounding condition */
    x[i] = 1;                                           /* include w[i] */
    sum_of_subset(i + 1, sum + w[i], remaining - w[i]);
    x[i] = 0;                                           /* exclude w[i] */
    sum_of_subset(i + 1, sum, remaining - w[i]);
}
 
int main() {
    int total = 0;
    for (int i = 0; i < n; i++) total += w[i];
    printf("Subsets of {5, 10, 12, 13, 15, 18} with sum %d:\n", target);
    sum_of_subset(0, 0, total);
    return 0;
}
