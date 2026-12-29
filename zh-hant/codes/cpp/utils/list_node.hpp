/**
 * File: list_node.hpp
 * Created Time: 2021-12-19
 * Author: krahets (krahets@163.com)
 */

#pragma once

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <vector>

using namespace std;

/* 鏈結串列節點 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {
    }
};

/* 釋放配置給鏈結串列的記憶體 */
inline void freeMemoryLinkedList(ListNode *cur) {
    // 釋放記憶體
    ListNode *pre;
    while (cur != nullptr) {
        pre = cur;
        cur = cur->next;
        delete pre;
    }
}

/* 鏈結串列負責釋放所有節點，演算法只借用節點指標 */
class LinkedList {
  private:
    unique_ptr<ListNode, decltype(&freeMemoryLinkedList)> head{nullptr, freeMemoryLinkedList};

  public:
    explicit LinkedList(const vector<int> &nums) {
        if (nums.empty())
            return;
        head.reset(new ListNode(nums[0]));
        ListNode *tail = head.get();
        for (size_t i = 1; i < nums.size(); i++) {
            tail->next = new ListNode(nums[i]);
            tail = tail->next;
        }
    }

    LinkedList(initializer_list<int> values) : LinkedList(vector<int>(values)) {
    }

    /* 接管以 head 為首節點的鏈結串列 */
    explicit LinkedList(ListNode *head) : head(head, freeMemoryLinkedList) {
    }

    ListNode *getHead() const {
        return head.get();
    }
};
