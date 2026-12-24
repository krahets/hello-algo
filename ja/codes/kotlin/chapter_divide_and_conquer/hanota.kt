/**
 * File: hanota.kt
 * Created Time: 2024-01-25
 * Author: curtishd (1023632660@qq.com)
 */

package chapter_divide_and_conquer.hanota

/* 円盤を 1 枚移す */
fun move(src: MutableList<Int>, tar: MutableList<Int>) {
    // src の一番上から円盤を 1 枚取り出す
    val pan = src.removeAt(src.size - 1)
    // 円盤を tar の一番上に置く
    tar.add(pan)
}

/* ハノイの塔の問題 f(i) を解く */
fun dfs(i: Int, src: MutableList<Int>, buf: MutableList<Int>, tar: MutableList<Int>) {
    // 移す円盤がなければ、そのまま戻る
    if (i <= 0) {
        return
    }
    // 移す円盤が 1 枚なら、src から tar に直接移す
    if (i == 1) {
        move(src, tar)
        return
    }
    // 部分問題 f(i-1)：src の上から i-1 枚を tar を使って buf に移す
    dfs(i - 1, src, tar, buf)
    // 部分問題 f(1)：src の一番上の円盤を tar に移す
    move(src, tar)
    // 部分問題 f(i-1)：buf の上から i-1 枚を src を使って tar に移す
    dfs(i - 1, buf, src, tar)
}

/* ハノイの塔を解く */
fun solveHanota(A: MutableList<Int>, B: MutableList<Int>, C: MutableList<Int>) {
    val n = A.size
    // A の上から n 枚の円盤を B を使って C に移す
    dfs(n, A, B, C)
}

/* 実行例 */
fun main() {
    // リストの末尾が棒の一番上に対応する
    val A = mutableListOf(5, 4, 3, 2, 1)
    val B = mutableListOf<Int>()
    val C = mutableListOf<Int>()
    println("初期状態：")
    println("A = $A")
    println("B = $B")
    println("C = $C")

    solveHanota(A, B, C)

    println("円盤をすべて移した後：")
    println("A = $A")
    println("B = $B")
    println("C = $C")
}