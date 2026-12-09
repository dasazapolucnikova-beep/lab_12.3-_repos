#include "pch.h"
#pragma warning(disable : 4996)
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include "../Project 12.3 B/student_12_3.h"
#include "../Project 12.3 B/student_12_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest123
{
    TEST_CLASS(SortAndBinarySearchTests)
    {
    public:
        TEST_METHOD(TestPhysicalSortAndBinarySearch)
        {
            const char* testFile = "test_12_3_data.dat";

            Student group[4];
            memset(group, 0, sizeof(group));

            // 1) Бойко: курс 2, оцінки 4, 4, 4 -> сер. бал = 4.0
            strcpy(group[0].surname, "Бойко");
            group[0].course = 2;
            group[0].specialty = KN;
            group[0].physics = 4;
            group[0].math = 4;
            group[0].programming = 4;

            // 2) Авраменко: курс 2, оцінки 4, 4, 4 -> сер. бал = 4.0
            // При однакових сер. балі (4.0) і курсі (2): "Бойко" > "Авраменко",
            // тому за спаданням прізвища "Бойко" має йти РАНІШЕ за "Авраменко".
            strcpy(group[1].surname, "Авраменко");
            group[1].course = 2;
            group[1].specialty = INF;
            group[1].physics = 4;
            group[1].math = 4;
            group[1].numericalMethods = 4;

            // 3) Коваль: курс 1, оцінки 4, 4, 4 -> сер. бал = 4.0 (курс 1 < курс 2 -> йде першим)
            strcpy(group[2].surname, "Коваль");
            group[2].course = 1;
            group[2].specialty = ME;
            group[2].physics = 4;
            group[2].math = 4;
            group[2].pedagogy = 4;

            // 4) Мельник: курс 1, оцінки 5, 5, 5 -> сер. бал = 5.0 (йде останнім)
            strcpy(group[3].surname, "Мельник");
            group[3].course = 1;
            group[3].specialty = FI;
            group[3].physics = 5;
            group[3].math = 5;
            group[3].pedagogy = 5;

            ofstream fout(testFile, ios::binary);
            fout.write(reinterpret_cast<const char*>(group), sizeof(group));
            fout.close();

            // Перевірка фізичного сортування
            PhysicalSortBIN(testFile);

            ifstream fin(testFile, ios::binary);
            Student sorted[4];
            fin.read(reinterpret_cast<char*>(sorted), sizeof(sorted));
            fin.close();

            // Очікуваний порядок: Коваль (0), Бойко (1), Авраменко (2), Мельник (3)
            Assert::AreEqual("Коваль", sorted[0].surname);
            Assert::AreEqual("Бойко", sorted[1].surname);
            Assert::AreEqual("Авраменко", sorted[2].surname);
            Assert::AreEqual("Мельник", sorted[3].surname);

            // Перевірка бінарного пошуку
            int posFound = BinarySearchStudentBIN(testFile, "Бойко", 2, 4.0);
            Assert::AreEqual(1, posFound);

            int posNotFound = BinarySearchStudentBIN(testFile, "Невідомий", 3, 4.5);
            Assert::AreEqual(-1, posNotFound);

            remove(testFile);
        }

        TEST_METHOD(TestIndexSort)
        {
            const char* dataFile = "test_12_3_idx_data.dat";
            const char* idxFile = "test_12_3_idx.idx";

            Student group[2];
            memset(group, 0, sizeof(group));

            // Запис 0: сер. бал 5.0
            strcpy(group[0].surname, "Петренко");
            group[0].course = 1;
            group[0].specialty = KN;
            group[0].physics = 5;
            group[0].math = 5;
            group[0].programming = 5;

            // Запис 1: сер. бал 3.0 (має бути першим за індексом)
            strcpy(group[1].surname, "Іваненко");
            group[1].course = 1;
            group[1].specialty = TN;
            group[1].physics = 3;
            group[1].math = 3;
            group[1].pedagogy = 3;

            ofstream fout(dataFile, ios::binary);
            fout.write(reinterpret_cast<const char*>(group), sizeof(group));
            fout.close();

            BuildIndexBIN(dataFile, idxFile);

            ifstream fIdx(idxFile, ios::binary);
            int firstIdx, secondIdx;
            fIdx.read(reinterpret_cast<char*>(&firstIdx), sizeof(int));
            fIdx.read(reinterpret_cast<char*>(&secondIdx), sizeof(int));
            fIdx.close();

            Assert::AreEqual(1, firstIdx);  // Іваненко (3.0)
            Assert::AreEqual(0, secondIdx); // Петренко (5.0)

            remove(dataFile);
            remove(idxFile);
        }
    };
}