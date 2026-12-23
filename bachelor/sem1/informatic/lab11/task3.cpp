#include <iostream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

// Узел стека
struct StackNode {
    char* data;
    StackNode* next;
};

// Структура стека
struct Stack {
    StackNode* top;
};

// Создание нового узла
StackNode* createNode(const char* x) {
    StackNode* p = new StackNode;

    p->data = new char[strlen(x) + 1];
    strcpy(p->data, x);

    p->next = nullptr;

    return p;
}

// Создание пустого стека
Stack createStack() {
    Stack s;
    s.top = nullptr;

    return s;
}

// Извлечение верхнего узла без удаления памяти
StackNode* detachTop(Stack& s) {
    if (s.top == nullptr)
        return nullptr;

    StackNode* p = s.top;

    s.top = s.top->next;
    p->next = nullptr;

    return p;
}

// Добавление готового узла на вершину
void pushNode(Stack& s, StackNode* p) {
    p->next = s.top;
    s.top = p;
}

// Добавление элемента на вершину стека
void push(Stack& s, const char* x) {
    pushNode(s, createNode(x));
}

// Удаление элемента с вершины стека
bool pop(Stack& s) {
    if (s.top == nullptr)
        return false;

    StackNode* p = detachTop(s);

    delete[] p->data;
    delete p;

    return true;
}

// Вывод стека
void printStack(const Stack& s) {
    if (s.top == nullptr) {
        cout << "Стек пустой\n";
        return;
    }

    StackNode* p = s.top;
    int i = 0;

    cout << "Вершина -> ";

    while (p != nullptr) {
        cout << "[" << i << "] " << p->data << " ";
        p = p->next;
        i++;
    }

    cout << "<- Дно\n";
}

// Добавление элемента в конец стека
void pushBack(Stack& s, const char* x) {
    Stack temp = createStack();

    while (s.top != nullptr) {
        pushNode(temp, detachTop(s));
    }


    push(s, x);

    while (temp.top != nullptr) {
        pushNode(s, detachTop(temp));
    }
}

void insertAt(Stack& s, int index, const char* x) {

    Stack temp = createStack();
    int i = 0;

    while (s.top != nullptr && i < index) {
        pushNode(temp, detachTop(s));
        i++;
    }

    push(s, x);

    while (temp.top != nullptr) {
        pushNode(s, detachTop(temp));
    }
}

// Вставка элемента перед заданным элементом
void insertBefore(Stack& s, const char* target, const char* x) {
    Stack temp = createStack();

    while (s.top != nullptr &&
           strcmp(s.top->data, target) != 0) {
        pushNode(temp, detachTop(s));
    }
    
    push(s, x);
    

    while (temp.top != nullptr) {
        pushNode(s, detachTop(temp));
    }
}

// Вставка элемента после заданного элемента
void insertAfter(Stack& s, const char* target, const char* x) {
    Stack temp = createStack();

    while (s.top != nullptr &&
           strcmp(s.top->data, target) != 0) {
        pushNode(temp, detachTop(s));
    }
    
    StackNode* targetNode = detachTop(s);

    push(s, x);

    pushNode(s, targetNode);
    

    while (temp.top != nullptr) {
        pushNode(s, detachTop(temp));
    }
}

// Удаление элемента по заданному индексу
bool eraseAt(Stack& s, int index) {
    if (index < 0)
        return false;

    Stack temp = createStack();
    int i = 0;

    while (s.top != nullptr && i < index) {
        pushNode(temp, detachTop(s));
        i++;
    }

    bool found = pop(s);

    while (temp.top != nullptr) {
        pushNode(s, detachTop(temp));
    }

    return found;
}

// Удаление K элементов начиная с заданного индекса
void eraseK(Stack& s, int index, int k) {
    if (index < 0 || k < 0)
        return;

    for (int i = 0; i < k; i++) {
        if (!eraseAt(s, index))
            break;
    }
}

// Добавление K элементов начиная с заданного индекса
void insertK(Stack& s, int index, int k) {
    if (index < 0 || k < 0)
        return;

    for (int i = 0; i < k; i++) {
        string x;

        cout << "Введите элемент: ";
        cin >> x;

        insertAt(s, index + i, x.c_str());
    }
}

// Сортировка стека методом вставки по возрастанию
void sortAscending(Stack& s) {
    StackNode* sorted = nullptr;
    int step = 1;

    cout << "\nНачало сортировки:\n";
    printStack(s);

    while (s.top != nullptr) {
        cout << "\n--- Шаг " << step << " ---\n";

        StackNode* current = detachTop(s);

        cout << "Текущий элемент: " << current->data << endl;

        cout << "Осталось обработать:\n";
        if (s.top == nullptr) {
            cout << "пусто\n";
        }
        else {
            Stack view;
            view.top = s.top;
            printStack(view);
        }

        cout << "Уже отсортировано:\n";
        if (sorted == nullptr) {
            cout << "пусто\n";
        }
        else {
            Stack view;
            view.top = sorted;
            printStack(view);
        }

        if (sorted == nullptr ||
            strcmp(current->data, sorted->data) < 0) {

            current->next = sorted;
            sorted = current;
        }
        else {
            StackNode* p = sorted;

            while (p->next != nullptr &&
                   strcmp(p->next->data, current->data) <= 0) {
                p = p->next;
            }

            current->next = p->next;
            p->next = current;
        }

        cout << "После вставки:\n";

        Stack view;
        view.top = sorted;
        printStack(view);

        step++;
    }

    s.top = sorted;

    printStack(s);
}
// Полное удаление стека
void clearStack(Stack& s) {
    while (s.top != nullptr) {
        pop(s);
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Stack s = createStack();

    cout << "Создание стека:\n";

    push(s, "Cherry");
    push(s, "Orange");
    push(s, "Apple");
    push(s, "Banana");

    printStack(s);

    cout << "\nДобавление элемента в начало (вершину):\n";
    push(s, "Grape");
    printStack(s);

    cout << "\nДобавление элемента в конец:\n";
    pushBack(s, "Kiwi");
    printStack(s);

    cout << "\nДобавление элемента по индексу 2:\n";
    insertAt(s, 2, "Peach");
    printStack(s);

    cout << "\nВставка элемента перед Orange:\n";
    insertBefore(s, "Orange", "Lemon");
    printStack(s);

    cout << "\nВставка элемента после Apple:\n";
    insertAfter(s, "Apple", "Melon");
    printStack(s);

    cout << "\nУдаление 2 элементов начиная с индекса 1:\n";
    eraseK(s, 1, 2);
    printStack(s);

    cout << "\nДобавление 2 элементов начиная с индекса 2:\n";
    insertK(s, 2, 2);
    printStack(s);

    cout << "\nСортировка по возрастанию:\n";
    sortAscending(s);
    printStack(s);

    cout << "\nУдаление элемента с индексом 2:\n";
    eraseAt(s, 2);
    printStack(s);

    cout << "\nУдаление верхнего элемента (pop):\n";
    pop(s);
    printStack(s);

    cout << "\nПолное удаление стека:\n";
    clearStack(s);
    printStack(s);

    return 0;
}