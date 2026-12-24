/**
 * File: top_k.c
 * Created Time: 2023-10-26
 * Author: krahets (krahets163.com)
 */

#include "../utils/common.h"

/* Просеивать вниз от узла i */
void siftDownMin(int *heap, int size, int i) {
    while (i < size / 2) {
        // Выбрать дочерний узел с меньшим значением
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

/* Функция поиска k наибольших элементов массива с помощью кучи */
int *topKHeap(int *nums, int sizeNums, int k) {
    if (k == 0)
        return NULL;
    // Построить мин-кучу из первых k элементов
    int *heap = malloc(k * sizeof(int));
    if (heap == NULL)
        exit(EXIT_FAILURE);
    memcpy(heap, nums, k * sizeof(int));
    for (int i = k / 2 - 1; i >= 0; i--) {
        siftDownMin(heap, k, i);
    }
    // Начиная с (k+1)-го элемента, поддерживать размер кучи равным k
    for (int i = k; i < sizeNums; i++) {
        // Если текущий элемент больше корня, заменить корень и выполнить просеивание вниз
        if (nums[i] > heap[0]) {
            heap[0] = nums[i];
            siftDownMin(heap, k, 0);
        }
    }
    return heap;
}

/* Пример использования */
int main() {
    int nums[] = {1, 7, 6, 3, 2};
    int k = 3;
    int sizeNums = sizeof(nums) / sizeof(nums[0]);

    int *res = topKHeap(nums, sizeNums, k);
    printf("Наибольшие элементы (всего %d): ", k);
    printArray(res, k);

    free(res);
    return 0;
}
