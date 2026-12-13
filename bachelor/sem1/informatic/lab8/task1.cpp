
#include <iostream>
#include <windows.h>
#include <cstdio>
#include <cstring>

struct stad {
    int capacity;
    char name[99];
    char address[99];
    char sports[99];
};

using namespace std;

int sizeStadions(FILE* file) {
    stad stadion;
    bool f = 1;
    int size = 0;

    while (f != 0) {
        int read = fread(&stadion, sizeof(stad), 1, file);
        if (read == 1) {
            size++;
        } else {
            f = false;
            return size;
        }
    }
    return -1;
}

void insertData(stad& stadion) {
    cout << "Имя: "; cin.getline(stadion.name, 99);
    cout << "Адрес: "; cin.getline(stadion.address, 99);
    cout << "Виды спорта: "; cin.getline(stadion.sports, 99);
    cout << "Вместимость: "; cin >> stadion.capacity;
    cin.ignore();
}

void readData(stad& stadion) {
    cout << stadion.name << endl;
    cout << stadion.address << endl;
    cout << stadion.sports << endl;
    cout << stadion.capacity << endl;
}

void unpackData() {
    FILE* file = fopen("stad.dat", "rb");
    if (file == nullptr) {
        cout << "Ошибка открытия stad.dat!" << endl;
        return;
    }

    stad stadion;
    int size = sizeStadions(file);
    rewind(file);

    for (int i = 0; i < size; i++) {
        cout << "Стадион №" << i + 1 << endl;
        fread(&stadion, sizeof(stad), 1, file);
        readData(stadion);
    }
    fclose(file);
}

int findStad(char find[99]) {
    FILE* file = fopen("stad.dat", "rb");
    if (file == nullptr) {
        cout << "Ошибка открытия stad.dat!" << endl;
        return -1;
    }

    stad stadion;
    int size = sizeStadions(file);
    rewind(file);

    for (int i = 0; i < size; i++) {
        fread(&stadion, sizeof(stad), 1, file);
        if (strcmp(stadion.name, find) == 0) {
            fclose(file);
            return i;
        }
    }

    fclose(file);
    cout << "Ничего не найдено!" << endl;
    return -1;
}

int find() {
    char find[99];
    cout << "Поиск: "; cin.getline(find, 99);
    return findStad(find);
}

void deleteStad(int index) {
    stad stadion;
    FILE* file = fopen("stad.dat", "rb");
    FILE* filetmp = fopen("stad_tmp.dat", "wb");

    if (file == nullptr || filetmp == nullptr) {
        cout << "Ошибка открытия файла!" << endl;
        if (file != nullptr) fclose(file);
        if (filetmp != nullptr) fclose(filetmp);
        return;
    }

    int size = sizeStadions(file);
    rewind(file);

    for (int i = 0; i < size; i++) {
        fread(&stadion, sizeof(stad), 1, file);
        if (i != index) {
            fwrite(&stadion, sizeof(stad), 1, filetmp);
        }
    }

    fclose(file);
    fclose(filetmp);

    file = fopen("stad.dat", "wb");
    filetmp = fopen("stad_tmp.dat", "rb");

    if (file == nullptr || filetmp == nullptr) {
        cout << "Ошибка открытия файла!" << endl;
        if (file != nullptr) fclose(file);
        if (filetmp != nullptr) fclose(filetmp);
        return;
    }

    while (fread(&stadion, sizeof(stad), 1, filetmp) == 1) {
        fwrite(&stadion, sizeof(stad), 1, file);
    }

    fclose(file);
    fclose(filetmp);
}

void addStad(int number) {
    stad stadion;

    FILE* file = fopen("stad.dat", "rb");
    FILE* filetmp = fopen("stad_tmp.dat", "wb");

    if (file == nullptr || filetmp == nullptr) {
        cout << "Ошибка открытия файла!" << endl;
        if (file != nullptr) fclose(file);
        if (filetmp != nullptr) fclose(filetmp);
        return;
    }

    int size = sizeStadions(file);
    rewind(file);

    int current = 0;

    while (fread(&stadion, sizeof(stad), 1, file) == 1) {
        fwrite(&stadion, sizeof(stad), 1, filetmp);
        current++;

        if (current == number) {
            for (int i = 0; i < 2; i++) {
                cout << "стадион №" << i + 1 << endl;

                insertData(stadion);
                fwrite(&stadion, sizeof(stad), 1, filetmp);
            }
        }
    }

    fclose(file);
    fclose(filetmp);

    file = fopen("stad.dat", "wb");
    filetmp = fopen("stad_tmp.dat", "rb");

    if (file == nullptr || filetmp == nullptr) {
        cout << "Ошибка открытия файла!" << endl;
        if (file != nullptr) fclose(file);
        if (filetmp != nullptr) fclose(filetmp);
        return;
    }

    while (fread(&stadion, sizeof(stad), 1, filetmp) == 1) {
        fwrite(&stadion, sizeof(stad), 1, file);
    }

    fclose(file);
    fclose(filetmp);
}


int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Формирование исходного файла
    FILE* file = fopen("stad.dat", "wb");
    if (file == nullptr) {
        cout << "Ошибка создания файла!" << endl;
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        cout << "Стадион №" << i + 1 << endl;
        stad stadion;
        insertData(stadion);
        fwrite(&stadion, sizeof(stad), 1, file);
    }
    fclose(file);

    // Вывод исходного файла
    cout << "\nИсходное содержимое файла:\n";
    unpackData();

    // Удаление стадиона по названию
    cout << "\nУдаление стадиона:\n";
    int index = find();

    if (index != -1) {
        deleteStad(index);
    }

    // Вывод файла после удаления
    cout << "\nСодержимое после удаления:\n";
    unpackData();

    // Добавление двух стадионов
    int number;
    cout << "\nПосле какого номера добавить два стадиона? ";
    cin >> number;
    cin.ignore();

    addStad(number);

    // Итоговое содержимое файла
    cout << "\nИтоговое содержимое файла:\n";
    unpackData();

    return 0;
}

