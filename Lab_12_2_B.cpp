// Lab_12_2_B.cpp
// Єфіменко Софія
// Лабораторна робота № 12.2 (Рівень В)
// Послідовний пошук у бінарному файлі структур з об'єднаннями
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include <iomanip>
#include <iostream>
#include <string>
#if defined(_WIN32)
#include <Windows.h>
#endif

#include "student.h"
#include "file_io.h"
#include "search.h"

using namespace std;

int main() {
#if defined(_WIN32)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    const string fname = "students_12_2.dat";

    cout << "Лабораторна робота № 12.2 (Рівень В) — Варіант 8" << endl;
    cout << "Послідовний пошук у бінарному файлі структур з об'єднаннями\n";

    // Створення файлу (write) та вивід таблиці (read)
    if (!CreateDemoBIN(fname)) {
        cout << "Помилка створення бінарного файлу \"" << fname << "\"!" << endl;
        return 1;
    }
    PrintBIN(fname);

    // Обчислення середніх і фізики 4/5 (read)
    SubjectAverages avg = CalcSubjectAveragesBIN(fname);
    int physGoodCount = CountPhysics4or5BIN(fname);

    cout << "\n1. Середній бал з кожного предмету:" << endl;
    cout << fixed << setprecision(2);
    cout << "   Фізика            : " << avg.fizyka << endl;
    cout << "   Математика        : " << avg.matematika << endl;
    cout << "   Програмування (KN): " << avg.programuvannya << endl;
    cout << "   Чис. методи (IN)  : " << avg.chyselni_metody << endl;
    cout << "   Педагогіка        : " << avg.pedagogika << endl;

    cout << "\n2. Кількість студентів з оцінкою «5» або «4» з фізики: "
         << physGoodCount << endl;

    return 0;
}
