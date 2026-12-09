#include "pch.h"
#include "CppUnitTest.h"
#include <cstdio>
#include "../PR_12.1 B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1220
{
    TEST_CLASS(UnitTest1220)
    {
    public:

        // Підрахунок оцінок 5, 4, 3 з фізики (оцінка 2 не враховується)
        TEST_METHOD(CountPhysicsMarks_Mixed)
        {
            char fname[] = "test_phys1.dat";
            // прізвище, курс, спеціальність, фізика, математика, третя оцінка
            Student a[] = {
                { "A", 1, KN,  5, 4,{ 5 } },
                { "B", 2, INF, 4, 5,{ 4 } },
                { "C", 3, ME,  3, 3,{ 3 } },
                { "D", 1, FI,  5, 2,{ 4 } },
                { "E", 2, TN,  2, 5,{ 3 } },
                { "F", 4, KN,  5, 5,{ 5 } }
            };
            ofstream f(fname, ios::binary);
            f.write((char*)a, sizeof(a));
            f.close();

            int k5, k4, k3;
            CountPhysicsMarks(fname, k5, k4, k3);

            Assert::AreEqual(3, k5);
            Assert::AreEqual(1, k4);
            Assert::AreEqual(1, k3);
            remove(fname);
        }

        // Порожній файл: усі лічильники нульові
        TEST_METHOD(CountPhysicsMarks_EmptyFile)
        {
            char fname[] = "test_phys2.dat";
            ofstream f(fname, ios::binary);
            f.close();

            int k5 = -1, k4 = -1, k3 = -1;
            CountPhysicsMarks(fname, k5, k4, k3);

            Assert::AreEqual(0, k5);
            Assert::AreEqual(0, k4);
            Assert::AreEqual(0, k3);
            remove(fname);
        }

        // Студенти, які підходять під умову (4 або 5 і з фізики, і з математики)
        TEST_METHOD(CountPhysMath45_Mixed)
        {
            char fname[] = "test_pm1.dat";
            Student a[] = {
                { "A", 1, KN,  5, 4,{ 5 } },  // підходить
                { "B", 2, INF, 4, 5,{ 4 } },  // підходить
                { "C", 3, ME,  3, 3,{ 3 } },  // ні
                { "D", 1, FI,  5, 2,{ 4 } },  // ні: математика 2
                { "E", 2, TN,  2, 5,{ 3 } },  // ні: фізика 2
                { "F", 4, KN,  5, 5,{ 5 } }   // підходить
            };
            ofstream f(fname, ios::binary);
            f.write((char*)a, sizeof(a));
            f.close();

            Assert::AreEqual(3, CountPhysMath45(fname));
            remove(fname);
        }

        // Жоден студент не підходить (в тому числі «4» лише з одного предмета)
        TEST_METHOD(CountPhysMath45_NoOne)
        {
            char fname[] = "test_pm2.dat";
            Student a[] = {
                { "A", 1, KN,  4, 3,{ 5 } },
                { "B", 2, INF, 3, 5,{ 4 } },
                { "C", 3, TN,  2, 2,{ 3 } }
            };
            ofstream f(fname, ios::binary);
            f.write((char*)a, sizeof(a));
            f.close();

            Assert::AreEqual(0, CountPhysMath45(fname));
            remove(fname);
        }
    };
}