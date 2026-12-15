#include <iostream>
#include <fstream>
#include <cstring>
#include <windows.h>
using namespace std;

struct Node {
    char* key;
    Node* next;
    Node* prev;
};

Node* createNode(const char* str) {
    Node* p = new Node;
    p->key = new char[strlen(str) + 1];
    strcpy(p->key, str);
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void add(Node*& head, const char* str, int pos) {
    Node* p = createNode(str);

    if (head == NULL || pos <= 1) {
        p->next = head;
        if (head != NULL) head->prev = p;
        head = p;
        return;
    }

    Node* cur = head;
    int i = 1;

    while (cur->next != NULL && i < pos - 1) {
        cur = cur->next;
        i++;
    }

    p->next = cur->next;
    p->prev = cur;

    if (cur->next != NULL)
        cur->next->prev = p;

    cur->next = p;
}

void removeNode(Node*& head, int pos) {
    if (head == NULL) return;

    Node* p = head;

    for (int i = 1; p != NULL && i < pos; i++)
        p = p->next;

    if (p == NULL) {
        cout << "Элемент не найден!\n";
        return;
    }

    if (p->prev != NULL)
        p->prev->next = p->next;
    else
        head = p->next;

    if (p->next != NULL)
        p->next->prev = p->prev;

    delete[] p->key;
    delete p;
}

void print(Node* head) {
    if (head == NULL) {
        cout << "Список пустой\n";
        return;
    }

    Node* p = head;
    int i = 1;

    while (p != NULL) {
        cout << i++ << ". " << p->key << endl;
        p = p->next;
    }
}

void save(Node* head) {
    ofstream file("list.txt");

    if (!file) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Node* p = head;
    while (p != NULL) {
        file << p->key << endl;
        p = p->next;
    }

    file.close();
    cout << "Список сохранён в файл!\n";
}

void destroy(Node*& head) {
    while (head != NULL) {
        Node* p = head;
        head = head->next;
        delete[] p->key;
        delete p;
    }
}

void load(Node*& head) {
    ifstream file("list.txt");

    if (!file) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    destroy(head);

    char str[256];
    while (file.getline(str, 256))
        add(head, str, 100000);

    file.close();
    cout << "Список восстановлен!\n";
}

void createList(Node*& head, int n) {
    char str[256];

    for (int i = 0; i < n; i++) {
        cout << "Введите строку: ";
        cin.getline(str, 256);
        add(head, str, 100000);
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Node* head = NULL;
    int n, k, pos;

    cout << "Количество элементов: ";
    cin >> n;
    cin.ignore();

    createList(head, n);

    cout << "\nИсходный список:\n";
    print(head);

    cout << "\nСколько элементов удалить: ";
    cin >> k;

    for (int i = 0; i < k; i++) {
        cout << "Номер элемента для удаления: ";
        cin >> pos;
        removeNode(head, pos);
        print(head);
    }

    cout << "\nСколько элементов добавить: ";
    cin >> k;

    for (int i = 0; i < k; i++) {
        char str[256];
        cout << "Номер позиции: ";
        cin >> pos;
        cin.ignore();

        cout << "Введите строку: ";
        cin.getline(str, 256);

        add(head, str, pos);
        print(head);
    }

    save(head);

    cout << "\nУничтожение списка:\n";
    destroy(head);
    print(head);

    cout << "\nВосстановление списка:\n";
    load(head);
    print(head);

    destroy(head);
    return 0;
}
