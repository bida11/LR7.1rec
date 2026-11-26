//Знайти кількість і суму від’ємних елементів матриці, не кратних 4, замінити їх нулями та впорядкувати рядки матриці рекурсивним способом.
// Лабораторна робота 7.2 Rec
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

void fillMatrix(int** a, int rows, int cols, int k = 0);
void printMatrix(int** a, int rows, int cols, int k = 0);
void processTargets(int** a, int rows, int cols,
    int& count, int& sum, int k = 0);
bool rowGreater(int* a, int* b);
void bubblePass(int** a, int n, int i = 0);
void sortRows(int** a, int n);
void printGreater10(int** a, int rows, int cols, int k = 0);

#ifndef UNIT_TEST
int main()
{
    const int rows = 3, cols = 3;

    int** a = new int* [rows];

    for (int i = 0; i < rows; i++)
        a[i] = new int[cols];

    srand(time(0));

    fillMatrix(a, rows, cols);

    cout << "Original matrix:\n";
    printMatrix(a, rows, cols);

    int count = 0, sum = 0;

    processTargets(a, rows, cols, count, sum);

    cout << "Count = " << count << endl;
    cout << "Sum = " << sum << endl;

    cout << "After replacement:\n";
    printMatrix(a, rows, cols);

    sortRows(a, rows);

    cout << "After sorting:\n";
    printMatrix(a, rows, cols);

    cout << "Elements greater than 10:\n";
    printGreater10(a, rows, cols);

    for (int i = 0; i < rows; i++)
        delete[] a[i];

    delete[] a;

    return 0;
}
#endif

void fillMatrix(int** a, int rows, int cols, int k)
{
    if (k == rows * cols)
        return;

    a[k / cols][k % cols] = rand() % 32 - 17;

    fillMatrix(a, rows, cols, k + 1);
}

void printMatrix(int** a, int rows, int cols, int k)
{
    if (k == rows * cols)
        return;

    cout << setw(5) << a[k / cols][k % cols];

    if (k % cols == cols - 1)
        cout << endl;

    printMatrix(a, rows, cols, k + 1);
}

void processTargets(int** a, int rows, int cols,
    int& count, int& sum, int k)
{
    if (k == rows * cols)
        return;

    int i = k / cols;
    int j = k % cols;

    if (a[i][j] < 0 && a[i][j] % 4 != 0)
    {
        count++;
        sum += a[i][j];
        a[i][j] = 0;
    }

    processTargets(a, rows, cols, count, sum, k + 1);
}

bool rowGreater(int* a, int* b)
{
    if (a[0] != b[0])
        return a[0] > b[0];

    if (a[1] != b[1])
        return a[1] > b[1];

    return a[2] > b[2];
}

void bubblePass(int** a, int n, int i)
{
    if (i >= n - 1)
        return;

    if (rowGreater(a[i], a[i + 1]))
    {
        int* temp = a[i];
        a[i] = a[i + 1];
        a[i + 1] = temp;
    }

    bubblePass(a, n, i + 1);
}

void sortRows(int** a, int n)
{
    if (n <= 1)
        return;

    bubblePass(a, n);

    sortRows(a, n - 1);
}

void printGreater10(int** a, int rows, int cols, int k)
{
    if (k == rows * cols)
        return;

    int i = k / cols;
    int j = k % cols;

    if (a[i][j] > 10)
        cout << a[i][j] << endl;

    printGreater10(a, rows, cols, k + 1);
}