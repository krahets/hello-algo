/**
 * File: n_queens.cs
 * Created Time: 2023-05-04
 * Author: hpstory (hpstory1024@163.com)
 */

namespace hello_algo.chapter_backtracking;

public class n_queens {
    /* 백트래킹: n-퀸 */
    void Backtrack(int row, int n, List<List<string>> state, List<List<List<string>>> res,
            bool[] cols, bool[] diags1, bool[] diags2) {
        // 모든 행에 퀸을 놓으면 해를 기록한다
        if (row == n) {
            List<List<string>> copyState = [];
            foreach (List<string> sRow in state) {
                copyState.Add(new List<string>(sRow));
            }
            res.Add(copyState);
            return;
        }
        // 모든 열을 순회한다
        for (int col = 0; col < n; col++) {
            // 이 칸이 속한 주대각선과 부대각선의 번호를 구한다
            int diag1 = row - col + n - 1;
            int diag2 = row + col;
            // 가지치기: 이 칸과 같은 열, 주대각선, 부대각선에 퀸이 있으면 건너뛴다
            if (!cols[col] && !diags1[diag1] && !diags2[diag2]) {
                // 시도: 이 칸에 퀸을 놓는다
                state[row][col] = "Q";
                cols[col] = diags1[diag1] = diags2[diag2] = true;
                // 다음 행에 퀸을 놓는다
                Backtrack(row + 1, n, state, res, cols, diags1, diags2);
                // 되돌리기: 이 칸을 다시 비운다
                state[row][col] = "#";
                cols[col] = diags1[diag1] = diags2[diag2] = false;
            }
        }
    }

    /* n-퀸 문제 풀기 */
    List<List<List<string>>> NQueens(int n) {
        // 빈 체스판에는 퀸을 하나도 놓지 않는 한 가지 방법만 있다
        if (n == 0)
            return [[]];
        // n*n 크기의 체스판을 초기화한다. 'Q'는 퀸, '#'은 빈칸이다
        List<List<string>> state = [];
        for (int i = 0; i < n; i++) {
            List<string> row = [];
            for (int j = 0; j < n; j++) {
                row.Add("#");
            }
            state.Add(row);
        }
        bool[] cols = new bool[n]; // 각 열에 퀸이 있는지 기록한다
        bool[] diags1 = new bool[2 * n - 1]; // 각 주대각선에 퀸이 있는지 기록한다
        bool[] diags2 = new bool[2 * n - 1]; // 각 부대각선에 퀸이 있는지 기록한다
        List<List<List<string>>> res = [];

        Backtrack(0, n, state, res, cols, diags1, diags2);

        return res;
    }

    [Test]
    public void Test() {
        int n = 4;
        List<List<List<string>>> res = NQueens(n);

        Console.WriteLine("입력 체스판의 한 변의 길이: " + n);
        Console.WriteLine("퀸 배치 방법은 총 " + res.Count + " 가지");
        foreach (List<List<string>> state in res) {
            Console.WriteLine("--------------------");
            foreach (List<string> row in state) {
                PrintUtil.PrintList(row);
            }
        }
    }
}
