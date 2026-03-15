#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_09_2_A/Lab_09_2_A.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab092A
{
    TEST_CLASS(UnitTestLab092A)
    {
    public:
        TEST_METHOD(TestPhysicalSort)
        {
            const int N = 2;
            Student* s = new Student[N];

            // Студент 1 (має бути другим після сортування через курс)
            s[0] = { "Iv", 2, INF, 4, 4, 4 };
            // Студент 2 (має бути першим)
            s[1] = { "Ab", 1, ME, 5, 5, 5 };

            PhysicalSort(s, N);

            // Перевіряємо, чи Abramov тепер на першому місці
            Assert::AreEqual(string("Ab"), s[0].prizv);
            Assert::AreEqual((unsigned)1, s[0].kurs);

            delete[] s;
        }

        TEST_METHOD(TestBinSearch)
        {
            const int N = 3;
            Student* s = new Student[N];

            // Масив має бути вже відсортованим для бінарного пошуку
            s[0] = { "A", 1, ME, 5, 5, 5 };
            s[1] = { "B", 2, TN, 4, 4, 4 };
            s[2] = { "C", 3, INF, 3, 3, 3 };

            // Шукаємо існуючого студента "B"
            int index = BinSearch(s, N, "B", 2, TN);
            Assert::AreEqual(1, index);

            // Шукаємо неіснуючого студента
            int notFound = BinSearch(s, N, "Z", 5, KN);
            Assert::AreEqual(-1, notFound);

            delete[] s;
        }
    };
}