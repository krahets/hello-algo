/**
 * File: edit_distance.c
 * Created Time: 2023-10-02
 * Author: Zuoxun (845242523@qq.com)
 */

#include "../utils/common.h"
#include <stdint.h>

/* Найти минимум */
int myMin(int a, int b) {
    return a < b ? a : b;
}

/* Редакционное расстояние: полный перебор */
int editDistanceDFS(const uint32_t *s, const uint32_t *t, int i, int j) {
    // Если s и t пусты, вернуть 0
    if (i == 0 && j == 0)
        return 0;
    // Если s пуста, вернуть длину t
    if (i == 0)
        return j;
    // Если t пуста, вернуть длину s
    if (j == 0)
        return i;
    // Если символы совпадают, пропустить оба
    if (s[i - 1] == t[j - 1])
        return editDistanceDFS(s, t, i - 1, j - 1);
    // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    int insert = editDistanceDFS(s, t, i, j - 1);
    int del = editDistanceDFS(s, t, i - 1, j);
    int replace = editDistanceDFS(s, t, i - 1, j - 1);
    // Вернуть минимальное число правок
    return myMin(myMin(insert, del), replace) + 1;
}

/* Редакционное расстояние: поиск с мемоизацией */
int editDistanceDFSMem(const uint32_t *s, const uint32_t *t, int memCols, int **mem, int i, int j) {
    // Если s и t пусты, вернуть 0
    if (i == 0 && j == 0)
        return 0;
    // Если s пуста, вернуть длину t
    if (i == 0)
        return j;
    // Если t пуста, вернуть длину s
    if (j == 0)
        return i;
    // Если результат сохранён, сразу вернуть его
    if (mem[i][j] != -1)
        return mem[i][j];
    // Если символы совпадают, пропустить оба
    if (s[i - 1] == t[j - 1])
        return editDistanceDFSMem(s, t, memCols, mem, i - 1, j - 1);
    // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    int insert = editDistanceDFSMem(s, t, memCols, mem, i, j - 1);
    int del = editDistanceDFSMem(s, t, memCols, mem, i - 1, j);
    int replace = editDistanceDFSMem(s, t, memCols, mem, i - 1, j - 1);
    // Сохранить и вернуть минимальное число правок
    mem[i][j] = myMin(myMin(insert, del), replace) + 1;
    return mem[i][j];
}

/* Редакционное расстояние: динамическое программирование */
int editDistanceDP(const uint32_t *s, const uint32_t *t, int n, int m) {
    int **dp = malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        dp[i] = calloc(m + 1, sizeof(int));
    }
    // Переход: первая строка и первый столбец
    for (int i = 1; i <= n; i++) {
        dp[i][0] = i;
    }
    for (int j = 1; j <= m; j++) {
        dp[0][j] = j;
    }
    // Переход: остальные строки и столбцы
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) {
                // Если символы совпадают, пропустить оба
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[i][j] = myMin(myMin(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1;
            }
        }
    }
    int res = dp[n][m];
    // Освободить память
    for (int i = 0; i <= n; i++) {
        free(dp[i]);
    }
    free(dp);
    return res;
}

/* Редакционное расстояние: динамическое программирование с экономией памяти */
int editDistanceDPComp(const uint32_t *s, const uint32_t *t, int n, int m) {
    int *dp = calloc(m + 1, sizeof(int));
    // Переход: первая строка
    for (int j = 1; j <= m; j++) {
        dp[j] = j;
    }
    // Переход: остальные строки
    for (int i = 1; i <= n; i++) {
        // Переход: первый столбец
        int leftup = dp[0]; // Временно сохранить dp[i-1, j-1]
        dp[0] = i;
        // Переход: остальные столбцы
        for (int j = 1; j <= m; j++) {
            int temp = dp[j];
            if (s[i - 1] == t[j - 1]) {
                // Если символы совпадают, пропустить оба
                dp[j] = leftup;
            } else {
                // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[j] = myMin(myMin(dp[j - 1], dp[j]), leftup) + 1;
            }
            leftup = temp; // Обновить значение dp[i-1, j-1] для следующей итерации
        }
    }
    int res = dp[m];
    // Освободить память
    free(dp);
    return res;
}

/* Основная программа */
int main() {
    const uint32_t s[] = U"bag";
    const uint32_t t[] = U"pack";
    int n = sizeof(s) / sizeof(s[0]) - 1;
    int m = sizeof(t) / sizeof(t[0]) - 1;

    // Полный перебор
    int res = editDistanceDFS(s, t, n, m);
    printf("Минимальное число правок: %d\n", res);

    // Поиск с мемоизацией
    int **mem = malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        mem[i] = malloc((m + 1) * sizeof(int));
        memset(mem[i], -1, (m + 1) * sizeof(int));
    }
    res = editDistanceDFSMem(s, t, m + 1, mem, n, m);
    printf("Минимальное число правок: %d\n", res);
    // Освободить память
    for (int i = 0; i <= n; i++) {
        free(mem[i]);
    }
    free(mem);

    // Динамическое программирование
    res = editDistanceDP(s, t, n, m);
    printf("Минимальное число правок: %d\n", res);

    // Динамическое программирование с экономией памяти
    res = editDistanceDPComp(s, t, n, m);
    printf("Минимальное число правок: %d\n", res);

    return 0;
}
