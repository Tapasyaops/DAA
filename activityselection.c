#include <stdio.h>
 
struct Activity { int id, start, finish; };
 
int main() {
    struct Activity a[] = {{1,1,4},{2,3,5},{3,0,6},{4,5,7},{5,3,9},{6,5,9},
                           {7,6,10},{8,8,11},{9,8,12},{10,2,14},{11,12,16}};
    int n = sizeof(a) / sizeof(a[0]);
 
    /* sort activities by finish time */
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j].finish > a[j + 1].finish) {
                struct Activity t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }
 
    printf("Selected activities (id, start, finish):\n");
    int last = 0, count = 1;
    printf("A%d  (%d, %d)\n", a[0].id, a[0].start, a[0].finish);
    for (int i = 1; i < n; i++) {
        if (a[i].start >= a[last].finish) {      /* compatible with last chosen */
            printf("A%d  (%d, %d)\n", a[i].id, a[i].start, a[i].finish);
            last = i;
            count++;
        }
    }
    printf("Maximum number of activities = %d\n", count);
    return 0;
}
