/**
 * File: linked_list.cpp
 * Created Time: 2022-11-25
 * Author: krahets (krahets@163.com)
 */

#include "../utils/common.hpp"

/* Вставить узел P после узла n0 */
void insert(ListNode *n0, ListNode *P) {
    ListNode *n1 = n0->next;
    P->next = n1;
    n0->next = P;
}

/* Удалить первый узел, следующий за n0 */
void remove(ListNode *n0) {
    if (n0->next == nullptr)
        return;
    // n0 -> P -> n1
    ListNode *P = n0->next;
    ListNode *n1 = P->next;
    n0->next = n1;
    // Освободить память
    delete P;
}

/* Получить узел списка по индексу index */
ListNode *access(ListNode *head, int index) {
    for (int i = 0; i < index; i++) {
        if (head == nullptr)
            return nullptr;
        head = head->next;
    }
    return head;
}

/* Найти первый узел списка со значением target */
int find(ListNode *head, int target) {
    int index = 0;
    while (head != nullptr) {
        if (head->val == target)
            return index;
        head = head->next;
        index++;
    }
    return -1;
}

/* Демонстрационный код */
int main() {
    /* Инициализация связного списка */
    // Инициализировать узлы
    ListNode *n0 = new ListNode(1);
    ListNode *n1 = new ListNode(3);
    ListNode *n2 = new ListNode(2);
    ListNode *n3 = new ListNode(5);
    ListNode *n4 = new ListNode(4);
    // Связать узлы ссылками
    n0->next = n1;
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    LinkedList linkedList(n0); // Узлы списка автоматически освобождаются при выходе из main
    cout << "Исходный связный список:" << endl;
    printLinkedList(n0);

    /* Вставка узла */
    insert(n0, new ListNode(0));
    cout << "Связный список после вставки:" << endl;
    printLinkedList(n0);

    /* Удаление узла */
    remove(n0);
    cout << "Связный список после удаления:" << endl;
    printLinkedList(n0);

    /* Доступ к узлу */
    ListNode *node = access(n0, 3);
    cout << "Значение узла по индексу 3 = " << node->val << endl;

    /* Поиск узла */
    int index = find(n0, 2);
    cout << "Индекс узла со значением 2 = " << index << endl;

    return 0;
}
