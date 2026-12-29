/**
 * File: two_sum.cpp
 * Created Time: 2022-11-25
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* 方法 1：総当たり */
vector<int> twoSumBruteForce(vector<int> &nums, int target) {
    int size = nums.size();
    // 二重ループの時間計算量は O(n^2)
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (nums[i] + nums[j] == target)
                return {i, j};
        }
    }
    return {};
}

/* 方法 2：補助のハッシュテーブルを使う */
vector<int> twoSumHashTable(vector<int> &nums, int target) {
    int size = nums.size();
    // 補助のハッシュテーブルの空間計算量は O(n)
    unordered_map<int, int> dic;
    // 一重ループの時間計算量は O(n)
    for (int i = 0; i < size; i++) {
        auto iter = dic.find(target - nums[i]);
        if (iter != dic.end()) {
            return {iter->second, i};
        }
        dic.emplace(nums[i], i);
    }
    return {};
}

/* 実行例 */
int main() {
    // ======= テストケース =======
    vector<int> nums = {2, 7, 11, 15};
    int target = 13;

    // ====== 実行例 ======
    // 方法 1
    vector<int> res = twoSumBruteForce(nums, target);
    cout << "方法 1 の res = ";
    printVector(res);
    // 方法 2
    res = twoSumHashTable(nums, target);
    cout << "方法 2 の res = ";
    printVector(res);

    return 0;
}
