#include <iostream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

// Узел очереди
struct QueueNode {
    char* data;
    QueueNode* next;
};

// Структура очереди
struct Queue {
    QueueNode* front;
    QueueNode* rear;
    int size;
};

// Создание нового узла
QueueNode* createNode(const char* x) {
    QueueNode* p = new QueueNode;

    p->data = new char[strlen(x) + 1];
    strcpy(p->data, x);

    p->next = nullptr;

    return p;
}

// Создание пустой очереди
Queue createQueue() {
    Queue q;

    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;

    return q;
}

// Извлечение первого узла без удаления памяти
QueueNode* detachFront(Queue& q) {
    if (q.front == nullptr) {
        return nullptr;
    }

    QueueNode* p = q.front;

    q.front = q.front->next;

    if (q.front == nullptr) {
        q.rear = nullptr;
    }

    p->next = nullptr;
    q.size--;

    return p;
}

// Добавление готового узла в конец очереди
void enqueueNode(Queue& q, QueueNode* p) {
    p->next = nullptr;

    if (q.rear != nullptr) {
        q.rear->next = p;
    }
    else {
        q.front = p;
    }

    q.rear = p;
    q.size++;
}

// Добавление элемента в конец очереди
void enqueue(Queue& q, const char* x) {
    enqueueNode(q, createNode(x));
}

// Удаление элемента из начала очереди
bool dequeue(Queue& q) {
    if (q.front == nullptr) {
        return false;
    }

    QueueNode* p = detachFront(q);

    delete[] p->data;
    delete p;

    return true;
}

// Добавление элемента в начало очереди
void qPushFront(Queue& q, const char* x) {
    QueueNode* p = createNode(x);

    p->next = q.front;
    q.front = p;

    if (q.rear == nullptr) {
        q.rear = p;
    }

    q.size++;
}

void qInsertAt(Queue& q, int index, const char* x) {

    Queue temp = createQueue();
    int i = 0;

    // Переносим элементы до нужного индекса
    while (q.front != nullptr && i < index) {
        enqueueNode(temp, detachFront(q));
        i++;
    }

    // Добавляем новый элемент
    enqueue(temp, x);

    // Переносим оставшиеся элементы
    while (q.front != nullptr) {
        enqueueNode(temp, detachFront(q));
    }

    q = temp;
}

// Вставка элемента перед заданным элементом
void qInsertBefore(Queue& q, const char* target, const char* x) {
    Queue temp = createQueue();
    bool found = false;

    while (q.front != nullptr) {
        QueueNode* p = detachFront(q);

        if (!found && strcmp(p->data, target) == 0) {
            enqueue(temp, x);
            found = true;
        }

        enqueueNode(temp, p);
    }

    q = temp;
}

// Вставка элемента после заданного элемента
void qInsertAfter(Queue& q, const char* target, const char* x) {
    Queue temp = createQueue();
    bool found = false;

    while (q.front != nullptr) {
        QueueNode* p = detachFront(q);

        enqueueNode(temp, p);

        if (!found && strcmp(p->data, target) == 0) {
            enqueue(temp, x);
            found = true;
        }
    }

    q = temp;

}

// Удаление элемента по заданному индексу
bool qEraseAt(Queue& q, int index) {
    if (index < 0 || index >= q.size) {
        cout << "Неверный индекс\n";
        return false;
    }

    Queue temp = createQueue();
    int i = 0;

    while (i < index) {
        enqueueNode(temp, detachFront(q));
        i++;
    }

    // Удаляем найденный элемент
    QueueNode* p = detachFront(q);

    delete[] p->data;
    delete p;

    // Переносим оставшиеся элементы
    while (q.front != nullptr) {
        enqueueNode(temp, detachFront(q));
    }

    q = temp;

    return true;
}

// Удаление K элементов начиная с заданного индекса
void qEraseK(Queue& q, int index, int k) {
    if (index < 0 || k < 0) {
        return;
    }

    for (int i = 0; i < k; i++) {
        if (!qEraseAt(q, index)) {
            break;
        }
    }
}

// Добавление K элементов начиная с заданного индекса
void qInsertK(Queue& q, int index, int k) {
    if (index < 0 || k < 0) {
        return;
    }

    for (int i = 0; i < k; i++) {
        string x;

        cout << "Введите элемент: ";
        cin >> x;

        qInsertAt(q, index + i, x.c_str());
    }
}

