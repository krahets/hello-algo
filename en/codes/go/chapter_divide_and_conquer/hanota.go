// File: hanota.go
// Created Time: 2023-07-21
// Author: hongyun-robot (1836017030@qq.com)

package chapter_divide_and_conquer

import "container/list"

/* Move one disk */
func move(src, tar *list.List) {
	// Take a disk from the top of src
	pan := src.Back()
	// Place the disk on top of tar
	tar.PushBack(pan.Value)
	// Remove the top disk from src
	src.Remove(pan)
}

/* Solve Tower of Hanoi subproblem f(i) */
func dfsHanota(i int, src, buf, tar *list.List) {
	// If there are no disks to move, return immediately
	if i <= 0 {
		return
	}
	// If only one disk needs to be moved, move it directly from src to tar
	if i == 1 {
		move(src, tar)
		return
	}
	// Subproblem f(i-1): move the top i-1 disks from src to buf using tar
	dfsHanota(i-1, src, tar, buf)
	// Subproblem f(1): move the top disk from src to tar
	move(src, tar)
	// Subproblem f(i-1): move the top i-1 disks from buf to tar using src
	dfsHanota(i-1, buf, src, tar)
}

/* Solve the Tower of Hanoi */
func solveHanota(A, B, C *list.List) {
	n := A.Len()
	// Move the top n disks from A to C using B
	dfsHanota(n, A, B, C)
}
