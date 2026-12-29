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

/* 연결 리스트 노드 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {
    }
};

/* 연결 리스트에 할당한 메모리 해제 */
inline void freeMemoryLinkedList(ListNode *cur) {
    // 메모리 해제
    ListNode *pre;
    while (cur != nullptr) {
        pre = cur;
        cur = cur->next;
        delete pre;
    }
}

/* 연결 리스트가 노드를 관리하고 알고리즘은 노드 포인터만 빌려 쓴다 */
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

    /* head로 시작하는 연결 리스트의 소유권을 넘겨받는다 */
    explicit LinkedList(ListNode *head) : head(head, freeMemoryLinkedList) {
    }

    ListNode *getHead() const {
        return head.get();
    }
};
