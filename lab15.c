#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

double element(int i, int j, int type)
{
    switch (type) {
    case 1: return i+j;
    case 2: return 'A'+j;
    case 3: return i+j/(j < 10 ? 10.0 : 100.0);
    case 4: return (i+1.0)/(j+1);
    case 5: return i+1+(j+1-i)*(rand()/(double)RAND_MAX);
    case 6: return (j+1)*1000+i+1;
    }
    return 0;
}

void show(double x, int type)
{
    if (type == 2) printf("%9c",(int)x);
    else printf("%9.3f",x);
}

int matrix(void)
{
    double a[50][50], min, max, x;
    int n, m, i, j, r, c, found = 0;
    int type;
    puts("1. Сумма индексов  2. Буква столбца  3. Индексы через точку");
    puts("4. Отношение номеров строки и столбца  5. Случайные числа");
    puts("6. Номер столбца в тысячах и номер строки в единицах");
    printf("Способ заполнения: ");
    if (scanf("%d",&type) != 1 || type < 1 || type > 6) return 1;
    printf("Строки и столбцы (2..50, для букв до 26 столбцов, для 6 до 9 строк): ");
    if (scanf("%d%d", &n, &m) != 2 || n < 2 || n > 50 || m < 2 || m > 50 || (type == 2 && m > 26) || (type == 6 && n > 9)) return 1;
    printf("    ");
    for (j = 0; j < m; j++) printf("%9d", j);
    for (i = 0; i < n; i++) {
        printf("\n%4d", i);
        for (j = 0; j < m; j++) {
            a[i][j] = element(i,j,type);
            show(a[i][j],type);
        }
    }
    int rows[] = {0,n-1,n-1,0,1,0};
    int cols[] = {m-1,0,m-1,0,0,m-2};
    puts("");
    for (i = 0; i < 6; i++) {
        printf("%d. a[%d][%d] =",i+1,rows[i],cols[i]);
        show(a[rows[i]][cols[i]],type);
        puts("");
    }
    printf("Индексы строки и столбца: ");
    if (scanf("%d%d",&r,&c) != 2 || r < 0 || r >= n || c < 0 || c >= m) return 1;
    printf("Значение на диагонали: ");
    if (type == 2) {
        char letter;
        if (scanf(" %c",&letter) != 1) return 1;
        x = letter;
    }
    else if (scanf("%lf",&x) != 1) return 1;
    min = a[r][0];
    max = a[0][c];
    for (j = 1; j < m; j++)
        if (a[r][j] < min) min = a[r][j];
    for (i = 1; i < n; i++)
        if (a[i][c] > max) max = a[i][c];
    printf("Минимум строки:");
    show(min,type);
    printf("  Максимум столбца:");
    show(max,type);
    puts("");
    for (i = 0; i < n && i < m; i++)
        if (fabs(a[i][i]-x) < 0.0005) {
            printf("Найдено [%d][%d]\n", i, i);
            found++;
        }
    if (!found) puts("Не найдено");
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
    int s1 = 0, s2 = 0, nonzero = 0, less = 0, s3 = 0, n3 = 0, neg = 0;
    int row = 0, col = 0, sum = 0, n = 0, r = 0, c = 0;
    for (int i = 0; i < 7; i++) {
        if (a[i][1] > 10) s1 += a[i][1];
        if (a[2][i] <= 25) s2 += a[2][i];
        if (a[0][i]) nonzero++;
        if (a[i][1] < -5) less++;
        if (a[3][i]%3 == 0) {
            s3 += a[3][i];
            n3++;
        }
        if (a[4][i] < 0) neg += a[4][i];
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
    printf("1. Сумма чисел > 10 во втором столбце: %d\n",s1);
    printf("2. Сумма чисел до 25 в третьей строке: %d\n",s2);
    printf("3. Ненулевых в первой строке: %d\n",nonzero);
    printf("4. Чисел < -5 во втором столбце: %d\n",less);
    if (n) printf("5. Среднее чётных в третьем столбце: %g\n", (double)sum/n);
    else puts("5. Нет чётных элементов");
    if (n3) printf("6. Среднее кратных трём в четвёртой строке: %g\n",(double)s3/n3);
    else puts("6. Нет кратных трём");
    printf("7. Сумма отрицательных в пятой строке: %d\n",neg);
    printf("Пары по строкам %d, по столбцам %d, всего %d\n", row, col, row+col);
    printf("Максимум a[%d][%d] = %d\n", r, c, a[r][c]);
}

int school(void)
{
    int a[11][4], min = 0, grade = 0;
    for (int i = 0; i < 11; i++) {
        int sum = 0;
        printf("Параллель %d, ученики в четырёх классах: ", i+1);
        for (int j = 0; j < 4; j++) {
            if (scanf("%d", &a[i][j]) != 1 || a[i][j] < 0) return 1;
            sum += a[i][j];
        }
        if (!i || sum < min) {
            min = sum;
            grade = i+1;
        }
    }
    printf("Самая маленькая параллель: %d, учеников: %d\n", grade, min);
    return 0;
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int a[7][7], b[7][7];
    srand((unsigned)time(NULL));
    if (matrix()) return 1;
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 7; j++) {
            a[i][j] = rand()%21 - 10;
            b[j][i] = a[i][j];
        }
    puts("Исходная матрица");
    print(a);
    stats(a);
    puts("После транспонирования");
    print(b);
    stats(b);
    puts("Вариант 23. Школа");
    return school();
}
