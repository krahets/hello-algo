/*
 * File: n_queens.rs
 * Created Time: 2023-07-15
 * Author: codingonion (coderonion@gmail.com)
 */

/* 백트래킹: n-퀸 */
fn backtrack(
    row: usize,
    n: usize,
    state: &mut Vec<Vec<String>>,
    res: &mut Vec<Vec<Vec<String>>>,
    cols: &mut [bool],
    diags1: &mut [bool],
    diags2: &mut [bool],
) {
    // 모든 행에 퀸을 놓으면 해를 기록한다
    if row == n {
        res.push(state.clone());
        return;
    }
    // 모든 열을 순회한다
    for col in 0..n {
        // 이 칸이 속한 주대각선과 부대각선의 번호를 구한다
        let diag1 = row + n - 1 - col;
        let diag2 = row + col;
        // 가지치기: 이 칸과 같은 열, 주대각선, 부대각선에 퀸이 있으면 건너뛴다
        if !cols[col] && !diags1[diag1] && !diags2[diag2] {
            // 시도: 이 칸에 퀸을 놓는다
            state[row][col] = "Q".into();
            (cols[col], diags1[diag1], diags2[diag2]) = (true, true, true);
            // 다음 행에 퀸을 놓는다
            backtrack(row + 1, n, state, res, cols, diags1, diags2);
            // 되돌리기: 이 칸을 다시 비운다
            state[row][col] = "#".into();
            (cols[col], diags1[diag1], diags2[diag2]) = (false, false, false);
        }
    }
}

/* n-퀸 문제 풀기 */
fn n_queens(n: usize) -> Vec<Vec<Vec<String>>> {
    // 빈 체스판에는 퀸을 하나도 놓지 않는 한 가지 방법만 있다
    if n == 0 {
        return vec![vec![]];
    }
    // n*n 크기의 체스판을 초기화한다. 'Q'는 퀸, '#'은 빈칸이다
    let mut state: Vec<Vec<String>> = vec![vec!["#".to_string(); n]; n];
    let mut cols = vec![false; n]; // 각 열에 퀸이 있는지 기록한다
    let mut diags1 = vec![false; 2 * n - 1]; // 각 주대각선에 퀸이 있는지 기록한다
    let mut diags2 = vec![false; 2 * n - 1]; // 각 부대각선에 퀸이 있는지 기록한다
    let mut res: Vec<Vec<Vec<String>>> = Vec::new();

    backtrack(
        0,
        n,
        &mut state,
        &mut res,
        &mut cols,
        &mut diags1,
        &mut diags2,
    );

    res
}

/* 실행 코드 */
pub fn main() {
    let n: usize = 4;
    let res = n_queens(n);

    println!("입력 체스판의 한 변의 길이: {n}");
    println!("퀸 배치 방법은 총 {}가지", res.len());
    for state in res.iter() {
        println!("--------------------");
        for row in state.iter() {
            println!("{:?}", row);
        }
    }
}
