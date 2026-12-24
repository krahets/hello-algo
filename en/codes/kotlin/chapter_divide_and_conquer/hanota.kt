/**
 * File: hanota.kt
 * Created Time: 2024-01-25
 * Author: curtishd (1023632660@qq.com)
 */

package chapter_divide_and_conquer.hanota

/* Move one disk */
fun move(src: MutableList<Int>, tar: MutableList<Int>) {
    // Take a disk from the top of src
    val pan = src.removeAt(src.size - 1)
    // Place the disk on top of tar
    tar.add(pan)
}

/* Solve Tower of Hanoi subproblem f(i) */
fun dfs(i: Int, src: MutableList<Int>, buf: MutableList<Int>, tar: MutableList<Int>) {
    // If there are no disks to move, return immediately
    if (i <= 0) {
        return
    }
    // If only one disk needs to be moved, move it directly from src to tar
    if (i == 1) {
        move(src, tar)
        return
    }
    // Subproblem f(i-1): move the top i-1 disks from src to buf using tar
    dfs(i - 1, src, tar, buf)
    // Subproblem f(1): move the top disk from src to tar
    move(src, tar)
    // Subproblem f(i-1): move the top i-1 disks from buf to tar using src
    dfs(i - 1, buf, src, tar)
}

/* Solve the Tower of Hanoi */
fun solveHanota(A: MutableList<Int>, B: MutableList<Int>, C: MutableList<Int>) {
    val n = A.size
    // Move the top n disks from A to C using B
    dfs(n, A, B, C)
}

/* Driver code */
fun main() {
    // The end of the list is the top of the peg
    val A = mutableListOf(5, 4, 3, 2, 1)
    val B = mutableListOf<Int>()
    val C = mutableListOf<Int>()
    println("Initial state:")
    println("A = $A")
    println("B = $B")
    println("C = $C")

    solveHanota(A, B, C)

    println("After moving the disks:")
    println("A = $A")
    println("B = $B")
    println("C = $C")
}