// search.h
// Єфіменко Софія
// Лабораторна робота № 12.2 (Рівень В)
// Інтерфейс модуля послідовного пошуку та обчислень у бінарному файлі
// Варіант 8

#pragma once

#include "student.h"
#include <string>

// Завдання 1: обчислення середнього балу з кожного предмету безпосередньо у файлі
SubjectAverages CalcSubjectAveragesBIN(const std::string& fname);

// Завдання 2: підрахунок кількості студентів із оцінками «5» або «4» з фізики у файлі
int CountPhysics4or5BIN(const std::string& fname);
