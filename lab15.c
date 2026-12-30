#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int matrix(void)
{
    double a[50][50], min, max, x;
    int n, m, i, j, r, c, found = 0;
    printf("Rows (2-50), columns (1-50): ");
    if (scanf("%d%d", &n, &m) != 2 || n < 2 || n > 50 || m < 1 || m > 50) return 1;
    printf("    ");
    for (j = 0; j < m; j++) printf("%8d", j);
    for (i = 0; i < n; i++) {
        printf("\n%4d", i);
        for (j = 0; j < m; j++) {
            a[i][j] = i+1 + (j+1-i)*(rand()/(double)RAND_MAX);
            printf("%8.3f", a[i][j]);
        }
    }
    printf("\na[1][0] = %.3f\n", a[1][0]);
    printf("Row index, column index, diagonal value: ");
    if (scanf("%d%d%lf", &r, &c, &x) != 3 || r < 0 || r >= n || c < 0 || c >= m) return 1;
    min = a[r][0];
    max = a[0][c];
    for (j = 1; j < m; j++)
        if (a[r][j] < min) min = a[r][j];
    for (i = 1; i < n; i++)
        if (a[i][c] > max) max = a[i][c];
    printf("Row min %.3f, column max %.3f\n", min, max);
    for (i = 0; i < n && i < m; i++)
        if (fabs(a[i][i]-x) < 0.0005) {
            printf("Found [%d][%d]\n", i, i);
            found++;
        }
    if (!found) puts("Not found");
    return 0;
}

void print(int a[7][7])
{
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) printf("%4d", a[i][j]);
        puts("");
    }
}

void stats(int a[7][7])
{
    int row = 0, col = 0, sum = 0, n = 0, r = 0, c = 0;
    for (int i = 0; i < 7; i++) {
        if (a[i][2] % 2 == 0) {
            sum += a[i][2];
            n++;
        }
        for (int j = 0; j < 7; j++) {
            if (j && a[i][j] == a[i][j-1]) row++;
            if (i && a[i][j] == a[i-1][j]) col++;
            if (a[i][j] >= a[r][c]) {
                r = i;
                c = j;
            }
        }
    }
    if (n) printf("Even mean in column 3: %g\n", (double)sum/n);
    else puts("No even elements");
    printf("Pairs: rows %d, columns %d, total %d\n", row, col, row+col);
    printf("Max a[%d][%d] = %d\n", r, c, a[r][c]);
}

int school(void)
{
    int a[11][4], min = 0, grade = 0;
    for (int i = 0; i < 11; i++) {
        int sum = 0;
        printf("Grade %d, four classes: ", i+1);
        for (int j = 0; j < 4; j++) {
            if (scanf("%d", &a[i][j]) != 1 || a[i][j] < 0) return 1;
            sum += a[i][j];
        }
        if (!i || sum < min) {
            min = sum;
            grade = i+1;
        }
    }
    printf("Smallest grade: %d, students: %d\n", grade, min);
    return 0;
}

int main(void)
{
    int a[7][7], b[7][7];
    srand((unsigned)time(NULL));
    if (matrix()) return 1;
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 7; j++) {
            a[i][j] = rand()%21 - 10;
            b[j][i] = a[i][j];
        }
    puts("Original");
    print(a);
    stats(a);
    puts("Transposed");
    print(b);
    stats(b);
    return school();
}
