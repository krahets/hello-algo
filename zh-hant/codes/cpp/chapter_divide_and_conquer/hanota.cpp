/**
 * File: hanota.cpp
 * Created Time: 2023-07-17
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* 移動一個圓盤 */
void move(vector<int> &src, vector<int> &tar) {
    // 從 src 頂端取出一個圓盤
    int pan = src.back();
    src.pop_back();
    // 將圓盤放到 tar 頂端
    tar.push_back(pan);
}

/* 求解河內塔問題 f(i) */
void dfs(int i, vector<int> &src, vector<int> &buf, vector<int> &tar) {
    // 若沒有圓盤需要移動，直接返回
    if (i <= 0) {
        return;
    }
    // 若只需移動一個圓盤，直接將它從 src 移到 tar
    if (i == 1) {
        move(src, tar);
        return;
    }
    // 子問題 f(i-1)：藉助 tar，將 src 頂端的 i-1 個圓盤移到 buf
    dfs(i - 1, src, tar, buf);
    // 子問題 f(1)：將 src 頂端的圓盤移到 tar
    move(src, tar);
    // 子問題 f(i-1)：藉助 src，將 buf 頂端的 i-1 個圓盤移到 tar
    dfs(i - 1, buf, src, tar);
}

/* 求解河內塔問題 */
void solveHanota(vector<int> &A, vector<int> &B, vector<int> &C) {
    int n = A.size();
    // 藉助 B，將 A 頂端的 n 個圓盤移到 C
    dfs(n, A, B, C);
}

/* 主程式 */
int main() {
    // 串列尾端對應柱子頂端
    vector<int> A = {5, 4, 3, 2, 1};
    vector<int> B = {};
    vector<int> C = {};

    cout << "初始狀態：\n";
    cout << "A =";
    printVector(A);
    cout << "B =";
    printVector(B);
    cout << "C =";
    printVector(C);

    solveHanota(A, B, C);

    cout << "圓盤移動完成後：\n";
    cout << "A =";
    printVector(A);
    cout << "B =";
    printVector(B);
    cout << "C =";
    printVector(C);

    return 0;
}
