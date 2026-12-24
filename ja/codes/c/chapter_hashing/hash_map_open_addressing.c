/**
 * File: hash_map_open_addressing.c
 * Created Time: 2023-10-6
 * Author: lclc6 (w1929522410@163.com)
 */

#include "../utils/common.h"

/* オープンアドレス法によるハッシュ表 */
typedef struct {
    int key;
    char *val;
} Pair;

/* オープンアドレス法によるハッシュ表 */
typedef struct {
    int size;         // キーと値のペアの数
    int capacity;     // ハッシュ表の容量
    double loadThres; // 表を拡張する負荷率のしきい値
    int extendRatio;  // 容量の拡張倍率
    Pair **buckets;   // バケットの配列
    Pair *TOMBSTONE;  // 削除済みマーカー
} HashMapOpenAddressing;

// 関数宣言
void extend(HashMapOpenAddressing *hashMap);

/* コンストラクタ */
HashMapOpenAddressing *newHashMapOpenAddressing() {
    HashMapOpenAddressing *hashMap = (HashMapOpenAddressing *)malloc(sizeof(HashMapOpenAddressing));
    hashMap->size = 0;
    hashMap->capacity = 4;
    hashMap->loadThres = 2.0 / 3.0;
    hashMap->extendRatio = 2;
    hashMap->buckets = (Pair **)calloc(hashMap->capacity, sizeof(Pair *));
    hashMap->TOMBSTONE = (Pair *)malloc(sizeof(Pair));
    hashMap->TOMBSTONE->key = -1;
    hashMap->TOMBSTONE->val = "-1";

    return hashMap;
}

/* デストラクタ */
void delHashMapOpenAddressing(HashMapOpenAddressing *hashMap) {
    for (int i = 0; i < hashMap->capacity; i++) {
        Pair *pair = hashMap->buckets[i];
        if (pair != NULL && pair != hashMap->TOMBSTONE) {
            free(pair->val);
            free(pair);
        }
    }
    free(hashMap->buckets);
    free(hashMap->TOMBSTONE);
    free(hashMap);
}

/* ハッシュ関数 */
int hashFunc(HashMapOpenAddressing *hashMap, int key) {
    return key % hashMap->capacity;
}

/* 負荷率 */
double loadFactor(HashMapOpenAddressing *hashMap) {
    return (double)hashMap->size / (double)hashMap->capacity;
}

/* key に対応するバケットのインデックスを探す */
int findBucket(HashMapOpenAddressing *hashMap, int key) {
    int index = hashFunc(hashMap, key);
    int firstTombstone = -1;
    for (int i = 0; i < hashMap->capacity; i++) {
        Pair *bucket = hashMap->buckets[index];
        if (bucket == NULL) {
            break;
        }
        // 最初に見つかった削除済みマーカーの位置を記録する
        if (bucket == hashMap->TOMBSTONE) {
            if (firstTombstone == -1) {
                firstTombstone = index;
            }
        } else if (bucket->key == key) {
            // それまでに削除済みマーカーが見つかっていれば、その位置にペアを移す
            if (firstTombstone != -1) {
                hashMap->buckets[firstTombstone] = bucket;
                hashMap->buckets[index] = hashMap->TOMBSTONE;
                return firstTombstone; // 移動先のバケットのインデックスを返す
            }
            return index; // バケットのインデックスを返す
        }
        // 次のバケットのインデックスを計算し、末尾を越えたら先頭に戻る
        index = (index + 1) % hashMap->capacity;
    }
    // key がなければ挿入位置のインデックスを返す
    return firstTombstone == -1 ? index : firstTombstone;
}

/* 検索 */
char *get(HashMapOpenAddressing *hashMap, int key) {
    // key に対応するバケットのインデックスを探す
    int index = findBucket(hashMap, key);
    // ペアが見つかったら対応する val を返す
    if (hashMap->buckets[index] != NULL && hashMap->buckets[index] != hashMap->TOMBSTONE) {
        return hashMap->buckets[index]->val;
    }
    // ペアがなければ空文字列を返す
    return "";
}

