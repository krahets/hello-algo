/**
 * File: two_sum.c
 * Created Time: 2023-01-19
 * Author: Reanon (793584285@qq.com)
 */

#include "../utils/common.h"

/* 方法 1：総当たり */
int *twoSumBruteForce(int *nums, int numsSize, int target, int *returnSize) {
    for (int i = 0; i < numsSize; ++i) {
        for (int j = i + 1; j < numsSize; ++j) {
            if (nums[i] + nums[j] == target) {
                int *res = malloc(sizeof(int) * 2);
                res[0] = i, res[1] = j;
                *returnSize = 2;
                return res;
            }
        }
    }
    *returnSize = 0;
    return NULL;
}

/* ハッシュテーブル */
typedef struct {
    int key;
    int val;
    UT_hash_handle hh; // uthash.h を使った実装
} HashTable;

/* ハッシュテーブルの検索 */
HashTable *find(HashTable *h, int key) {
    HashTable *tmp;
    HASH_FIND_INT(h, &key, tmp);
    return tmp;
}

/* ハッシュテーブルへの要素の挿入 */
void insert(HashTable **h, int key, int val) {
    HashTable *t = find(*h, key);
    if (t == NULL) {
        HashTable *tmp = malloc(sizeof(HashTable));
        tmp->key = key, tmp->val = val;
        HASH_ADD_INT(*h, key, tmp);
    } else {
        t->val = val;
    }
}

/* 方法 2：補助のハッシュテーブルを使う */
int *twoSumHashTable(int *nums, int numsSize, int target, int *returnSize) {
    HashTable *hashtable = NULL;
    int *res = NULL;
    *returnSize = 0;
    for (int i = 0; i < numsSize; i++) {
        HashTable *t = find(hashtable, target - nums[i]);
        if (t != NULL) {
            res = malloc(sizeof(int) * 2);
            res[0] = t->val, res[1] = i;
            *returnSize = 2;
            break;
        }
        insert(&hashtable, nums[i], i);
    }
    // ハッシュ表を解放する
    HashTable *curr, *tmp;
    HASH_ITER(hh, hashtable, curr, tmp) {
        HASH_DEL(hashtable, curr);
        free(curr);
    }
    return res;
}

/* 実行例 */
int main() {
    // ======= テストケース =======
    int nums[] = {2, 7, 11, 15};
    int target = 13;
    // ====== 実行例 ======
    int returnSize;
    int *res = twoSumBruteForce(nums, sizeof(nums) / sizeof(int), target, &returnSize);
    // 方法 1
    printf("方法 1 の res = ");
    printArray(res, returnSize);
    free(res);

    // 方法 2
    res = twoSumHashTable(nums, sizeof(nums) / sizeof(int), target, &returnSize);
    printf("方法 2 の res = ");
    printArray(res, returnSize);
    free(res);

    return 0;
}