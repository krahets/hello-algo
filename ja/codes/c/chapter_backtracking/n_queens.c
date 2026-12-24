/**
 * File : n_queens.c
 * Created Time: 2023-09-25
 * Author : lucas (superrat6@gmail.com)
 */

#include "../utils/common.h"

/* 盤面の大きさの上限と解のリスト */
#define MAX_SIZE 100

typedef struct {
    char ***boards;
    size_t size;
    size_t capacity;
} Solutions;

/* バックトラッキングによる n クイーン問題 */
void backtrack(int row, int n, char state[MAX_SIZE][MAX_SIZE + 1], Solutions *res,
               bool cols[MAX_SIZE], bool diags1[2 * MAX_SIZE - 1], bool diags2[2 * MAX_SIZE - 1]) {
    // すべての行に置いたら解を記録する
    if (row == n) {
        // 結果の配列がいっぱいになったら容量を 2 倍にする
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
    // すべての列を調べる
    for (int col = 0; col < n; col++) {
        // このマスを通る主対角線と副対角線を求める
        int diag1 = row - col + n - 1;
        int diag2 = row + col;
        // 枝刈り：このマスと同じ列、主対角線、副対角線にクイーンがあってはならない
        if (!cols[col] && !diags1[diag1] && !diags2[diag2]) {
            // 試行：このマスにクイーンを置く
            state[row][col] = 'Q';
            cols[col] = diags1[diag1] = diags2[diag2] = true;
            // 次の行に置く
            backtrack(row + 1, n, state, res, cols, diags1, diags2);
            // 後戻り：このマスを空きに戻す
            state[row][col] = '#';
            cols[col] = diags1[diag1] = diags2[diag2] = false;
        }
    }
}

/* n クイーン問題を解く */
char ***nQueens(int n, size_t *returnSize) {
    *returnSize = 0;
    if (n < 0 || n > MAX_SIZE)
        return NULL;
    char state[MAX_SIZE][MAX_SIZE + 1];
    // n*n の盤面を初期化する。'Q' はクイーン、'#' は空きマスを表す
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            state[i][j] = '#';
        }
        state[i][n] = '\0';
    }
    bool cols[MAX_SIZE] = {false};           // 各列にクイーンがあるか記録する
    bool diags1[2 * MAX_SIZE - 1] = {false}; // 各主対角線にクイーンがあるか記録する
    bool diags2[2 * MAX_SIZE - 1] = {false}; // 各副対角線にクイーンがあるか記録する

    Solutions res = {0};
    backtrack(0, n, state, &res, cols, diags1, diags2);
    *returnSize = res.size;
    return res.boards;
}

/* 実行例 */
int main() {
    int n = 4;
    size_t returnSize;
    char ***res = nQueens(n, &returnSize);

    printf("盤面の一辺の長さ：%d\n", n);
    printf("クイーンの配置は全部で %zu 通り\n", returnSize);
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

    // メモリを解放する
    for (size_t i = 0; i < returnSize; ++i) {
        for (int j = 0; j < n; ++j) {
            free(res[i][j]);
        }
        free(res[i]);
    }
    free(res);

    return 0;
}
