/**
 * File : n_queens.c
 * Created Time: 2023-09-25
 * Author : lucas (superrat6@gmail.com)
 */

#include "../utils/common.h"

/* Board size limit and list of solutions */
#define MAX_SIZE 100

typedef struct {
    char ***boards;
    size_t size;
    size_t capacity;
} Solutions;

/* Backtracking: n-queens */
void backtrack(int row, int n, char state[MAX_SIZE][MAX_SIZE + 1], Solutions *res,
               bool cols[MAX_SIZE], bool diags1[2 * MAX_SIZE - 1], bool diags2[2 * MAX_SIZE - 1]) {
    // Record the solution once every row has a queen
    if (row == n) {
        // Double the capacity when the result array is full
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
    // Try each column
    for (int col = 0; col < n; col++) {
        // Find the two diagonals through this square
        int diag1 = row - col + n - 1;
        int diag2 = row + col;
        // Prune if the column or either diagonal already has a queen
        if (!cols[col] && !diags1[diag1] && !diags2[diag2]) {
            // Try placing a queen on this square
            state[row][col] = 'Q';
            cols[col] = diags1[diag1] = diags2[diag2] = true;
            // Place a queen in the next row
            backtrack(row + 1, n, state, res, cols, diags1, diags2);
            // Backtrack: clear this square
            state[row][col] = '#';
            cols[col] = diags1[diag1] = diags2[diag2] = false;
        }
    }
}

/* Solve the n-queens problem */
char ***nQueens(int n, size_t *returnSize) {
    *returnSize = 0;
    if (n < 0 || n > MAX_SIZE)
        return NULL;
    char state[MAX_SIZE][MAX_SIZE + 1];
    // Set up an n-by-n board with 'Q' for a queen and '#' for an empty square
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            state[i][j] = '#';
        }
        state[i][n] = '\0';
    }
    bool cols[MAX_SIZE] = {false};           // Track occupied columns
    bool diags1[2 * MAX_SIZE - 1] = {false}; // Track occupied main diagonals
    bool diags2[2 * MAX_SIZE - 1] = {false}; // Track occupied secondary diagonals

    Solutions res = {0};
    backtrack(0, n, state, &res, cols, diags1, diags2);
    *returnSize = res.size;
    return res.boards;
}

/* Driver code */
int main() {
    int n = 4;
    size_t returnSize;
    char ***res = nQueens(n, &returnSize);

    printf("Board side length: %d\n", n);
    printf("Number of queen arrangements: %zu\n", returnSize);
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

    // Free the memory
    for (size_t i = 0; i < returnSize; ++i) {
        for (int j = 0; j < n; ++j) {
            free(res[i][j]);
        }
        free(res[i]);
    }
    free(res);

    return 0;
}
