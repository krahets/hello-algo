/**
 * File: hanota.dart
 * Created Time: 2023-08-10
 * Author: liuyuxin (gvenusleo@gmail.com)
 */

/* Move one disk */
void move(List<int> src, List<int> tar) {
  // Take a disk from the top of src
  int pan = src.removeLast();
  // Place the disk on top of tar
  tar.add(pan);
}

/* Solve Tower of Hanoi subproblem f(i) */
void dfs(int i, List<int> src, List<int> buf, List<int> tar) {
  // If there are no disks to move, return immediately
  if (i <= 0) {
    return;
  }
  // If only one disk needs to be moved, move it directly from src to tar
  if (i == 1) {
    move(src, tar);
    return;
  }
  // Subproblem f(i-1): move the top i-1 disks from src to buf using tar
  dfs(i - 1, src, tar, buf);
  // Subproblem f(1): move the top disk from src to tar
  move(src, tar);
  // Subproblem f(i-1): move the top i-1 disks from buf to tar using src
  dfs(i - 1, buf, src, tar);
}

/* Solve the Tower of Hanoi */
void solveHanota(List<int> A, List<int> B, List<int> C) {
  int n = A.length;
  // Move the top n disks from A to C using B
  dfs(n, A, B, C);
}

/* Driver code */
void main() {
  // The end of the list is the top of the peg
  List<int> A = [5, 4, 3, 2, 1];
  List<int> B = [];
  List<int> C = [];
  print("Initial state:");
  print("A = $A");
  print("B = $B");
  print("C = $C");

  solveHanota(A, B, C);

  print("After moving the disks:");
  print("A = $A");
  print("B = $B");
  print("C = $C");
}
