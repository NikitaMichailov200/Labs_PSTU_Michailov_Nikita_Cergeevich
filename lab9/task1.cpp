
#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

FILE* createFile() {
    FILE* file = fopen("F1.txt", "w+");

    if (file == NULL) {
        cout << "Ошибка открытия файла!\n";
        return NULL;
    }

    string line;

    for (int i = 0; i < 10; i++) {
        cout << "Введите строку " << i + 1 << ": ";
        getline(cin, line);

        fputs(line.c_str(), file);
        fputs("\n", file);
    }

    rewind(file);
    return file;
}


FILE* deporterA(int N1, int N2) {
    FILE* file = fopen("F1.txt", "r");
    FILE* res = fopen("F2.txt", "w+");

    if (file == NULL || res == NULL) {
        cout << "Ошибка открытия файла!\n";

        if (file != NULL) fclose(file);
        if (res != NULL) fclose(res);

        return NULL;
    }

    char line[256];
    int i = 0;

    while (fgets(line, 256, file) != NULL) {
        i++;

        if (i >= N1 && i <= N2 &&
            strstr(line, "А") == NULL && strstr(line, "а") == NULL) {
            fputs(line, res);
        }
    }

    fclose(file);

    rewind(res);
    return res;
}


void printFile(FILE* file) {
    if (file == NULL) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    char line[256];

    while (fgets(line, 256, file) != NULL) {
        cout << line;
    }

    fclose(file);
}

int countVowels(char* line) {
    const char* vowels[] = {
        "А", "Е", "Ё", "И", "О",
        "У", "Ы", "Э", "Ю", "Я",
        "а", "е", "ё", "и", "о",
        "у", "ы", "э", "ю", "я"
    };

    int count = 0;

    for (int i = 0; i < 20; i++) {
        char* pos = line;

        while ((pos = strstr(pos, vowels[i])) != NULL) {
            count++;
            pos += strlen(vowels[i]);
        }
    }

    return count;
}

int findMaxVowels(int& maxCount) {
    FILE* file = fopen("F2.txt", "r");

    if (file == NULL) {
        cout << "Ошибка открытия файла!\n";
        return -1;
    }

    char line[256];

    int i = 0;
    int maxNumber = 0;
    maxCount = -1;

    while (fgets(line, 256, file) != NULL) {
        i++;

        int count = countVowels(line);

        if (count > maxCount) {
            maxCount = count;
            maxNumber = i;
        }
    }

    fclose(file);

    return maxNumber;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    printFile(createFile());

    printFile(deporterA(3, 10));

    int maxCount;
    cout << "Строка с максимальным количеством гласных: " << findMaxVowels(maxCount) << endl;

    return 0;
}
