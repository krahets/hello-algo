/**
 * File: edit_distance.swift
 * Created Time: 2023-07-16
 * Author: nuomi1 (nuomi1@qq.com)
 */

/* 編集距離：全探索 */
func editDistanceDFS(s: [Unicode.Scalar], t: [Unicode.Scalar], i: Int, j: Int) -> Int {
    // s と t がともに空なら 0 を返す
    if i == 0, j == 0 {
        return 0
    }
    // s が空なら t の長さを返す
    if i == 0 {
        return j
    }
    // t が空なら s の長さを返す
    if j == 0 {
        return i
    }
    // 2 文字が等しければ、両方とも読み飛ばす
    if s[i - 1] == t[j - 1] {
        return editDistanceDFS(s: s, t: t, i: i - 1, j: j - 1)
    }
    // 最少編集回数 = 挿入・削除・置換の各場合の編集回数の最小値 + 1
    let insert = editDistanceDFS(s: s, t: t, i: i, j: j - 1)
    let delete = editDistanceDFS(s: s, t: t, i: i - 1, j: j)
    let replace = editDistanceDFS(s: s, t: t, i: i - 1, j: j - 1)
    // 最少編集回数を返す
    return min(min(insert, delete), replace) + 1
}

/* 編集距離：メモ化探索 */
func editDistanceDFSMem(s: [Unicode.Scalar], t: [Unicode.Scalar], mem: inout [[Int]], i: Int, j: Int) -> Int {
    // s と t がともに空なら 0 を返す
    if i == 0, j == 0 {
        return 0
    }
    // s が空なら t の長さを返す
    if i == 0 {
        return j
    }
    // t が空なら s の長さを返す
    if j == 0 {
        return i
    }
    // 記録済みなら、その値を返す
    if mem[i][j] != -1 {
        return mem[i][j]
    }
    // 2 文字が等しければ、両方とも読み飛ばす
    if s[i - 1] == t[j - 1] {
        return editDistanceDFSMem(s: s, t: t, mem: &mem, i: i - 1, j: j - 1)
    }
    // 最少編集回数 = 挿入・削除・置換の各場合の編集回数の最小値 + 1
    let insert = editDistanceDFSMem(s: s, t: t, mem: &mem, i: i, j: j - 1)
    let delete = editDistanceDFSMem(s: s, t: t, mem: &mem, i: i - 1, j: j)
    let replace = editDistanceDFSMem(s: s, t: t, mem: &mem, i: i - 1, j: j - 1)
    // 最少編集回数を記録して返す
    mem[i][j] = min(min(insert, delete), replace) + 1
    return mem[i][j]
}

/* 編集距離：動的計画法 */
func editDistanceDP(s: [Unicode.Scalar], t: [Unicode.Scalar]) -> Int {
    let n = s.count
    let m = t.count
    var dp = Array(repeating: Array(repeating: 0, count: m + 1), count: n + 1)
    // 状態遷移：先頭行と先頭列
    for i in 1 ..< (n + 1) {
        dp[i][0] = i
    }
    for j in 1 ..< (m + 1) {
        dp[0][j] = j
    }
    // 状態遷移：残りの行と列
    for i in 1 ..< (n + 1) {
        for j in 1 ..< (m + 1) {
            if s[i - 1] == t[j - 1] {
                // 2 文字が等しければ、両方とも読み飛ばす
                dp[i][j] = dp[i - 1][j - 1]
            } else {
                // 最少編集回数 = 挿入・削除・置換の各場合の編集回数の最小値 + 1
                dp[i][j] = min(min(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1
            }
        }
    }
    return dp[n][m]
}

/* 編集距離：使用メモリを削減した動的計画法 */
func editDistanceDPComp(s: [Unicode.Scalar], t: [Unicode.Scalar]) -> Int {
    let n = s.count
    let m = t.count
    var dp = Array(repeating: 0, count: m + 1)
    // 状態遷移：先頭行
    for j in 1 ..< (m + 1) {
        dp[j] = j
    }
    // 状態遷移：残りの行
    for i in 1 ..< (n + 1) {
        // 状態遷移：先頭列
        var leftup = dp[0] // dp[i-1, j-1] を一時保存する
        dp[0] = i
        // 状態遷移：残りの列
        for j in 1 ..< (m + 1) {
            let temp = dp[j]
            if s[i - 1] == t[j - 1] {
                // 2 文字が等しければ、両方とも読み飛ばす
                dp[j] = leftup
            } else {
                // 最少編集回数 = 挿入・削除・置換の各場合の編集回数の最小値 + 1
                dp[j] = min(min(dp[j - 1], dp[j]), leftup) + 1
            }
            leftup = temp // 次の反復で使う dp[i-1, j-1] に更新する
        }
    }
    return dp[m]
}

@main
enum EditDistance {
    /* 実行例 */
    static func main() {
        let source = "bag"
        let target = "pack"
        let s = Array(source.unicodeScalars)
        let t = Array(target.unicodeScalars)
        let n = s.count
        let m = t.count

        // 全探索
        var res = editDistanceDFS(s: s, t: t, i: n, j: m)
        print("文字列 \(source) を \(target) に変えるには最低 \(res) 回の編集が必要")

        // メモ化探索
        var mem = Array(repeating: Array(repeating: -1, count: m + 1), count: n + 1)
        res = editDistanceDFSMem(s: s, t: t, mem: &mem, i: n, j: m)
        print("文字列 \(source) を \(target) に変えるには最低 \(res) 回の編集が必要")

        // 動的計画法
        res = editDistanceDP(s: s, t: t)
        print("文字列 \(source) を \(target) に変えるには最低 \(res) 回の編集が必要")

        // 使用メモリを削減した動的計画法
        res = editDistanceDPComp(s: s, t: t)
        print("文字列 \(source) を \(target) に変えるには最低 \(res) 回の編集が必要")
    }
}
