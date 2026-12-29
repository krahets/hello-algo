/**
 * File: radix_sort.ts
 * Created Time: 2023-04-08
 * Author: Justin (xiefahit@gmail.com)
 */

/* Get digit k of num, where exp = 10^(k-1) */
function digit(num: number, exp: number): number {
    // Passing exp instead of k avoids repeating the costly exponentiation here
    return Math.floor(num / exp) % 10;
}

/* Counting sort by digit k of each element in nums */
function countingSortDigit(nums: number[], exp: number): void {
    // Decimal digits range from 0 to 9, so the bucket array needs 10 entries
    const counter = new Array(10).fill(0);
    const n = nums.length;
    // Count the occurrences of digits 0 through 9
    for (let i = 0; i < n; i++) {
        const d = digit(nums[i], exp); // Let d be digit k of nums[i]
        counter[d]++; // Count this occurrence of digit d
    }
    // Compute prefix sums to convert counts into array positions
    for (let i = 1; i < 10; i++) {
        counter[i] += counter[i - 1];
    }
    // Traverse backward and use the bucket counts to place each element in res
    const res = new Array(n).fill(0);
    for (let i = n - 1; i >= 0; i--) {
        const d = digit(nums[i], exp);
        const j = counter[d] - 1; // Get the array index j for d
        res[j] = nums[i]; // Place the current element at index j
        counter[d]--; // Decrement the count for d by 1
    }
    // Copy the result back into nums
    for (let i = 0; i < n; i++) {
        nums[i] = res[i];
    }
}

/* Radix sort */
function radixSort(nums: number[]): void {
    // Find the largest element to determine the maximum number of digits
    let m: number = 0;
    for (const num of nums) {
        m = Math.max(m, num);
    }
    // Work from the least significant digit to the most significant
    for (let exp = 1; exp <= m; exp *= 10) {
        // Apply counting sort to the array elements by digit k
        // k = 1 -> exp = 1
        // k = 2 -> exp = 10
        // Here exp = 10^(k-1)
        countingSortDigit(nums, exp);
    }
}

/* Driver Code */
const nums = [
    10546151, 35663510, 42865989, 34862445, 81883077, 88906420, 72429244,
    30524779, 82060337, 63832996,
];
radixSort(nums);
console.log('After radix sort, nums =', nums);

export {};
