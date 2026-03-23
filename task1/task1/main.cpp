#include <iostream>
#include <clocale>
#include <sstream>
#include <string>
#include <cassert>
#include <limits>

using namespace std;



static int** inputMatrix(int rows, int cols) {
    int** matrix = new int* [rows];
    for (int i = 0; i < rows; i++)
        matrix[i] = new int[cols];

    cout << "Введите построчно элементы матрицы:" << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
     
    for (int i = 0; i < rows; i++) {
        while (true) {
            string line;
            cout << "Строка " << i + 1 << ": ";
            getline(cin, line);

            istringstream stream(line);
            int count = 0;
            int value;
            bool ok = true;

            while (stream >> value) {
                if (count < cols) {
                    matrix[i][count] = value;
                    count++;
                }
                else {
                    ok = false;
                    break;
                }
            }

            if (count < cols) ok = false;
            if (ok) break;
            else cout << "Ошибка! Число столбцов равно " << cols << endl;
        }
    }
    return matrix;
}

static void printMatrix(int** matrix, int rows, int cols) {
    cout << "\nРезультат:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }
}

static void freeMatrix(int** matrix, int rows) {
    if (!matrix) return;
    for (int i = 0; i < rows; i++)
        delete[] matrix[i];
    delete[] matrix;
}

static void swapColumns(int** matrix, int rows, int cols) {
    for (int j = 0; j < cols - 1; j += 2)
        for (int i = 0; i < rows; i++)
            swap(matrix[i][j], matrix[i][j + 1]);
}




static void testSwapColumnsBasic() {
    int rows = 2, cols = 4;
    int** testMatrix = new int* [rows];

    for (int i = 0; i < rows; i++) {
        testMatrix[i] = new int[cols];
        for (int j = 0; j < cols; j++)
            testMatrix[i][j] = i * cols + j + 1;
    }

    int expected[2][4] = { {2, 1, 4, 3}, {6, 5, 8, 7} };

    swapColumns(testMatrix, rows, cols);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            assert(testMatrix[i][j] == expected[i][j] && "Тест 1 не пройден");

    freeMatrix(testMatrix, rows);
}

static void testSwapColumnsTwoElements() {
    int rows = 1, cols = 2;
    int** testMatrix = new int* [rows];
    testMatrix[0] = new int[cols] {10, 20};

    swapColumns(testMatrix, rows, cols);

    assert(testMatrix[0][0] == 20 && testMatrix[0][1] == 10 && "Тест 2 не пройден");

    freeMatrix(testMatrix, rows);
}

static void testSwapColumnsOddCols() {
    int rows = 2, cols = 3;
    int** testMatrix = new int* [rows];

    for (int i = 0; i < rows; i++) {
        testMatrix[i] = new int[cols];
        for (int j = 0; j < cols; j++)
            testMatrix[i][j] = j + 1;
    }

    swapColumns(testMatrix, rows, cols);

    for (int i = 0; i < rows; i++) {
        assert(testMatrix[i][0] == 2 && "Тест 3 не пройден");
        assert(testMatrix[i][1] == 1 && "Тест 3 не пройден");
        assert(testMatrix[i][2] == 3 && "Тест 3 не пройден");
    }

    freeMatrix(testMatrix, rows);
}



int main() {
    setlocale(LC_ALL, "Russian");
    cout << "Поменять местами четные и нечётные столбцы матрицы\n\n\n";

    cout << "Запуск тестов...\n";
    testSwapColumnsBasic();
    testSwapColumnsTwoElements();
    testSwapColumnsOddCols();
    cout << "Все тесты пройдены успешно!\n";

    int rows, cols;
    cout << "\nВведите количество строк: ";
    cin >> rows;
    cout << "Введите количество столбцов: ";
    cin >> cols;

    int** matrix = inputMatrix(rows, cols);
    swapColumns(matrix, rows, cols);
    printMatrix(matrix, rows, cols);
    freeMatrix(matrix, rows);

    return 0;
}