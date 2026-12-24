/**
 * File: top_k.c
 * Created Time: 2023-10-26
 * Author: krahets (krahets163.com)
 */

#include "../utils/common.h"

/* 노드 i부터 위에서 아래로 힙 복구 */
void siftDownMin(int *heap, int size, int i) {
    while (i < size / 2) {
        // 두 자식 중 값이 더 작은 노드 선택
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

/* 힙을 이용해 배열에서 가장 큰 원소 k개를 찾는 함수 */
int *topKHeap(int *nums, int sizeNums, int k) {
    if (k == 0)
        return NULL;
    // 처음 k개 원소로 최소 힙 구성
    int *heap = malloc(k * sizeof(int));
    if (heap == NULL)
        exit(EXIT_FAILURE);
    memcpy(heap, nums, k * sizeof(int));
    for (int i = k / 2 - 1; i >= 0; i--) {
        siftDownMin(heap, k, i);
    }
    // k+1번째 원소부터 힙의 크기를 k로 유지
    for (int i = k; i < sizeNums; i++) {
        // 현재 원소가 루트보다 크면 루트를 교체하고 아래로 내려가며 힙 복구
        if (nums[i] > heap[0]) {
            heap[0] = nums[i];
            siftDownMin(heap, k, 0);
        }
    }
    return heap;
}

/* 실행 예제 */
int main() {
    int nums[] = {1, 7, 6, 3, 2};
    int k = 3;
    int sizeNums = sizeof(nums) / sizeof(nums[0]);

    int *res = topKHeap(nums, sizeNums, k);
    printf("가장 큰 원소 %d개: ", k);
    printArray(res, k);

    free(res);
    return 0;
}
