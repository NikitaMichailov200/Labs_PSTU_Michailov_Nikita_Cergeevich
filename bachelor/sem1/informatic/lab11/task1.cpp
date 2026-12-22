
#include <iostream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

struct Node {
    char* data;
    Node* next;
};

// Создание узла
Node* createNode(const char* c, Node* next) {
    Node* p = new Node;
    p->data = new char[strlen(c) + 1];
    strcpy(p->data, c);
    p->next = next;
    return p;
}

// Добавление в начало
void pushFront(Node*& h, const char* x) {
    h = createNode(x, h);
}

// Добавление в конец
void pushBack(Node*& h, const char* x) {
    Node* p = createNode(x, nullptr);

    if (h == nullptr) {
        h = p;
        return;
    }

    Node* t = h;

    while (t->next != nullptr) {
        t = t->next;
    }

    t->next = p;
}

// Добавление по индексу
void insertAt(Node*& h, int index, const char* x) {
    if (index < 0) {
        cout << "Неверный индекс\n";
        return;
    }

    if (index == 0) {
        pushFront(h, x);
        return;
    }

    Node* t = h;

    for (int i = 0; i < index - 1; i++) {
        if (t == nullptr) {
            cout << "Неверный индекс\n";
            return;
        }
        t = t->next;
    }

    if (t == nullptr) {
        cout << "Неверный индекс\n";
        return;
    }

    Node* p = createNode(x, t->next);
    t->next = p;
}

// Добавление после элемента
void insertAfter(Node* h, const char* target, const char* x) {
    Node* t = h;

    while (t != nullptr && strcmp(t->data, target) != 0) {
        t = t->next;
    }

    if (t == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    Node* p = createNode(x, t->next);
    t->next = p;
}

// Добавление перед элементом
void insertBefore(Node*& h, const char* target, const char* x) {
    if (h == nullptr) {
        cout << "Список пуст\n";
        return;
    }

    if (strcmp(h->data, target) == 0) {
        pushFront(h, x);
        return;
    }

    Node* t = h;

    while (t->next != nullptr &&
           strcmp(t->next->data, target) != 0) {
        t = t->next;
    }

    if (t->next == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    Node* p = createNode(x, t->next);
    t->next = p;
}

// Удаление по индексу
bool eraseAt(Node*& h, int index) {
    if (h == nullptr || index < 0) {
        cout << "Неверный индекс\n";
        return false;
    }

    if (index == 0) {
        Node* t = h;
        h = h->next;

        delete[] t->data;
        delete t;

        return true;
    }

    Node* t = h;

    for (int i = 0; i < index - 1; i++) {
        if (t == nullptr || t->next == nullptr) {
            cout << "Неверный индекс\n";
            return false;
        }

        t = t->next;
    }

    if (t->next == nullptr) {
        cout << "Неверный индекс\n";
        return false;
    }

    Node* temp = t->next;
    t->next = temp->next;

    delete[] temp->data;
    delete temp;

    return true;
}

// Удаление K элементов подряд
void eraseK(Node*& h, int index, int k) {
    if (k < 0) return;

    for (int i = 0; i < k; i++) {
        if (!eraseAt(h, index)) {
            break;
        }
    }
}

// Добавление K элементов подряд
void insertK(Node*& h, int index, int k) {
    if (k < 0) return;

    for (int i = 0; i < k; i++) {
        string x;

        cout << "Введите элемент: ";
        cin >> x;

        insertAt(h, index + i, x.c_str());
    }
}

// Сортировка по возрастанию
void sortAscending(Node*& h) {
    Node* sorted = nullptr;

    while (h != nullptr) {
        Node* current = h;
        h = h->next;

        if (sorted == nullptr ||
            strcmp(current->data, sorted->data) < 0) {

            current->next = sorted;
            sorted = current;
        }
        else {
            Node* t = sorted;

            while (t->next != nullptr &&
                   strcmp(t->next->data, current->data) < 0) {
                t = t->next;
            }

            current->next = t->next;
            t->next = current;
        }
    }

    h = sorted;
}

// Сортировка по убыванию
void sortDescending(Node*& h) {
    Node* sorted = nullptr;

    while (h != nullptr) {
        Node* current = h;
        h = h->next;

        if (sorted == nullptr ||
            strcmp(current->data, sorted->data) > 0) {

            current->next = sorted;
            sorted = current;
        }
        else {
            Node* t = sorted;

            while (t->next != nullptr &&
                   strcmp(t->next->data, current->data) > 0) {
                t = t->next;
            }

            current->next = t->next;
            t->next = current;
        }
    }

    h = sorted;
}

// Вывод списка
void printList(Node* h) {
    Node* t = h;

    while (t != nullptr) {
        cout << t->data << " ";
        t = t->next;
    }

    cout << endl;
}

// Очистка списка
void clearList(Node*& h) {
    while (h != nullptr) {
        Node* t = h;
        h = h->next;

        delete[] t->data;
        delete t;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Node* h = nullptr;

    int k, index;

    // 1. Создание исходного списка
    cout << "=== СОЗДАНИЕ СПИСКА ===\n";

    pushBack(h, "Cherry");
    pushBack(h, "Apple");
    pushBack(h, "Orange");
    pushBack(h, "Banana");

    printList(h);


    // 2. Добавление элемента в начало
    cout << "\n=== ДОБАВЛЕНИЕ В НАЧАЛО ===\n";

    pushFront(h, "Grape");
    printList(h);


    // 3. Добавление элемента в конец
    cout << "\n=== ДОБАВЛЕНИЕ В КОНЕЦ ===\n";

    pushBack(h, "Lemon");
    printList(h);


    // 4. Добавление элемента по индексу
    cout << "\n=== ДОБАВЛЕНИЕ ПО ИНДЕКСУ ===\n";

    insertAt(h, 2, "Kiwi");
    printList(h);


    // 5. Добавление после заданного элемента
    cout << "\n=== ДОБАВЛЕНИЕ ПОСЛЕ ЭЛЕМЕНТА ===\n";

    insertAfter(h, "Apple", "Mango");
    printList(h);


    // 6. Добавление перед заданным элементом
    cout << "\n=== ДОБАВЛЕНИЕ ПЕРЕД ЭЛЕМЕНТОМ ===\n";

    insertBefore(h, "Cherry", "Peach");
    printList(h);


    // 7. Удаление K элементов начиная с индекса
    cout << "\n=== УДАЛЕНИЕ K ЭЛЕМЕНТОВ ===\n";

    index = 2;
    k = 2;

    eraseK(h, index, k);
    printList(h);


    // 8. Добавление K элементов начиная с индекса
    cout << "\n=== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ===\n";

    index = 2;
    k = 2;

    insertK(h, index, k);
    printList(h);


    // 9. Сортировка по возрастанию
    cout << "\n=== СОРТИРОВКА ПО ВОЗРАСТАНИЮ ===\n";

    sortAscending(h);
    printList(h);


    // 10. Сортировка по убыванию
    cout << "\n=== СОРТИРОВКА ПО УБЫВАНИЮ ===\n";

    sortDescending(h);
    printList(h);

    cout << "\n=== УДАЛЕНИЕ по индексу ===\n";
    cout << "До удаления: ";
    printList(h);

    eraseAt(h, 2);

    cout << "После удаления: ";
    printList(h);


    // 11. Очистка списка
    cout << "\n=== УДАЛЕНИЕ СПИСКА ===\n";

    clearList(h);
    printList(h);

    return 0;
}
