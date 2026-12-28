/**
 * File: hashing_search.cpp
 * Created Time: 2022-11-25
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* 哈希查找（数组） */
int hashingSearchArray(const unordered_map<int, int> &map, int target) {
    // 哈希表的 key: 目标元素，value: 索引
    // 若哈希表中无此 key ，返回 -1
    auto iter = map.find(target);
    if (iter == map.end())
        return -1;
    return iter->second;
}

/* 哈希查找（链表） */
ListNode *hashingSearchLinkedList(const unordered_map<int, ListNode *> &map, int target) {
    // 哈希表的 key: 目标节点值，value: 节点对象
    // 若哈希表中无此 key ，返回 nullptr
    auto iter = map.find(target);
    if (iter == map.end())
        return nullptr;
    return iter->second;
}

/* Driver Code */
int main() {
    int target = 3;

    /* 哈希查找（数组） */
    vector<int> nums = {1, 5, 3, 2, 4, 7, 5, 9, 10, 8};
    // 初始化哈希表
    unordered_map<int, int> map;
    for (int i = 0; i < nums.size(); i++) {
        map[nums[i]] = i; // key: 元素，value: 索引
    }
    int index = hashingSearchArray(map, target);
    cout << "目标元素 3 的索引 = " << index << endl;

    /* 哈希查找（链表） */
    ListNode *head = vecToLinkedList(nums);
    // 初始化哈希表
    unordered_map<int, ListNode *> map1;
    for (ListNode *cur = head; cur != nullptr; cur = cur->next) {
        map1[cur->val] = cur; // key: 节点值，value: 节点
    }
    ListNode *node = hashingSearchLinkedList(map1, target);
    cout << "目标节点值 3 的对应节点对象为 " << node << endl;

    freeMemoryLinkedList(head);
    return 0;
}
