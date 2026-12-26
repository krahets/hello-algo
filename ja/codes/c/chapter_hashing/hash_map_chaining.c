/**
 * File: hash_map_chaining.c
 * Created Time: 2023-10-13
 * Author: SenMing (1206575349@qq.com), krahets (krahets@163.com)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// val の最大長を 100 とする
#define MAX_SIZE 100

/* キーと値のペア */
typedef struct {
    int key;
    char val[MAX_SIZE + 1];
} Pair;

/* 連結リストのノード */
typedef struct Node {
    Pair *pair;
    struct Node *next;
} Node;

/* チェイン法によるハッシュ表 */
typedef struct {
    int size;         // キーと値のペアの数
    int capacity;     // ハッシュ表の容量
    double loadThres; // 表を拡張する負荷率のしきい値
    int extendRatio;  // 容量の拡張倍率
    Node **buckets;   // バケットの配列
} HashMapChaining;

/* コンストラクタ */
HashMapChaining *newHashMapChaining() {
    HashMapChaining *hashMap = (HashMapChaining *)malloc(sizeof(HashMapChaining));
    hashMap->size = 0;
    hashMap->capacity = 4;
    hashMap->loadThres = 2.0 / 3.0;
    hashMap->extendRatio = 2;
    hashMap->buckets = (Node **)malloc(hashMap->capacity * sizeof(Node *));
    for (int i = 0; i < hashMap->capacity; i++) {
        hashMap->buckets[i] = NULL;
    }
    return hashMap;
}

/* デストラクタ */
void delHashMapChaining(HashMapChaining *hashMap) {
    for (int i = 0; i < hashMap->capacity; i++) {
        Node *cur = hashMap->buckets[i];
        while (cur) {
            Node *tmp = cur;
            cur = cur->next;
            free(tmp->pair);
            free(tmp);
        }
    }
    free(hashMap->buckets);
    free(hashMap);
}

/* ハッシュ関数 */
int hashFunc(HashMapChaining *hashMap, int key) {
    return key % hashMap->capacity;
}

/* 負荷率 */
double loadFactor(HashMapChaining *hashMap) {
    return (double)hashMap->size / (double)hashMap->capacity;
}

/* 検索 */
char *get(HashMapChaining *hashMap, int key) {
    int index = hashFunc(hashMap, key);
    // バケットを走査し、key が見つかったら対応する val を返す
    Node *cur = hashMap->buckets[index];
    while (cur) {
        if (cur->pair->key == key) {
            return cur->pair->val;
        }
        cur = cur->next;
    }
    return ""; // key が見つからなければ空文字列を返す
}

/* 追加 */
void put(HashMapChaining *hashMap, int key, const char *val);

/* ハッシュ表を拡張する */
void extend(HashMapChaining *hashMap) {
    // 元のハッシュ表を一時保存する
    int oldCapacity = hashMap->capacity;
    Node **oldBuckets = hashMap->buckets;
    // 拡張後の新しいハッシュ表を初期化する
    hashMap->capacity *= hashMap->extendRatio;
    hashMap->buckets = (Node **)malloc(hashMap->capacity * sizeof(Node *));
    for (int i = 0; i < hashMap->capacity; i++) {
        hashMap->buckets[i] = NULL;
    }
    hashMap->size = 0;
    // 元のハッシュ表から新しい表にペアを移す
    for (int i = 0; i < oldCapacity; i++) {
        Node *cur = oldBuckets[i];
        while (cur) {
            put(hashMap, cur->pair->key, cur->pair->val);
            Node *temp = cur;
            cur = cur->next;
            // メモリを解放する
            free(temp->pair);
            free(temp);
        }
    }

    free(oldBuckets);
}

/* 追加 */
void put(HashMapChaining *hashMap, int key, const char *val) {
    // 拡張や更新で元の値が無効になる前に、val を文字配列にコピーする
    Pair pair = {key, ""};
    snprintf(pair.val, sizeof(pair.val), "%s", val);
    // 負荷率がしきい値を超えたら表を拡張する
    if (loadFactor(hashMap) > hashMap->loadThres) {
        extend(hashMap);
    }
    int index = hashFunc(hashMap, key);
    // バケットを走査し、指定の key が見つかったら対応する val を更新して処理を終える
    Node *cur = hashMap->buckets[index];
    while (cur) {
        if (cur->pair->key == key) {
            *cur->pair = pair; // 指定の key が見つかったら対応する val を更新して処理を終える
            return;
        }
        cur = cur->next;
    }
    // key がなければ連結リストの先頭にペアを追加する
    Pair *newPair = (Pair *)malloc(sizeof(Pair));
    *newPair = pair;
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->pair = newPair;
    newNode->next = hashMap->buckets[index];
    hashMap->buckets[index] = newNode;
    hashMap->size++;
}

/* 削除 */
void removeItem(HashMapChaining *hashMap, int key) {
    int index = hashFunc(hashMap, key);
    Node *cur = hashMap->buckets[index];
    Node *pre = NULL;
    while (cur) {
        if (cur->pair->key == key) {
            // 該当するペアを削除する
            if (pre) {
                pre->next = cur->next;
            } else {
                hashMap->buckets[index] = cur->next;
            }
            // メモリを解放する
            free(cur->pair);
            free(cur);
            hashMap->size--;
            return;
        }
        pre = cur;
        cur = cur->next;
    }
}

/* ハッシュ表を表示する */
void print(HashMapChaining *hashMap) {
    for (int i = 0; i < hashMap->capacity; i++) {
        Node *cur = hashMap->buckets[i];
        printf("[");
        while (cur) {
            printf("%d -> %s, ", cur->pair->key, cur->pair->val);
            cur = cur->next;
        }
        printf("]\n");
    }
}

/* 実行例 */
int main() {
    /* ハッシュ表を初期化する */
    HashMapChaining *hashMap = newHashMapChaining();

    /* 追加 */
    // ハッシュ表にペア (key, value) を追加する
    put(hashMap, 12836, "小哈");
    put(hashMap, 15937, "小啰");
    put(hashMap, 16750, "小算");
    put(hashMap, 13276, "小法");
    put(hashMap, 10583, "小鸭");
    printf("\n追加後のハッシュ表\nKey -> Value\n");
    print(hashMap);

    /* 検索 */
    // ハッシュ表でキー key に対応する値 value を取得する
    char *name = get(hashMap, 13276);
    printf("\n学籍番号 13276 に対応する名前は %s\n", name);

    /* 削除 */
    // ハッシュ表からペア (key, value) を削除する
    removeItem(hashMap, 12836);
    printf("\n学籍番号 12836 を削除した後のハッシュ表\nKey -> Value\n");
    print(hashMap);

    /* ハッシュ表のメモリを解放する */
    delHashMapChaining(hashMap);

    return 0;
}
