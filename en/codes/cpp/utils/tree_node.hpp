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

/* Binary tree node structure */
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

/* Free the memory allocated to the binary tree */
inline void freeMemoryTree(TreeNode *root) {
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
}

// For the serialization format, see:
// https://www.hello-algo.com/en/chapter_tree/array_representation_of_tree/
// Array representation of the binary tree:
// [1, 2, 3, 4, None, 6, 7, 8, 9, None, None, 12, None, None, 15]
// Linked representation of the binary tree:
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

/* The tree owns its nodes. Algorithms borrow pointers to them. */
class BinaryTree {
  private:
    using Root = unique_ptr<TreeNode, decltype(&freeMemoryTree)>;
    Root root;

    /* Recursively deserialize a vector into a binary tree */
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

    /* Take ownership of the tree rooted at root */
    explicit BinaryTree(TreeNode *root) : root(root, freeMemoryTree) {
    }

    TreeNode *getRoot() const {
        return root.get();
    }
};

/* Recursively serialize a binary tree into a vector */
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

/* Serialize a binary tree into a vector */
vector<int> treeToVecor(TreeNode *root) {
    vector<int> res;
    treeToVecorDFS(root, 0, res);
    return res;
}
