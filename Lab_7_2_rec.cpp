#include <iostream>
#include <iomanip>
#include <time.h>
#include <windows.h>

using namespace std;

void CreateRow(int** a, const int rowNo, const int colCount, const int Low, const int High, int colNo);
void CreateRows(int** a, const int rowCount, const int colCount, const int Low, const int High, int rowNo);
void PrintRow(int** a, const int rowNo, const int colCount, int colNo);
void PrintRows(int** a, const int rowCount, const int colCount, int rowNo);

// Рекурсивний пошук
int FindMinInCol(int** a, const int rowCount, int colNo, int rowNo, int minVal);
void SumMinRecursive(int** a, const int rowCount, const int colCount, int colNo, int& sum);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    int rowCount, colCount;
    cout << "N (рядків) = "; cin >> rowCount;
    cout << "K (стовпчиків) = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    CreateRows(a, rowCount, colCount, 1, 50, 0);
    PrintRows(a, rowCount, colCount, 0);

    int totalSum = 0;
    SumMinRecursive(a, rowCount, colCount, 0, totalSum);

    cout << "Рекурсивна сума мінімумів парних стовпців: " << totalSum << endl;

    for (int i = 0; i < rowCount; i++) delete[] a[i];
    delete[] a;
    return 0;
}

// Рекурсивна логіка: шукаємо мінімум в одному стовпці
int FindMinInCol(int** a, const int rowCount, int colNo, int rowNo, int minVal) {
    if (a[rowNo][colNo] < minVal)
        minVal = a[rowNo][colNo];

    if (rowNo < rowCount - 1)
        return FindMinInCol(a, rowCount, colNo, rowNo + 1, minVal);
    else
        return minVal;
}

// Рекурсивна логіка: переходимо по парних стовпцях (0, 2, 4...)
void SumMinRecursive(int** a, const int rowCount, const int colCount, int colNo, int& sum) {
    if (colNo < colCount) {
        sum += FindMinInCol(a, rowCount, colNo, 0, a[0][colNo]);
        SumMinRecursive(a, rowCount, colCount, colNo + 2, sum);
    }
}

// --- Стандартні рекурсивні Create/Print ---
void CreateRow(int** a, const int rowNo, const int colCount, const int Low, const int High, int colNo) {
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < colCount - 1) CreateRow(a, rowNo, colCount, Low, High, colNo + 1);
}
void CreateRows(int** a, const int rowCount, const int colCount, const int Low, const int High, int rowNo) {
    CreateRow(a, rowNo, colCount, Low, High, 0);
    if (rowNo < rowCount - 1) CreateRows(a, rowCount, colCount, Low, High, rowNo + 1);
}
void PrintRow(int** a, const int rowNo, const int colCount, int colNo) {
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < colCount - 1) PrintRow(a, rowNo, colCount, colNo + 1);
    else cout << endl;
}
void PrintRows(int** a, const int rowCount, const int colCount, int rowNo) {
    PrintRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1) PrintRows(a, rowCount, colCount, rowNo + 1);
}
