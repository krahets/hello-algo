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

/* Linked list node */
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {
    }
};

/* Free the memory allocated to the linked list */
inline void freeMemoryLinkedList(ListNode *cur) {
    // Free the memory
    ListNode *pre;
    while (cur != nullptr) {
        pre = cur;
        cur = cur->next;
        delete pre;
    }
}

/* The linked list owns its nodes. Algorithms borrow pointers to them. */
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

    /* Take ownership of the list starting at head */
    explicit LinkedList(ListNode *head) : head(head, freeMemoryLinkedList) {
    }

    ListNode *getHead() const {
        return head.get();
    }
};
