/**
 * File: top_k.c
 * Created Time: 2023-10-26
 * Author: krahets (krahets163.com)
 */

#include "../utils/common.h"

/* 從節點 i 開始向下調整堆積 */
void siftDownMin(int *heap, int size, int i) {
    while (i < size / 2) {
        // 選出值較小的子節點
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

/* 以堆積找出陣列中最大 k 個元素的函式 */
int *topKHeap(int *nums, int sizeNums, int k) {
    if (k == 0)
        return NULL;
    // 用前 k 個元素建立最小堆積
    int *heap = malloc(k * sizeof(int));
    if (heap == NULL)
        exit(EXIT_FAILURE);
    memcpy(heap, nums, k * sizeof(int));
    for (int i = k / 2 - 1; i >= 0; i--) {
        siftDownMin(heap, k, i);
    }
    // 從第 k+1 個元素開始，讓堆積大小維持在 k
    for (int i = k; i < sizeNums; i++) {
        // 若目前元素大於堆積頂端元素，就替換頂端元素並向下調整堆積
        if (nums[i] > heap[0]) {
            heap[0] = nums[i];
            siftDownMin(heap, k, 0);
        }
    }
    return heap;
}

/* Driver Code */
int main() {
    int nums[] = {1, 7, 6, 3, 2};
    int k = 3;
    int sizeNums = sizeof(nums) / sizeof(nums[0]);

    int *res = topKHeap(nums, sizeNums, k);
    printf("最大的 %d 個元素為： ", k);
    printArray(res, k);

    free(res);
    return 0;
}
