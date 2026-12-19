#include <stdio.h>
#include <stdlib.h>
 
int N = 6, count = 0;
int col[20], first[20];
 
int is_safe(int row, int c) {
    for (int i = 0; i < row; i++)
        if (col[i] == c || abs(col[i] - c) == row - i)
            return 0;
    return 1;
}
 
void solve(int row) {
    if (row == N) {
        if (count == 0)
            for (int i = 0; i < N; i++) first[i] = col[i];
        count++;
        return;
    }
    for (int c = 0; c < N; c++)
        if (is_safe(row, c)) {
            col[row] = c;
            solve(row + 1);
        }
}
 
int main() {
    solve(0);
    printf("Total solutions for %d-Queens: %d\n", N, count);
    printf("First solution:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%c ", first[i] == j ? 'Q' : '.');
        printf("\n");
    }
    return 0;
}
