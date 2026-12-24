/**
 * File: top_k.java
 * Created Time: 2023-06-12
 * Author: krahets (krahets@163.com)
 */

package chapter_heap;

import utils.*;
import java.util.*;

public class top_k {
    /* Найти k наибольших элементов массива с помощью кучи */
    static Queue<Integer> topKHeap(int[] nums, int k) {
        // Инициализировать мин-кучу
        Queue<Integer> heap = new PriorityQueue<Integer>();
        if (k == 0)
            return heap;
        // Добавить в кучу первые k элементов массива
        for (int i = 0; i < k; i++) {
            heap.offer(nums[i]);
        }
        // Начиная с (k+1)-го элемента, поддерживать размер кучи равным k
        for (int i = k; i < nums.length; i++) {
            // Если текущий элемент больше корня, извлечь корень и вставить текущий элемент
            if (nums[i] > heap.peek()) {
                heap.poll();
                heap.offer(nums[i]);
            }
        }
        return heap;
    }

    public static void main(String[] args) {
        int[] nums = { 1, 7, 6, 3, 2 };
        int k = 3;

        Queue<Integer> res = topKHeap(nums, k);
        System.out.println("При k = " + k + " наибольшие элементы:");
        PrintUtil.printHeap(res);
    }
}
