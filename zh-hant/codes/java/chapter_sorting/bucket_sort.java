/**
 * File: bucket_sort.java
 * Created Time: 2023-03-17
 * Author: krahets (krahets@163.com)
 */

package chapter_sorting;

import java.util.*;

public class bucket_sort {
    /* 桶排序 */
    static void bucketSort(float[] nums) {
        if (nums.length < 2)
            return;
        // 初始化 k = n/2 個桶，預期每個桶會分到 2 個元素
        int k = nums.length / 2;
        List<List<Float>> buckets = new ArrayList<>();
        for (int i = 0; i < k; i++) {
            buckets.add(new ArrayList<>());
        }
        // 1. 將陣列元素分配到各個桶中
        for (float num : nums) {
            // 輸入資料的範圍為 [0, 1)，以 num * k 對應到索引範圍 [0, k-1]
            int i = (int) (num * k);
            // 將 num 加入編號為 i 的桶
            buckets.get(i).add(num);
        }
        // 2. 分別將每個桶內的元素排序
        for (List<Float> bucket : buckets) {
            // 使用內建排序函式，也可以改用其他排序演算法
            Collections.sort(bucket);
        }
        // 3. 依序走訪各桶並合併結果
        int i = 0;
        for (List<Float> bucket : buckets) {
            for (float num : bucket) {
                nums[i++] = num;
            }
        }
    }

    public static void main(String[] args) {
        // 假設輸入資料為浮點數，範圍為 [0, 1)
        float[] nums = { 0.49f, 0.96f, 0.82f, 0.09f, 0.57f, 0.43f, 0.91f, 0.75f, 0.15f, 0.37f };
        bucketSort(nums);
        System.out.println("桶排序完成後 nums = " + Arrays.toString(nums));
    }
}
