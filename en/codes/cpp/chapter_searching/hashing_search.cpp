/**
 * File: hashing_search.cpp
 * Created Time: 2022-11-25
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* Hash lookup in an array */
int hashingSearchArray(const unordered_map<int, int> &map, int target) {
    // Hash table key: target element, value: index
    // Return -1 if the key is absent
    auto iter = map.find(target);
    if (iter == map.end())
        return -1;
    return iter->second;
}

/* Hash lookup in a linked list */
ListNode *hashingSearchLinkedList(const unordered_map<int, ListNode *> &map, int target) {
    // Hash table key: target node value, value: node object
    // Return nullptr if the key is absent
    auto iter = map.find(target);
    if (iter == map.end())
        return nullptr;
    return iter->second;
}

/* Driver code */
int main() {
    int target = 3;

    /* Hash lookup in an array */
    vector<int> nums = {1, 5, 3, 2, 4, 7, 5, 9, 10, 8};
    // Initialize the hash table
    unordered_map<int, int> map;
    for (int i = 0; i < nums.size(); i++) {
        map[nums[i]] = i; // key: element, value: index
    }
    int index = hashingSearchArray(map, target);
    cout << "Index of target 3 = " << index << endl;

    /* Hash lookup in a linked list */
    ListNode *head = vecToLinkedList(nums);
    // Initialize the hash table
    unordered_map<int, ListNode *> map1;
    for (ListNode *cur = head; cur != nullptr; cur = cur->next) {
        map1[cur->val] = cur; // key: node value, value: node
    }
    ListNode *node = hashingSearchLinkedList(map1, target);
    cout << "Node object for target value 3 = " << node << endl;

    freeMemoryLinkedList(head);
    return 0;
}
