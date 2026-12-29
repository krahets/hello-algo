/**
 * File: tree_node.hpp
 * Created Time: 2021-12-19
 * Author: krahets (krahets@163.com)
 */

#pragma once

#include <cstddef>
#include <initializer_list>
#include <limits.h>
#include <memory>
#include <vector>

using namespace std;

/* 이진 트리 노드 구조체 */
struct TreeNode {
    int val{};
    int height = 0;
    TreeNode *parent{};
    TreeNode *left{};
    TreeNode *right{};
    TreeNode() = default;
    explicit TreeNode(int x, TreeNode *parent = nullptr) : val(x), parent(parent) {
    }
};

/* 이진 트리에 할당한 메모리 해제 */
inline void freeMemoryTree(TreeNode *root) {
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
}

// 직렬화 인코딩 규칙은 다음을 참고한다.
// https://www.hello-algo.com/ko/chapter_tree/array_representation_of_tree/
// 이진 트리의 배열 표현:
// [1, 2, 3, 4, None, 6, 7, 8, 9, None, None, 12, None, None, 15]
// 이진 트리의 연결 리스트 표현:
//             /——— 15
//         /——— 7
//     /——— 3
//    |    \——— 6
//    |        \——— 12
// ——— 1
//     \——— 2
//        |    /——— 9
//         \——— 4
//             \——— 8

/* 이진 트리가 노드를 관리하고 알고리즘은 노드 포인터만 빌려 쓴다 */
class BinaryTree {
  private:
    using Root = unique_ptr<TreeNode, decltype(&freeMemoryTree)>;
    Root root;

    /* 재귀로 리스트를 이진 트리로 역직렬화 */
    static Root build(const vector<int> &arr, size_t i) {
        if (i >= arr.size() || arr[i] == INT_MAX)
            return {nullptr, freeMemoryTree};
        Root node(new TreeNode(arr[i]), freeMemoryTree);
        node->left = build(arr, 2 * i + 1).release();
        node->right = build(arr, 2 * i + 2).release();
        return node;
    }

  public:
    explicit BinaryTree(const vector<int> &arr) : root(build(arr, 0)) {
    }

    BinaryTree(initializer_list<int> values) : BinaryTree(vector<int>(values)) {
    }

    /* root를 루트로 하는 이진 트리의 소유권을 넘겨받는다 */
    explicit BinaryTree(TreeNode *root) : root(root, freeMemoryTree) {
    }

    TreeNode *getRoot() const {
        return root.get();
    }
};

/* 재귀로 이진 트리를 리스트로 직렬화 */
void treeToVecorDFS(TreeNode *root, int i, vector<int> &res) {
    if (root == nullptr)
        return;
    while (i >= res.size()) {
        res.push_back(INT_MAX);
    }
    res[i] = root->val;
    treeToVecorDFS(root->left, 2 * i + 1, res);
    treeToVecorDFS(root->right, 2 * i + 2, res);
}

/* 이진 트리를 리스트로 직렬화 */
vector<int> treeToVecor(TreeNode *root) {
    vector<int> res;
    treeToVecorDFS(root, 0, res);
    return res;
}
