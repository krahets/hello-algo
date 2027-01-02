/**
* File: binary_search_edge.cs
* Created Time: 2023-08-06
* Author: hpstory (hpstory1024@163.com)
*/

namespace hello_algo.chapter_searching;

public class binary_search_edge {
    /* 二分查找最左一个 target */
    int BinarySearchLeftEdge(int[] nums, int target) {
        // 等价于查找 target 的插入点
        int i = binary_search_insertion.BinarySearchInsertion(nums, target);
        // 未找到 target ，返回 -1
        if (i == nums.Length || nums[i] != target) {
            return -1;
        }
        // 找到 target ，返回索引 i
        return i;
    }

    /* 二分查找最右一个 target */
    int BinarySearchRightEdge(int[] nums, int target) {
        // 转化为查找最左一个 target + 1
        // 当 target 为 int.MaxValue 时，数组中没有更大的元素，直接取数组末尾的插入点
        int i = target == int.MaxValue
            ? nums.Length
            : binary_search_insertion.BinarySearchInsertion(nums, target + 1);
        // j 指向最右一个 target ，i 指向首个大于 target 的元素
        int j = i - 1;
        // 未找到 target ，返回 -1
        if (j == -1 || nums[j] != target) {
            return -1;
        }
        // 找到 target ，返回索引 j
        return j;
    }

    [Test]
    public void TestRightEdgeAtIntMaxValue() {
        Assert.That(BinarySearchRightEdge([1, int.MaxValue, int.MaxValue], int.MaxValue), Is.EqualTo(2));
        Assert.That(BinarySearchRightEdge([int.MaxValue], int.MaxValue), Is.EqualTo(0));
        Assert.That(BinarySearchRightEdge([1, 2], int.MaxValue), Is.EqualTo(-1));
        Assert.That(BinarySearchRightEdge([], int.MaxValue), Is.EqualTo(-1));
    }

    [Test]
    public void Test() {
        // 包含重复元素的数组
        int[] nums = [1, 3, 6, 6, 6, 6, 6, 10, 12, 15];
        Console.WriteLine("\n数组 nums = " + nums.PrintList());

        // 二分查找左边界和右边界
        foreach (int target in new int[] { 6, 7 }) {
            int index = BinarySearchLeftEdge(nums, target);
            Console.WriteLine("最左一个元素 " + target + " 的索引为 " + index);
            index = BinarySearchRightEdge(nums, target);
            Console.WriteLine("最右一个元素 " + target + " 的索引为 " + index);
        }
    }
}
