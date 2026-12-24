/**
 * File: top_k.java
 * Created Time: 2023-06-12
 * Author: krahets (krahets@163.com)
 */

package chapter_heap;

import utils.*;
import java.util.*;

public class top_k {
    /* ヒープを使って配列の上位 k 個の要素を求める */
    static Queue<Integer> topKHeap(int[] nums, int k) {
        // 最小ヒープを初期化する
        Queue<Integer> heap = new PriorityQueue<Integer>();
        if (k == 0)
            return heap;
        // 配列の先頭 k 個の要素をヒープに入れる
        for (int i = 0; i < k; i++) {
            heap.offer(nums[i]);
        }
        // k+1 番目の要素からはヒープのサイズを k に保つ
        for (int i = k; i < nums.length; i++) {
            // 現在の要素が根の要素より大きければ、根の要素を取り出して現在の要素を挿入する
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
        System.out.println("上位 " + k + " 個の要素：");
        PrintUtil.printHeap(res);
    }
}
