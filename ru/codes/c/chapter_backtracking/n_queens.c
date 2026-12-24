/**
 * File : n_queens.c
 * Created Time: 2023-09-25
 * Author : lucas (superrat6@gmail.com)
 */

#include "../utils/common.h"

/* Предельный размер доски и список решений */
#define MAX_SIZE 100

typedef struct {
    char ***boards;
    size_t size;
    size_t capacity;
} Solutions;

/* Поиск с возвратом: задача о n ферзях */
void backtrack(int row, int n, char state[MAX_SIZE][MAX_SIZE + 1], Solutions *res,
               bool cols[MAX_SIZE], bool diags1[2 * MAX_SIZE - 1], bool diags2[2 * MAX_SIZE - 1]) {
    // Когда ферзи расставлены во всех строках, сохраняем решение
    if (row == n) {
        // Если массив решений заполнен, удваиваем его вместимость
        if (res->size == res->capacity) {
            res->capacity = res->capacity == 0 ? 4 : res->capacity * 2;
            res->boards = realloc(res->boards, res->capacity * sizeof(char **));
            if (res->boards == NULL)
                exit(EXIT_FAILURE);
        }
        char **board = n == 0 ? NULL : malloc(n * sizeof(char *));
        if (n > 0 && board == NULL)
            exit(EXIT_FAILURE);
        for (int i = 0; i < n; ++i) {
            board[i] = malloc(n + 1);
            if (board[i] == NULL)
                exit(EXIT_FAILURE);
            strcpy(board[i], state[i]);
        }
        res->boards[res->size++] = board;
        return;
    }
    // Перебираем все столбцы
    for (int col = 0; col < n; col++) {
        // Вычисляем индексы прямой и обратной диагоналей клетки
        int diag1 = row - col + n - 1;
        int diag2 = row + col;
        // Отсечение: в столбце и на обеих диагоналях клетки не должно быть ферзей
        if (!cols[col] && !diags1[diag1] && !diags2[diag2]) {
            // Пробуем поставить ферзя на эту клетку
            state[row][col] = 'Q';
            cols[col] = diags1[diag1] = diags2[diag2] = true;
            // Переходим к следующей строке
            backtrack(row + 1, n, state, res, cols, diags1, diags2);
            // Возврат: освобождаем клетку
            state[row][col] = '#';
            cols[col] = diags1[diag1] = diags2[diag2] = false;
        }
    }
}

/* Решение задачи о n ферзях */
char ***nQueens(int n, size_t *returnSize) {
    *returnSize = 0;
    if (n < 0 || n > MAX_SIZE)
        return NULL;
    char state[MAX_SIZE][MAX_SIZE + 1];
    // Создаём доску n*n, где 'Q' обозначает ферзя, а '#' — пустую клетку
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            state[i][j] = '#';
        }
        state[i][n] = '\0';
    }
    bool cols[MAX_SIZE] = {false};           // Отмечаем столбцы, занятые ферзями
    bool diags1[2 * MAX_SIZE - 1] = {false}; // Отмечаем прямые диагонали, занятые ферзями
    bool diags2[2 * MAX_SIZE - 1] = {false}; // Отмечаем обратные диагонали, занятые ферзями

    Solutions res = {0};
    backtrack(0, n, state, &res, cols, diags1, diags2);
    *returnSize = res.size;
    return res.boards;
}

/* Основная программа */
int main() {
    int n = 4;
    size_t returnSize;
    char ***res = nQueens(n, &returnSize);

    printf("Длина стороны доски: %d\n", n);
    printf("Число расстановок ферзей: %zu\n", returnSize);
    for (size_t i = 0; i < returnSize; ++i) {
        for (int j = 0; j < n; ++j) {
            printf("[");
            for (int k = 0; res[i][j][k] != '\0'; ++k) {
                printf("%c", res[i][j][k]);
                if (res[i][j][k + 1] != '\0') {
                    printf(", ");
                }
            }
            printf("]\n");
        }
        printf("---------------------\n");
    }

    // Освобождаем память
    for (size_t i = 0; i < returnSize; ++i) {
        for (int j = 0; j < n; ++j) {
            free(res[i][j]);
        }
        free(res[i]);
    }
    free(res);

    return 0;
}
