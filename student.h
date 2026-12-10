// student.h
// Єфіменко Софія
// Лабораторна робота № 12.2 (Рівень В)
// Оголошення структур даних для бінарного файлу студентів з об'єднанням
// Варіант 8

#pragma once

enum Spec { KN, IN, ME, FI, TN };

// Фіксований розмір масиву символів забезпечує коректне бінарне читання/запис (POD)
struct Student {
    char prizv[64];
    int kurs;
    Spec spec;
    int fizyka;
    int matematika;
    union {
        int programuvannya;  // для спеціальності KN
        int chyselni_metody; // для спеціальності IN
        int pedagogika;      // для спеціальностей ME, FI, TN
    };
};

// Середні бали з кожного предмету
struct SubjectAverages {
    double fizyka;
    double matematika;
    double programuvannya;
    double chyselni_metody;
    double pedagogika;
};
