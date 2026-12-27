/**
 * File: array_hash_map.c
 * Created Time: 2023-03-18
 * Author: Guanngxu (446678850@qq.com)
 */

#include "../utils/common.h"

/* Размер хеш-таблицы по умолчанию */
#define MAX_SIZE 100

/* Пара «ключ — значение» типа int->string */
typedef struct {
    int key;
    char *val;
} Pair;

/* Набор пар «ключ — значение» */
typedef struct {
    void *set;
    int len;
} MapSet;

/* Хеш-таблица на основе массива */
typedef struct {
    Pair *buckets[MAX_SIZE];
} ArrayHashMap;

/* Конструктор */
ArrayHashMap *newArrayHashMap() {
    ArrayHashMap *hmap = malloc(sizeof(ArrayHashMap));
    for (int i=0; i < MAX_SIZE; i++) {
        hmap->buckets[i] = NULL;
    }
    return hmap;
}

/* Деструктор */
void delArrayHashMap(ArrayHashMap *hmap) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            free(hmap->buckets[i]->val);
            free(hmap->buckets[i]);
        }
    }
    free(hmap);
}

/* Хеш-функция */
int hashFunc(int key) {
    int index = key % MAX_SIZE;
    return index;
}

/* Поиск */
const char *get(const ArrayHashMap *hmap, const int key) {
    int index = hashFunc(key);
    const Pair *Pair = hmap->buckets[index];
    if (Pair == NULL)
        return NULL;
    return Pair->val;
}

/* Вставка */
void put(ArrayHashMap *hmap, const int key, const char *val) {
    Pair *pair = malloc(sizeof(Pair));
    pair->key = key;
    pair->val = malloc(strlen(val) + 1);
    strcpy(pair->val, val);

    int index = hashFunc(key);
    if (hmap->buckets[index] != NULL) {
        // Освободить старую пару
        free(hmap->buckets[index]->val);
        free(hmap->buckets[index]);
    }
    hmap->buckets[index] = pair;
}

/* Удаление */
void removeItem(ArrayHashMap *hmap, const int key) {
    int index = hashFunc(key);
    if (hmap->buckets[index] == NULL)
        return;
    free(hmap->buckets[index]->val);
    free(hmap->buckets[index]);
    hmap->buckets[index] = NULL;
}

/* Получить все пары «ключ — значение» */
void pairSet(ArrayHashMap *hmap, MapSet *set) {
    Pair *entries;
    int i = 0, index = 0;
    int total = 0;
    /* Подсчитать число действующих пар */
    for (i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            total++;
        }
    }
    entries = malloc(sizeof(Pair) * total);
    for (i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            entries[index].key = hmap->buckets[i]->key;
            entries[index].val = malloc(strlen(hmap->buckets[i]->val) + 1);
            strcpy(entries[index].val, hmap->buckets[i]->val);
            index++;
        }
    }
    set->set = entries;
    set->len = total;
}

/* Получить все ключи */
void keySet(ArrayHashMap *hmap, MapSet *set) {
    int *keys;
    int i = 0, index = 0;
    int total = 0;
    /* Подсчитать число действующих пар */
    for (i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            total++;
        }
    }
    keys = malloc(total * sizeof(int));
    for (i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            keys[index] = hmap->buckets[i]->key;
            index++;
        }
    }
    set->set = keys;
    set->len = total;
}

/* Получить все значения */
void valueSet(ArrayHashMap *hmap, MapSet *set) {
    char **vals;
    int i = 0, index = 0;
    int total = 0;
    /* Подсчитать число действующих пар */
    for (i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            total++;
        }
    }
    vals = malloc(total * sizeof(char *));
    for (i = 0; i < MAX_SIZE; i++) {
        if (hmap->buckets[i] != NULL) {
            vals[index] = hmap->buckets[i]->val;
            index++;
        }
    }
    set->set = vals;
    set->len = total;
}

/* Вывести хеш-таблицу */
void print(ArrayHashMap *hmap) {
    int i;
    MapSet set;
    pairSet(hmap, &set);
    Pair *entries = (Pair *)set.set;
    for (i = 0; i < set.len; i++) {
        printf("%d -> %s\n", entries[i].key, entries[i].val);
        free(entries[i].val);
    }
    free(set.set);
}

/* Демонстрационный код */
int main() {
    /* Создать хеш-таблицу */
    ArrayHashMap *hmap = newArrayHashMap();

    /* Вставка */
    // Добавить в таблицу пару (key, value)
    put(hmap, 12836, "Сяо Ха");
    put(hmap, 15937, "Сяо Ло");
    put(hmap, 16750, "Сяо Суань");
    put(hmap, 13276, "Сяо Фа");
    put(hmap, 10583, "Сяо Я");
    printf("\nХеш-таблица после вставки:\nКлюч -> Значение\n");
    print(hmap);

    /* Поиск */
    // Получить из таблицы значение value по ключу key
    const char *name = get(hmap, 15937);
    printf("\nИмя студента с номером 15937: %s\n", name);

    /* Удаление */
    // Удалить из таблицы пару (key, value)
    removeItem(hmap, 10583);
    printf("\nХеш-таблица после удаления 10583:\nКлюч -> Значение\n");
    print(hmap);

    /* Обход хеш-таблицы */
    int i;

    printf("\nОбход пар «ключ -> значение»\n");
    print(hmap);

    MapSet set;

    keySet(hmap, &set);
    int *keys = (int *)set.set;
    printf("\nОбход только ключей\n");
    for (i = 0; i < set.len; i++) {
        printf("%d\n", keys[i]);
    }
    free(set.set);

    valueSet(hmap, &set);
    char **vals = (char **)set.set;
    printf("\nОбход только значений\n");
    for (i = 0; i < set.len; i++) {
        printf("%s\n", vals[i]);
    }
    free(set.set);

    delArrayHashMap(hmap);
    return 0;
}
