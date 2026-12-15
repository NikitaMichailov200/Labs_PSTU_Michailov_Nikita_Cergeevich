
#include <iostream>
using namespace std;

int** create(int n, int m) {
    int** a = new int*[n];

    for (int i = 0; i < n; i++)
        a[i] = new int[m];

    return a;
}

void print(int** a, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }
}

void remove(int** a, int n, int m, int minRow, int minCol) {
    int** b = create(n - 1, m - 1);

    for (int i = 0, x = 0; i < n; i++) {
        if (i == minRow) continue;

        for (int j = 0, y = 0; j < m; j++) {
            if (j == minCol) continue;

            b[x][y++] = a[i][j];
        }
        x++;
    }

    cout << "\nРезультат:\n";
    print(b, n - 1, m - 1);

    for (int i = 0; i < n - 1; i++)
        delete[] b[i];
    delete[] b;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n, m;
    cout << "Введите количество строк и столбцов: ";
    cin >> n >> m;

    if (n < 2 || m < 2) {
        cout << "Размер матрицы должен быть не меньше 2x2";
        return 0;
    }

    int** a = create(n, m);

    cout << "Введите элементы матрицы:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    cout << "\nИсходная матрица:\n";
    print(a, n, m);

    int minRow = 0, minCol = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] < a[minRow][minCol]) {
                minRow = i;
                minCol = j;
            }

    cout << "\nМинимальный элемент: " << a[minRow][minCol];
    cout << "\nСтрока: " << minRow + 1;
    cout << "\nСтолбец: " << minCol + 1 << endl;

    remove(a, n, m, minRow, minCol);

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}
