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

/* 二叉树节点结构体 */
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

/* 释放二叉树内存 */
inline void freeMemoryTree(TreeNode *root) {
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
}

// 序列化编码规则请参考：
// https://www.hello-algo.com/chapter_tree/array_representation_of_tree/
// 二叉树的数组表示：
// [1, 2, 3, 4, None, 6, 7, 8, 9, None, None, 12, None, None, 15]
// 二叉树的链表表示：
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

/* 二叉树负责释放所有节点，算法只借用节点指针 */
class BinaryTree {
  private:
    using Root = unique_ptr<TreeNode, decltype(&freeMemoryTree)>;
    Root root;

    /* 将列表反序列化为二叉树：递归 */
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

    /* 接管以 root 为根的二叉树 */
    explicit BinaryTree(TreeNode *root) : root(root, freeMemoryTree) {
    }

    TreeNode *getRoot() const {
        return root.get();
    }
};

/* 将二叉树序列化为列表：递归 */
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

/* 将二叉树序列化为列表 */
vector<int> treeToVecor(TreeNode *root) {
    vector<int> res;
    treeToVecorDFS(root, 0, res);
    return res;
}
