// file_io.cpp
// Єфіменко Софія
// Лабораторна робота № 12.2 (Рівень В)
// Реалізація формування та табличного виведення бінарного файлу студентів (67 симв.)
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include "file_io.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

static bool IsCombiningMark(const string& s, size_t pos) {
    if (pos + 1 >= s.size()) return false;
    unsigned char b0 = static_cast<unsigned char>(s[pos]);
    unsigned char b1 = static_cast<unsigned char>(s[pos + 1]);
    return (b0 == 0xCC && b1 >= 0x80 && b1 <= 0xBF) ||
           (b0 == 0xCD && b1 >= 0x80 && b1 <= 0xAF);
}

// Вирівнювання тексту клітинки (UTF-8)
static string FitCell(const string& raw, int width, bool rightAlign) {
    string out;
    int visible = 0;
    size_t i = 0;
    while (i < raw.size()) {
        unsigned char c = static_cast<unsigned char>(raw[i]);
        if (c == '\r' || c == '\n') { i++; continue; }
        if (c == '\t') {
            if (visible < width) { out.push_back(' '); visible++; }
            i++;
            continue;
        }
#if defined(_WIN32)
        if (visible < width) { out.push_back(static_cast<char>(c)); visible++; }
        i++;
#else
        size_t charLen = 1;
        if ((c & 0xE0) == 0xC0) charLen = 2;
        else if ((c & 0xF0) == 0xE0) charLen = 3;
        else if ((c & 0xF8) == 0xF0) charLen = 4;
        if (i + charLen > raw.size()) charLen = raw.size() - i;

        bool comb = (charLen == 2 && IsCombiningMark(raw, i));
        if (comb) {
            if (!out.empty()) out.append(raw, i, charLen);
        } else {
            if (visible >= width) break;
            out.append(raw, i, charLen);
            visible++;
        }
        i += charLen;
#endif
    }
    int pad = width - visible;
    if (pad <= 0) return out;
    return rightAlign ? (string(pad, ' ') + out) : (out + string(pad, ' '));
}

// Введення цілого числа в діапазоні
static int ReadIntRange(const string& prompt, int minVal, int maxVal) {
    int val = 0;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "    Помилка: введіть ціле число від " << minVal << " до " << maxVal << "!" << endl;
    }
}

// Створення структури Student
static Student MakeStudent(const char* prizv, int kurs, Spec spec,
                           int fiz, int mat, int thirdMark) {
    Student s{};
    strncpy(s.prizv, prizv, sizeof(s.prizv) - 1);
    s.prizv[sizeof(s.prizv) - 1] = '\0';
    s.kurs = kurs;
    s.spec = spec;
    s.fizyka = fiz;
    s.matematika = mat;
    s.programuvannya = thirdMark; // усі поля union поділяють спільну пам'ять
    return s;
}

// Запис демо-студентів у файл (write)
bool CreateDemoBIN(const string& fname) {
    ofstream fout(fname, ios::binary); // потік для write
    if (!fout.is_open()) {
        return false;
    }

    const Student demo[] = {
        MakeStudent("Петренко",  2, KN, 5, 4, 5),
        MakeStudent("Коваль",    1, IN, 4, 5, 4),
        MakeStudent("Шевченко",  3, ME, 3, 4, 5),
        MakeStudent("Бойко",     2, KN, 5, 5, 4),
        MakeStudent("Мельник",   4, FI, 4, 3, 4),
        MakeStudent("Сидоренко", 1, TN, 3, 4, 3)
    };

    for (const Student& s : demo) {
        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student)); // write запису
    }
    return fout.good();
}

// Запис студентів із клавіатури (write)
bool CreateBIN(const string& fname) {
    ofstream fout(fname, ios::binary); // потік для write
    if (!fout.is_open()) {
        return false;
    }

    static const string profSubjectName[5] = {
        "програмування", "чисельних методів", "педагогіки", "педагогіки", "педагогіки"
    };

    int n = ReadIntRange("Введіть кількість студентів (1..100): ", 1, 100);
    for (int i = 0; i < n; i++) {
        Student s{};
        string prizvStr;
        cout << "\nСтудент № " << i + 1 << ":" << endl;
        cout << "  Прізвище: ";
        getline(cin >> ws, prizvStr);
        strncpy(s.prizv, prizvStr.c_str(), sizeof(s.prizv) - 1);
        s.prizv[sizeof(s.prizv) - 1] = '\0';

        s.kurs = ReadIntRange("  Курс (1..6): ", 1, 6);
        int ispec = ReadIntRange(
            "  Спеціальність (0-КН, 1-Інф., 2-Мат.ек., 3-Фіз.інф., 4-Труд.навч.): ", 0, 4);
        s.spec = static_cast<Spec>(ispec);
        s.fizyka = ReadIntRange("  Оцінка з фізики (2..5): ", 2, 5);
        s.matematika = ReadIntRange("  Оцінка з математики (2..5): ", 2, 5);
        s.programuvannya = ReadIntRange(
            "  Оцінка з " + profSubjectName[s.spec] + " (2..5): ", 2, 5);

        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student)); // write запису
    }

    return fout.good();
}

// Читання файлу та вивід таблиці (read)
void PrintBIN(const string& fname) {
    ifstream fin(fname, ios::binary); // потік для read
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу \"" << fname << "\"!" << endl;
        return;
    }

    static const string specTable[5] = {
        "Комп.науки", "Інформат.", "Мат. і ек.", "Фіз. і інф", "Труд.навч."
    };
    const string eqLine(67, '=');
    const string dashLine(67, '-');

    cout << "\nВідомість успішності студентів (файл: " << fname << ")\n";
    cout << eqLine << "\n";
    cout << "| " << FitCell("№", 2, true)
         << " | " << FitCell("Прізвище", 10, false)
         << " | " << FitCell("Кр", 2, true)
         << " | " << FitCell("Спец.", 10, false)
         << " | " << FitCell("Фіз", 3, true)
         << " | " << FitCell("Мат", 3, true)
         << " | " << FitCell("Прг", 3, true)
         << " | " << FitCell("Ч.м", 3, true)
         << " | " << FitCell("Пед", 3, true)
         << " |\n";
    cout << dashLine << "\n";

    Student s{};
    int idx = 0;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) { // read запису
        idx++;
        int thirdMark = s.programuvannya; // спільна пам'ять union
        cout << "| " << FitCell(to_string(idx), 2, true)
             << " | " << FitCell(s.prizv, 10, false)
             << " | " << FitCell(to_string(s.kurs), 2, true)
             << " | " << FitCell(specTable[s.spec], 10, false)
             << " | " << FitCell(to_string(s.fizyka), 3, true)
             << " | " << FitCell(to_string(s.matematika), 3, true)
             << " | " << FitCell(s.spec == KN ? to_string(thirdMark) : "-", 3, true)
             << " | " << FitCell(s.spec == IN ? to_string(thirdMark) : "-", 3, true)
             << " | " << FitCell(s.spec > IN  ? to_string(thirdMark) : "-", 3, true)
             << " |\n";
    }
    cout << eqLine << "\n";
}
