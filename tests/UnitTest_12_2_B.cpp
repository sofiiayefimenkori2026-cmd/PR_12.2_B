// UnitTest_12_2_B.cpp
// Єфіменко Софія
// Модульний тест (doctest) для Лабораторної роботи № 12.2 (Рівень В)
// Варіант 8

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../student.h"
#include "../search.h"
#include <cstdio>
#include <cstring>
#include <fstream>

static Student MakeRec(const char* name, int kurs, Spec spec,
                       int fiz, int mat, int third) {
    Student s{};
    std::strncpy(s.prizv, name, sizeof(s.prizv) - 1);
    s.kurs = kurs;
    s.spec = spec;
    s.fizyka = fiz;
    s.matematika = mat;
    s.programuvannya = third;
    return s;
}

TEST_CASE("CalcSubjectAveragesBIN і CountPhysics4or5BIN: точність розрахунків") {
    const std::string fname = "ut_12_2_b.dat";
    {
        std::ofstream fout(fname, std::ios::binary);
        REQUIRE(fout.is_open());
        const Student list[] = {
            MakeRec("Петренко",  2, KN, 5, 4, 5),
            MakeRec("Бойко",     2, KN, 4, 5, 3),
            MakeRec("Коваль",    1, IN, 3, 4, 4),
            MakeRec("Шевченко",  3, ME, 5, 3, 5),
            MakeRec("Мельник",   4, FI, 2, 4, 3)
        };
        for (const Student& s : list) {
            fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
        }
    }

    SubjectAverages avg = CalcSubjectAveragesBIN(fname);
    CHECK(avg.fizyka == doctest::Approx((5 + 4 + 3 + 5 + 2) / 5.0));
    CHECK(avg.matematika == doctest::Approx((4 + 5 + 4 + 3 + 4) / 5.0));
    CHECK(avg.programuvannya == doctest::Approx((5 + 3) / 2.0));
    CHECK(avg.chyselni_metody == doctest::Approx(4.0));
    CHECK(avg.pedagogika == doctest::Approx((5 + 3) / 2.0));

    CHECK(CountPhysics4or5BIN(fname) == 3);

    std::remove(fname.c_str());
}

TEST_CASE("Неіснуючий бінарний файл повертає нульові значення") {
    SubjectAverages avg = CalcSubjectAveragesBIN("no_such_12_2.dat");
    CHECK(avg.fizyka == doctest::Approx(0.0));
    CHECK(avg.pedagogika == doctest::Approx(0.0));
    CHECK(CountPhysics4or5BIN("no_such_12_2.dat") == 0);
}
