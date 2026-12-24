/**
 * File: top_k.c
 * Created Time: 2023-10-26
 * Author: krahets (krahets163.com)
 */

#include "../utils/common.h"

/* ノード i から下に向かってヒープ化する */
void siftDownMin(int *heap, int size, int i) {
    while (i < size / 2) {
        // 値の小さい方の子ノードを選ぶ
        int child = 2 * i + 1;
        if (child + 1 < size && heap[child + 1] < heap[child])
            child++;
        if (heap[i] <= heap[child])
            break;
        int temp = heap[i];
        heap[i] = heap[child];
        heap[child] = temp;
        i = child;
    }
}

/* ヒープを使って配列の上位 k 個の要素を求める関数 */
int *topKHeap(int *nums, int sizeNums, int k) {
    if (k == 0)
        return NULL;
    // 先頭の k 個の要素から最小ヒープを構築する
    int *heap = malloc(k * sizeof(int));
    if (heap == NULL)
        exit(EXIT_FAILURE);
    memcpy(heap, nums, k * sizeof(int));
    for (int i = k / 2 - 1; i >= 0; i--) {
        siftDownMin(heap, k, i);
    }
    // k+1 番目の要素からはヒープのサイズを k に保つ
    for (int i = k; i < sizeNums; i++) {
        // 現在の要素が根の要素より大きければ、根を置き換えて下に向かってヒープ化する
        if (nums[i] > heap[0]) {
            heap[0] = nums[i];
            siftDownMin(heap, k, 0);
        }
    }
    return heap;
}

/* 実行例 */
int main() {
    int nums[] = {1, 7, 6, 3, 2};
    int k = 3;
    int sizeNums = sizeof(nums) / sizeof(nums[0]);

    int *res = topKHeap(nums, sizeNums, k);
    printf("上位 %d 個の要素： ", k);
    printArray(res, k);

    free(res);
    return 0;
}
