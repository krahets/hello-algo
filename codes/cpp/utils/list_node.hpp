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

/* 链表节点 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {
    }
};

/* 释放分配给链表的内存空间 */
inline void freeMemoryLinkedList(ListNode *cur) {
    // 释放内存
    ListNode *pre;
    while (cur != nullptr) {
        pre = cur;
        cur = cur->next;
        delete pre;
    }
}

/* 链表负责释放所有节点，算法只借用节点指针 */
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

    /* 接管以 head 为头节点的链表 */
    explicit LinkedList(ListNode *head) : head(head, freeMemoryLinkedList) {
    }

    ListNode *getHead() const {
        return head.get();
    }
};
