#include <iostream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

struct DNode {
    char* data;
    DNode* next;
    DNode* prev;
};

// Создание узла
DNode* createDNode(const char* c, DNode* next, DNode* prev) {
    DNode* p = new DNode;

    p->data = new char[strlen(c) + 1];
    strcpy(p->data, c);

    p->next = next;
    p->prev = prev;

    return p;
}

// Добавление в начало
void dPushFront(DNode*& head, DNode*& tail, const char* x) {
    DNode* p = createDNode(x, head, nullptr);

    if (head != nullptr) {
        head->prev = p;
    }
    else {
        tail = p;
    }

    head = p;
}

// Добавление в конец
void dPushBack(DNode*& head, DNode*& tail, const char* x) {
    DNode* p = createDNode(x, nullptr, tail);

    if (tail != nullptr) {
        tail->next = p;
    }
    else {
        head = p;
    }

    tail = p;
}

// Добавление по индексу
void dInsertAt(DNode*& head, DNode*& tail, int index, const char* x) {
    if (index < 0) {
        cout << "Неверный индекс\n";
        return;
    }

    if (index == 0) {
        dPushFront(head, tail, x);
        return;
    }

    DNode* t = head;
    int i = 0;

    while (t != nullptr && i < index) {
        t = t->next;
        i++;
    }

    if (t == nullptr) {
        dPushBack(head, tail, x);
        return;
    }

    // Вставляем новый элемент перед найденным
    DNode* p = createDNode(x, t, t->prev);

    if (t->prev != nullptr) {
        t->prev->next = p;
    }
    else {
        head = p;
    }

    t->prev = p;
}

