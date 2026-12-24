// File: n_queens.go
// Created Time: 2023-05-09
// Author: Reanon (793584285@qq.com)

package chapter_backtracking

/* Backtracking: n-queens */
func backtrack(row, n int, state *[][]string, res *[][][]string, cols, diags1, diags2 *[]bool) {
	// Record the solution once every row has a queen
	if row == n {
		newState := make([][]string, len(*state))
		for i, _ := range newState {
			newState[i] = make([]string, len((*state)[0]))
			copy(newState[i], (*state)[i])

		}
		*res = append(*res, newState)
		return
	}
	// Try each column
	for col := 0; col < n; col++ {
		// Find the two diagonals through this square
		diag1 := row - col + n - 1
		diag2 := row + col
		// Prune if the column or either diagonal already has a queen
		if !(*cols)[col] && !(*diags1)[diag1] && !(*diags2)[diag2] {
			// Try placing a queen on this square
			(*state)[row][col] = "Q"
			(*cols)[col], (*diags1)[diag1], (*diags2)[diag2] = true, true, true
			// Place a queen in the next row
			backtrack(row+1, n, state, res, cols, diags1, diags2)
			// Backtrack: clear this square
			(*state)[row][col] = "#"
			(*cols)[col], (*diags1)[diag1], (*diags2)[diag2] = false, false, false
		}
	}
}

/* Solve the n-queens problem */
func nQueens(n int) [][][]string {
	// An empty board has one solution: place no queens
	if n == 0 {
		return [][][]string{{}}
	}
	// Set up an n-by-n board with 'Q' for a queen and '#' for an empty square
	state := make([][]string, n)
	for i := 0; i < n; i++ {
		row := make([]string, n)
		for i := 0; i < n; i++ {
			row[i] = "#"
		}
		state[i] = row
	}
	// Track occupied columns
	cols := make([]bool, n)
	diags1 := make([]bool, 2*n-1)
	diags2 := make([]bool, 2*n-1)
	res := make([][][]string, 0)
	backtrack(0, n, &state, &res, &cols, &diags1, &diags2)
	return res
}
