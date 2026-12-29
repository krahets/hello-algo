/**
 * File: tree_node.h
 * Created Time: 2023-01-09
 * Author: Reanon (793584285@qq.com)
 */

#ifndef TREE_NODE_H
#define TREE_NODE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_NODE_SIZE 5000

/* Структура узла двоичного дерева */
typedef struct TreeNode {
    int val;                // Значение узла
    int height;             // Высота узла
    struct TreeNode *left;  // Указатель на левый дочерний узел
    struct TreeNode *right; // Указатель на правый дочерний узел
} TreeNode;

/* Конструктор */
TreeNode *newTreeNode(int val) {
    TreeNode *node;

    node = (TreeNode *)malloc(sizeof(TreeNode));
    node->val = val;
    node->height = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Правила кодирования при сериализации описаны здесь:
// https://www.hello-algo.com/ru/chapter_tree/array_representation_of_tree/
// Двоичное дерево в виде массива:
// [1, 2, 3, 4, None, 6, 7, 8, 9, None, None, 12, None, None, 15]
// Двоичное дерево в виде связанных узлов:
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

/* Рекурсивно восстановить двоичное дерево из списка */
TreeNode *arrayToTreeDFS(int *arr, int size, int i) {
    if (i < 0 || i >= size || arr[i] == INT_MAX) {
        return NULL;
    }
    TreeNode *root = newTreeNode(arr[i]);
    root->left = arrayToTreeDFS(arr, size, 2 * i + 1);
    root->right = arrayToTreeDFS(arr, size, 2 * i + 2);
    return root;
}

/* Восстановить двоичное дерево из списка */
TreeNode *arrayToTree(int *arr, int size) {
    return arrayToTreeDFS(arr, size, 0);
}

/* Рекурсивно сериализовать двоичное дерево в список */
bool treeToArrayDFS(TreeNode *root, size_t i, int **res, int *size) {
    if (root == NULL)
        return true;
    if (i >= INT_MAX || i >= SIZE_MAX / sizeof(int))
        return false;
    if (i >= (size_t)*size) {
        int *tmp = realloc(*res, (i + 1) * sizeof(int));
        if (tmp == NULL)
            return false;
        *res = tmp;
        for (size_t j = *size; j < i; j++)
            tmp[j] = INT_MAX;
        *size = (int)i + 1;
    }
    (*res)[i] = root->val;
    return treeToArrayDFS(root->left, 2 * i + 1, res, size) &&
           treeToArrayDFS(root->right, 2 * i + 2, res, size);
}

/* Сериализовать двоичное дерево в список */
int *treeToArray(TreeNode *root, int *size) {
    *size = 0;
    int *res = NULL;
    if (!treeToArrayDFS(root, 0, &res, size)) {
        free(res);
        *size = 0;
        return NULL;
    }
    return res;
}

/* Освободить память, выделенную под двоичное дерево */
void freeMemoryTree(TreeNode *root) {
    if (root == NULL)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    free(root);
}

#ifdef __cplusplus
}
#endif

#endif // TREE_NODE_H
