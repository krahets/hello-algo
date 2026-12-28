/**
 * File: hashing_search.cpp
 * Created Time: 2022-11-25
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* ハッシュ探索（配列） */
int hashingSearchArray(const unordered_map<int, int> &map, int target) {
    // ハッシュテーブルのキーは目標の要素、値はインデックス
    // このキーがハッシュテーブルになければ -1 を返す
    auto iter = map.find(target);
    if (iter == map.end())
        return -1;
    return iter->second;
}

/* ハッシュ探索（連結リスト） */
ListNode *hashingSearchLinkedList(const unordered_map<int, ListNode *> &map, int target) {
    // ハッシュテーブルのキーは目標ノードの値、値はノードオブジェクト
    // このキーがハッシュテーブルになければ nullptr を返す
    auto iter = map.find(target);
    if (iter == map.end())
        return nullptr;
    return iter->second;
}

/* 実行例 */
int main() {
    int target = 3;

    /* ハッシュ探索（配列） */
    vector<int> nums = {1, 5, 3, 2, 4, 7, 5, 9, 10, 8};
    // ハッシュテーブルを初期化する
    unordered_map<int, int> map;
    for (int i = 0; i < nums.size(); i++) {
        map[nums[i]] = i; // キーは要素、値はインデックス
    }
    int index = hashingSearchArray(map, target);
    cout << "目標値 3 のインデックス = " << index << endl;

    /* ハッシュ探索（連結リスト） */
    ListNode *head = vecToLinkedList(nums);
    // ハッシュテーブルを初期化する
    unordered_map<int, ListNode *> map1;
    for (ListNode *cur = head; cur != nullptr; cur = cur->next) {
        map1[cur->val] = cur; // キーはノードの値、値はノード
    }
    ListNode *node = hashingSearchLinkedList(map1, target);
    cout << "目標値 3 に対応するノードオブジェクトは " << node << endl;

    freeMemoryLinkedList(head);
    return 0;
}
