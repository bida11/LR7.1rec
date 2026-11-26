#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TEST
#include "C:\Users\sasab\source\repos\LR7.1rec\LR7.1rec\LR7.1rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(Test71)
        {
            int raw[4][5] = {
                { 3, 2, -1, -4, 0 },
                { -2, 1, 5, -8, 6 },
                { 3, 1, -5, 0, -12 },
                { 1, -1, -3, -7, 8 }
            };

            int* a[4] = {
                raw[0], raw[1], raw[2], raw[3]
            };

            int count = 0, sum = 0;

            processTargets(a, 4, 5, count, sum);

            Assert::AreEqual(6, count);
            Assert::AreEqual(-19, sum);

            Assert::AreEqual(0, a[0][2]);
            Assert::AreEqual(-4, a[0][3]);
            Assert::AreEqual(0, a[1][0]);
            Assert::AreEqual(-8, a[1][3]);
            Assert::AreEqual(0, a[2][2]);
            Assert::AreEqual(-12, a[2][4]);

            sortRows(a, 4);

            Assert::AreEqual(0, a[0][0]);
            Assert::AreEqual(1, a[1][0]);
            Assert::AreEqual(3, a[2][0]);
            Assert::AreEqual(3, a[3][0]);

            int b[5] = { 3, 1, 2, 0, 0 };
            int c[5] = { 3, 1, 1, 0, 0 };

            Assert::IsTrue(rowGreater(b, c));
        }
    };
}