// Добавление после элемента
void dInsertAfter(DNode*& head, DNode*& tail,
                  const char* target, const char* x) {
    DNode* t = head;

    while (t != nullptr && strcmp(t->data, target) != 0) {
        t = t->next;
    }

    if (t == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    DNode* p = createDNode(x, t->next, t);

    if (t->next != nullptr) {
        t->next->prev = p;
    }
    else {
        tail = p;
    }

    t->next = p;
}

// Добавление перед элементом
void dInsertBefore(DNode*& head, DNode*& tail,
                   const char* target, const char* x) {
    DNode* t = head;

    while (t != nullptr && strcmp(t->data, target) != 0) {
        t = t->next;
    }

    if (t == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    DNode* p = createDNode(x, t, t->prev);

    if (t->prev != nullptr) {
        t->prev->next = p;
    }
    else {
        head = p;
    }

    t->prev = p;
}

// Удаление по индексу
bool dEraseAt(DNode*& head, DNode*& tail, int index) {
    if (head == nullptr || index < 0) {
        cout << "Неверный индекс\n";
        return false;
    }

    DNode* t = head;

    for (int i = 0; i < index && t != nullptr; i++) {
        t = t->next;
    }

    if (t == nullptr) {
        cout << "Неверный индекс\n";
        return false;
    }

    if (t->prev != nullptr) {
        t->prev->next = t->next;
    }
    else {
        head = t->next;
    }

    if (t->next != nullptr) {
        t->next->prev = t->prev;
    }
    else {
        tail = t->prev;
    }

    delete[] t->data;
    delete t;

    return true;
}

// Удаление K элементов подряд
void dEraseK(DNode*& head, DNode*& tail, int index, int k) {
    if (index < 0 || k < 0) return;

    for (int i = 0; i < k; i++) {
        if (!dEraseAt(head, tail, index)) {
            break;
        }
    }
}

// Добавление K элементов подряд
void dInsertK(DNode*& head, DNode*& tail, int index, int k) {
    if (index < 0 || k < 0) return;

    for (int i = 0; i < k; i++) {
        string x;

        cout << "Введите элемент: ";
        cin >> x;

        dInsertAt(head, tail, index + i, x.c_str());
    }
}

// Вывод списка
void dPrint(DNode* head) {
    if (head == nullptr) {
        cout << "Список пустой\n";
        return;
    }

    DNode* t = head;

    while (t != nullptr) {
        cout << t->data << " ";
        t = t->next;
    }

    cout << endl;
}

// Сортировка методом вставки по возрастанию
void dSortAscending(DNode*& head, DNode*& tail) {
    DNode* sorted = nullptr;
    DNode* sortedTail = nullptr;
    int step = 1;

    cout << "\nНачало сортировки:\n";
    dPrint(head);

    while (head != nullptr) {
        cout << "\n--- Шаг " << step << " ---\n";

        DNode* current = head;
        head = head->next;

        if (head != nullptr) {
            head->prev = nullptr;
        }

        current->next = nullptr;
        current->prev = nullptr;

        cout << "Текущий элемент: " << current->data << endl;

        cout << "Осталось обработать: ";
        dPrint(head);

        cout << "Уже отсортировано: ";
        if (sorted == nullptr)
            cout << "пусто\n";
        else
            dPrint(sorted);

        if (sorted == nullptr) {
            sorted = current;
            sortedTail = current;
        }

        else if (strcmp(current->data, sorted->data) < 0) {
            current->next = sorted;
            sorted->prev = current;
            sorted = current;
        }

        else {
            DNode* t = sorted;

            while (t->next != nullptr &&
                   strcmp(t->next->data, current->data) <= 0) {
                t = t->next;
            }

            current->next = t->next;
            current->prev = t;

            if (t->next != nullptr) {
                t->next->prev = current;
            }
            else {
                sortedTail = current;
            }

            t->next = current;
        }

        cout << "После вставки: ";
        dPrint(sorted);

        step++;
    }

    head = sorted;
    tail = sortedTail;

    dPrint(head);

    if (tail != nullptr) {
        cout << "Последний элемент (tail): " << tail->data << endl;
    }
}

// Вывод списка в обратном направлении
void dPrintReverse(DNode* tail) {
    if (tail == nullptr) {
        cout << "Список пустой\n";
        return;
    }

    DNode* t = tail;

    while (t != nullptr) {
        cout << t->data << " ";
        t = t->prev;
    }

    cout << endl;
}

// Очистка списка
void dClear(DNode*& head, DNode*& tail) {
    while (head != nullptr) {
        DNode* t = head;
        head = head->next;

        delete[] t->data;
        delete t;
    }

    tail = nullptr;
}

// Главная функция
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    DNode* head = nullptr;
    DNode* tail = nullptr;

    int k, index;

    // 1. Создание исходного списка
    cout << "=== СОЗДАНИЕ СПИСКА ===\n";

    dPushBack(head, tail, "Cherry");
    dPushBack(head, tail, "Apple");
    dPushBack(head, tail, "Orange");
    dPushBack(head, tail, "Banana");

    dPrint(head);

    // Проверка обратного направления
    cout << "Обратный вывод: ";
    dPrintReverse(tail);

    // 2. Добавление элемента в начало
    cout << "\n=== ДОБАВЛЕНИЕ В НАЧАЛО ===\n";

    dPushFront(head, tail, "Grape");
    dPrint(head);

    // 3. Добавление элемента в конец
    cout << "\n=== ДОБАВЛЕНИЕ В КОНЕЦ ===\n";

    dPushBack(head, tail, "Lemon");
    dPrint(head);

    // 4. Добавление элемента по индексу
    cout << "\n=== ДОБАВЛЕНИЕ ПО ИНДЕКСУ ===\n";

    dInsertAt(head, tail, 2, "Kiwi");
    dPrint(head);

    // 5. Добавление после заданного элемента
    cout << "\n=== ДОБАВЛЕНИЕ ПОСЛЕ ЭЛЕМЕНТА ===\n";

    dInsertAfter(head, tail, "Apple", "Mango");
    dPrint(head);

    // 6. Добавление перед заданным элементом
    cout << "\n=== ДОБАВЛЕНИЕ ПЕРЕД ЭЛЕМЕНТОМ ===\n";

    dInsertBefore(head, tail, "Cherry", "Peach");
    dPrint(head);

    // 7. Удаление K элементов начиная с индекса
    cout << "\n=== УДАЛЕНИЕ K ЭЛЕМЕНТОВ ===\n";

    index = 2;
    k = 2;

    dEraseK(head, tail, index, k);
    dPrint(head);

    // 8. Добавление K элементов начиная с индекса
    cout << "\n=== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ===\n";

    index = 2;
    k = 2;

    dInsertK(head, tail, index, k);
    dPrint(head);

    // 9. Сортировка по возрастанию
    cout << "\n=== СОРТИРОВКА ПО ВОЗРАСТАНИЮ ===\n";

    dSortAscending(head, tail);
    dPrint(head);

    // 10. Удаление по индексу
    cout << "\n=== УДАЛЕНИЕ ПО ИНДЕКСУ ===\n";

    cout << "До удаления: ";
    dPrint(head);

    dEraseAt(head, tail, 2);

    cout << "После удаления: ";
    dPrint(head);

    // 11. Проверка обратного направления
    cout << "\n=== ОБРАТНЫЙ ВЫВОД ===\n";

    dPrintReverse(tail);

    // 12. Очистка списка
    cout << "\n=== УДАЛЕНИЕ СПИСКА ===\n";

    dClear(head, tail);
    dPrint(head);

    return 0;
}