/* 追加 */
void put(HashMapOpenAddressing *hashMap, int key, char *val) {
    // 負荷率がしきい値を超えたら表を拡張する
    if (loadFactor(hashMap) > hashMap->loadThres) {
        extend(hashMap);
    }
    // key に対応するバケットのインデックスを探す
    int index = findBucket(hashMap, key);
    // ペアが見つかったら val を上書きして処理を終える
    if (hashMap->buckets[index] != NULL && hashMap->buckets[index] != hashMap->TOMBSTONE) {
        free(hashMap->buckets[index]->val);
        hashMap->buckets[index]->val = (char *)malloc(strlen(val) + 1);
        strcpy(hashMap->buckets[index]->val, val);
        hashMap->buckets[index]->val[strlen(val)] = '\0';
        return;
    }
    // ペアがなければ新しく追加する
    Pair *pair = (Pair *)malloc(sizeof(Pair));
    pair->key = key;
    pair->val = (char *)malloc(strlen(val) + 1);
    strcpy(pair->val, val);
    pair->val[strlen(val)] = '\0';

    hashMap->buckets[index] = pair;
    hashMap->size++;
}

/* 削除 */
void removeItem(HashMapOpenAddressing *hashMap, int key) {
    // key に対応するバケットのインデックスを探す
    int index = findBucket(hashMap, key);
    // ペアが見つかったら削除済みマーカーで置き換える
    if (hashMap->buckets[index] != NULL && hashMap->buckets[index] != hashMap->TOMBSTONE) {
        Pair *pair = hashMap->buckets[index];
        free(pair->val);
        free(pair);
        hashMap->buckets[index] = hashMap->TOMBSTONE;
        hashMap->size--;
    }
}

/* ハッシュ表を拡張する */
void extend(HashMapOpenAddressing *hashMap) {
    // 元のハッシュ表を一時保存する
    Pair **bucketsTmp = hashMap->buckets;
    int oldCapacity = hashMap->capacity;
    // 拡張後の新しいハッシュ表を初期化する
    hashMap->capacity *= hashMap->extendRatio;
    hashMap->buckets = (Pair **)calloc(hashMap->capacity, sizeof(Pair *));
    hashMap->size = 0;
    // 元のハッシュ表から新しい表にペアを移す
    for (int i = 0; i < oldCapacity; i++) {
        Pair *pair = bucketsTmp[i];
        if (pair != NULL && pair != hashMap->TOMBSTONE) {
            put(hashMap, pair->key, pair->val);
            free(pair->val);
            free(pair);
        }
    }
    free(bucketsTmp);
}

/* ハッシュ表を表示する */
void print(HashMapOpenAddressing *hashMap) {
    for (int i = 0; i < hashMap->capacity; i++) {
        Pair *pair = hashMap->buckets[i];
        if (pair == NULL) {
            printf("NULL\n");
        } else if (pair == hashMap->TOMBSTONE) {
            printf("TOMBSTONE\n");
        } else {
            printf("%d -> %s\n", pair->key, pair->val);
        }
    }
}

/* 実行例 */
int main() {
    // ハッシュ表を初期化する
    HashMapOpenAddressing *hashmap = newHashMapOpenAddressing();

    // 追加
    // ハッシュ表にペア (key, val) を追加する
    put(hashmap, 12836, "小哈");
    put(hashmap, 15937, "小啰");
    put(hashmap, 16750, "小算");
    put(hashmap, 13276, "小法");
    put(hashmap, 10583, "小鸭");
    printf("\n追加後のハッシュ表\nKey -> Value\n");
    print(hashmap);

    // 検索
    // ハッシュ表でキー key に対応する値 val を取得する
    char *name = get(hashmap, 13276);
    printf("\n学籍番号 13276 に対応する名前は %s\n", name);

    // 削除
    // ハッシュ表からペア (key, val) を削除する
    removeItem(hashmap, 16750);
    printf("\n16750 を削除した後のハッシュ表\nKey -> Value\n");
    print(hashmap);

    // ハッシュ表を破棄する
    delHashMapOpenAddressing(hashmap);
    return 0;
}
