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
            cout << a[i][j] << " ";
        cout << endl;
    }
}

void transform(int** a, int** b, int n, int m) {
    int row = 0, col = 0;

    // Ищем строку и столбец максимального элемента.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] > a[row][col]) {
                row = i;
                col = j;
            }
        }
    }

    cout << "Максимум: " << a[row][col] << endl;
    cout << "Строка: " << row + 1 << ", столбец: " << col + 1 << endl;

    // x и y — индексы в новой матрице.
    int x = 0;
    for (int i = 0; i < n; i++) {
        if (i != row) {
            int y = 0;
            for (int j = 0; j < m; j++) {
                if (j != col) {
                    b[x][y] = a[i][j];
                    y++;
                }
            }
            x++;
        }
    }
}

void removeArray(int** a, int n) {
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;
}

int main() {
    int n, m;
    cout << "Введите количество строк и столбцов: ";
    cin >> n >> m;
    if (n < 2 || m < 2) {
        cout << "Нужно хотя бы две строки и два столбца." << endl;
        return 0;
    }

    int** a = create(n, m);
    cout << "Введите элементы матрицы:" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    cout << "Исходная матрица:" << endl;
    print(a, n, m);
    int** b = create(n - 1, m - 1);
    transform(a, b, n, m);
    cout << "Полученная матрица:" << endl;
    print(b, n - 1, m - 1);

    removeArray(a, n);
    removeArray(b, n - 1);
    return 0;
