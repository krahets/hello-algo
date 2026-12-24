/**
 * File: top_k.c
 * Created Time: 2023-10-26
 * Author: krahets (krahets163.com)
 */

#include "../utils/common.h"

/* Sift down from node i */
void siftDownMin(int *heap, int size, int i) {
    while (i < size / 2) {
        // Choose the smaller child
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

/* Find the k largest elements in an array using a heap */
int *topKHeap(int *nums, int sizeNums, int k) {
    if (k == 0)
        return NULL;
    // Build a min-heap from the first k elements
    int *heap = malloc(k * sizeof(int));
    if (heap == NULL)
        exit(EXIT_FAILURE);
    memcpy(heap, nums, k * sizeof(int));
    for (int i = k / 2 - 1; i >= 0; i--) {
        siftDownMin(heap, k, i);
    }
    // Starting with element k+1, keep the heap size at k
    for (int i = k; i < sizeNums; i++) {
        // If the current element is larger than the root, replace the root and sift down
        if (nums[i] > heap[0]) {
            heap[0] = nums[i];
            siftDownMin(heap, k, 0);
        }
    }
    return heap;
}

/* Driver code */
int main() {
    int nums[] = {1, 7, 6, 3, 2};
    int k = 3;
    int sizeNums = sizeof(nums) / sizeof(nums[0]);

    int *res = topKHeap(nums, sizeNums, k);
    printf("The %d largest elements are: ", k);
    printArray(res, k);

    free(res);
    return 0;
}
