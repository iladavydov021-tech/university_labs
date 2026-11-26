#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

using namespace std;

const double EPS = 1e-6;

bool isZero(double val) {
    return fabs(val) < EPS;
}

// Копирование матрицы
double** copyMatrix(int m, int n, double** src) {
    double** dst = new double* [m];
    for (int i = 0; i < m; i++) {
        dst[i] = new double[n];
        for (int j = 0; j < n; j++) {
            dst[i][j] = src[i][j];
        }
    }
    return dst;
}

// Метод Гаусса-Жордана
void gauss(int m, int n, double** matrix) {
    int col = 0, row = 0;
    while (row < m && col < n) {
        int os = row;
        for (int i = row + 1; i < m; i++) {
            if (fabs(matrix[i][col]) > fabs(matrix[os][col])) {
                os = i;
            }
        }
        if (isZero(matrix[os][col])) {
            col++;
            continue;
        }
        if (os != row) {
            for (int i = 0; i <= n; i++) {
                swap(matrix[row][i], matrix[os][i]);
            }
        }
        double os_value = matrix[row][col];
        for (int j = col; j <= n; j++) {
            matrix[row][j] /= os_value;
        }
        for (int i = 0; i < m; i++) {
            if (i != row) {
                double factor = matrix[i][col];
                for (int j = col; j <= n; j++) {
                    matrix[i][j] -= factor * matrix[row][j];
                }
            }
        }
        row++;
        col++;
    }
}

// Проверка типа решения
int checkSolution(int m, int n, double** matrix) {
    for (int i = 0; i < m; i++) {
        bool allZero = true;
        for (int j = 0; j < n; j++) {
            if (!isZero(matrix[i][j])) {
                allZero = false;
                break;
            }
        }
        if (allZero && !isZero(matrix[i][n])) return 0;
    }
    int rank = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (fabs(matrix[i][j] - 1.0) < EPS) {
                rank++;
                break;
            }
        }
    }
    return (rank < n) ? 2 : 1;
}

// Решение системы
int solveSystem(int m, int n, double** origMatrix, vector<double>& solution) {
    double** matrix = copyMatrix(m, n + 1, origMatrix);
    gauss(m, n, matrix);
    int type = checkSolution(m, n, matrix);
    if (type == 1) {
        solution.resize(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (fabs(matrix[j][i] - 1.0) < EPS) {
                    solution[i] = matrix[j][n];
                    break;
                }
            }
        }
    }
    for (int i = 0; i < m; i++) delete[] matrix[i];
    delete[] matrix;
    return type;
}

int main() {
    setlocale(LC_ALL, "Russian");

    double a1, b1, c1, a2, b2, c2;
    cout << "Line 1 (a b c): ";
    cin >> a1 >> b1 >> c1;
    cout << "Line 2 (a b c): ";
    cin >> a2 >> b2 >> c2;

    // Матрица 2x3
    double** matrix = new double* [2];
    for (int i = 0; i < 2; i++) matrix[i] = new double[3];
    matrix[0][0] = a1; matrix[0][1] = b1; matrix[0][2] = c1;
    matrix[1][0] = a2; matrix[1][1] = b2; matrix[1][2] = c2;

    vector<double> sol;
    int res = solveSystem(2, 2, matrix, sol);

    // Простой вывод результата
    if (res == 0) {
        cout << "No solution" << endl;
    }
    else if (res == 1) {
        cout << "Point: (" << sol[0] << ", " << sol[1] << ")" << endl;

        // Сохранение данных для графика
        ofstream f("plot_data_A.txt");
        f << a1 << " " << b1 << " " << c1 << "\n";
        f << a2 << " " << b2 << " " << c2 << "\n";
        f << sol[0] << " " << sol[1] << "\n";
        f.close();

        // Запуск Python (выберите нужное)
        system("python visualize_A.py");
    }
    else {
        cout << "Infinite solutions" << endl;
    }

    // Очистка памяти
    for (int i = 0; i < 2; i++) delete[] matrix[i];
    delete[] matrix;

    cin.ignore(); cin.get();
    return 0;
}