// Вывод очереди
void qPrint(const Queue& q) {
    if (q.front == nullptr) {
        cout << "Очередь пустая\n";
        return;
    }

    QueueNode* p = q.front;
    int i = 0;

    cout << "Начало -> ";

    while (p != nullptr) {
        cout << "[" << i << "] " << p->data << " ";
        p = p->next;
        i++;
    }

    cout << "<- Конец\n";
}

// Сортировка очереди методом вставки по возрастанию
void qSortAscending(Queue& q) {
    Queue sorted = createQueue();
    int step = 1;

    cout << "\nНачало сортировки:\n";
    qPrint(q);

    while (q.front != nullptr) {
        cout << "\n--- Шаг " << step << " ---\n";

        // Извлекаем очередной элемент
        QueueNode* current = detachFront(q);

        cout << "Текущий элемент: " << current->data << endl;

        cout << "Осталось обработать:\n";
        qPrint(q);

        cout << "Уже отсортировано:\n";
        qPrint(sorted);

        Queue temp = createQueue();

        // Переносим элементы, которые меньше или равны текущему
        while (sorted.front != nullptr &&
               strcmp(sorted.front->data, current->data) <= 0) {
            enqueueNode(temp, detachFront(sorted));
        }

        // Вставляем текущий элемент
        enqueueNode(temp, current);

        // Переносим оставшиеся элементы
        while (sorted.front != nullptr) {
            enqueueNode(temp, detachFront(sorted));
        }

        sorted = temp;

        cout << "После вставки:\n";
        qPrint(sorted);

        step++;
    }

    q = sorted;

    qPrint(q);
}

// Полное удаление очереди
void qClear(Queue& q) {
    while (q.front != nullptr) {
        dequeue(q);
    }
}

// Главная функция
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Queue q = createQueue();

    int k, index;

    // 1. Создание исходной очереди
    cout << "=== СОЗДАНИЕ ОЧЕРЕДИ ===\n";

    enqueue(q, "Cherry");
    enqueue(q, "Apple");
    enqueue(q, "Orange");
    enqueue(q, "Banana");

    qPrint(q);

    // 2. Добавление элемента в начало
    cout << "\n=== ДОБАВЛЕНИЕ В НАЧАЛО ===\n";

    qPushFront(q, "Grape");
    qPrint(q);

    // 3. Добавление элемента в конец
    cout << "\n=== ДОБАВЛЕНИЕ В КОНЕЦ ===\n";

    enqueue(q, "Lemon");
    qPrint(q);

    // 4. Добавление элемента по индексу
    cout << "\n=== ДОБАВЛЕНИЕ ПО ИНДЕКСУ ===\n";

    qInsertAt(q, 2, "Kiwi");
    qPrint(q);

    // 5. Добавление после заданного элемента
    cout << "\n=== ДОБАВЛЕНИЕ ПОСЛЕ ЭЛЕМЕНТА ===\n";

    qInsertAfter(q, "Apple", "Mango");
    qPrint(q);

    // 6. Добавление перед заданным элементом
    cout << "\n=== ДОБАВЛЕНИЕ ПЕРЕД ЭЛЕМЕНТОМ ===\n";

    qInsertBefore(q, "Cherry", "Peach");
    qPrint(q);

    // 7. Удаление K элементов начиная с индекса
    cout << "\n=== УДАЛЕНИЕ K ЭЛЕМЕНТОВ ===\n";

    index = 2;
    k = 2;

    qEraseK(q, index, k);
    qPrint(q);

    // 8. Добавление K элементов начиная с индекса
    cout << "\n=== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ===\n";

    index = 2;
    k = 2;

    qInsertK(q, index, k);
    qPrint(q);

    // 9. Сортировка по возрастанию
    cout << "\n=== СОРТИРОВКА ПО ВОЗРАСТАНИЮ ===\n";

    qSortAscending(q);
    qPrint(q);

    // 10. Удаление элемента по индексу
    cout << "\n=== УДАЛЕНИЕ ПО ИНДЕКСУ ===\n";

    cout << "До удаления: ";
    qPrint(q);

    qEraseAt(q, 2);

    cout << "После удаления: ";
    qPrint(q);

    // 11. Удаление первого элемента очереди
    cout << "\n=== УДАЛЕНИЕ ИЗ НАЧАЛА (DEQUEUE) ===\n";

    dequeue(q);
    qPrint(q);

    // 12. Полная очистка очереди
    cout << "\n=== УДАЛЕНИЕ ОЧЕРЕДИ ===\n";

    qClear(q);
    qPrint(q);

    return 0;
}