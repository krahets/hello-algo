/**
 * File: hashing_search.cpp
 * Created Time: 2022-11-25
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* Поиск по хеш-таблице в массиве */
int hashingSearchArray(const unordered_map<int, int> &map, int target) {
    // Ключ хеш-таблицы — искомый элемент, значение — его индекс
    // Если ключа в хеш-таблице нет, возвращаем -1
    auto iter = map.find(target);
    if (iter == map.end())
        return -1;
    return iter->second;
}

/* Поиск по хеш-таблице в связном списке */
ListNode *hashingSearchLinkedList(const unordered_map<int, ListNode *> &map, int target) {
    // Ключ хеш-таблицы — искомое значение узла, значение таблицы — сам узел
    // Если ключа в хеш-таблице нет, возвращаем nullptr
    auto iter = map.find(target);
    if (iter == map.end())
        return nullptr;
    return iter->second;
}

/* Пример использования */
int main() {
    int target = 3;

    /* Поиск по хеш-таблице в массиве */
    vector<int> nums = {1, 5, 3, 2, 4, 7, 5, 9, 10, 8};
    // Создаём хеш-таблицу
    unordered_map<int, int> map;
    for (int i = 0; i < nums.size(); i++) {
        map[nums[i]] = i; // Ключ — элемент, значение — индекс
    }
    int index = hashingSearchArray(map, target);
    cout << "Индекс элемента 3 = " << index << endl;

    /* Поиск по хеш-таблице в связном списке */
    ListNode *head = vecToLinkedList(nums);
    // Создаём хеш-таблицу
    unordered_map<int, ListNode *> map1;
    for (ListNode *cur = head; cur != nullptr; cur = cur->next) {
        map1[cur->val] = cur; // Ключ — значение узла, значение — сам узел
    }
    ListNode *node = hashingSearchLinkedList(map1, target);
    cout << "Узел со значением 3: " << node << endl;

    freeMemoryLinkedList(head);
    return 0;
}
