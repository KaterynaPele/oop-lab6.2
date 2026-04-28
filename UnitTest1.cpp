#include "pch.h"
#include "CppUnitTest.h"
#include "../Hex.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        static void AssertHexEqual(const char* expected, const Hex& value)
        {
            char buf[256];
            value.toCString(buf, sizeof(buf));
            Assert::AreEqual(expected, buf, false, L"Hex string mismatch");
        }

        TEST_METHOD(ParseNormalizeOutput_Test)
        {
            Hex h1("0D43");
            Hex h2("00000E");
            Hex h3("-0000");

            AssertHexEqual("0xD43", h1);
            AssertHexEqual("0xE", h2);
            AssertHexEqual("0x0", h3);
        }

        TEST_METHOD(IteratorCtor_Test)
        {
            unsigned char arr[] = { 0xF, 0xE, 0xD }; // молодша -> старша
            Hex h(arr, arr + 3);
            AssertHexEqual("0xDEF", h);
        }

        TEST_METHOD(Arithmetic_Test)
        {
            Hex b("3A45F");
            Hex c("0D43");

            AssertHexEqual("0x3B1A2", b + c);
            AssertHexEqual("0x3971C", b - c);
            AssertHexEqual("0x304CD7DD", b * c);
            AssertHexEqual("0x46", b / c);
            AssertHexEqual("0x40D", b % c);
        }

        TEST_METHOD(Comparison_Test)
        {
            Hex b("3A45F");
            Hex c("0D43");

            Assert::IsTrue(b != c);
            Assert::IsTrue(b > c);
            Assert::IsTrue(b >= c);
            Assert::IsFalse(b < c);
            Assert::IsFalse(b <= c);
        }

        TEST_METHOD(IndexAndBounds_Test)
        {
            Hex h("ABC");
            // "ABC" -> digits: [0]=C, [1]=B, [2]=A
            Assert::AreEqual((int)0xC, (int)h[0]);
            Assert::AreEqual((int)0xB, (int)h[1]);
            Assert::AreEqual((int)0xA, (int)h[2]);

            Assert::ExpectException<std::out_of_range>([&]()
                {
                    (void)h[3];
                });
        }

        TEST_METHOD(CopyAndAssignment_Test)
        {
            Hex a("FF");
            Hex b(a);      // copy ctor
            Hex c("1");
            c = a;         // assignment

            b[0] = 0x0;    // b стає 0xF0, a має лишитися 0xFF
            c[1] = 0x0;    // c стає 0x0F

            AssertHexEqual("0xFF", a);
            AssertHexEqual("0xF0", b);
            AssertHexEqual("0x0F", c);
        }

        TEST_METHOD(Exceptions_Test)
        {
            Assert::ExpectException<std::invalid_argument>([]()
                {
                    Hex bad("0x1G");
                });

            Hex x("10");
            Hex z("0");

            Assert::ExpectException<std::domain_error>([&]()
                {
                    Hex q = x / z;
                    (void)q;
                });

            Assert::ExpectException<std::domain_error>([&]()
                {
                    Hex r = x % z;
                    (void)r;
                });
        }

        TEST_METHOD(DoubleConversion_Test)
        {
            Hex h("10"); // 16
            double d = (double)h;
            Assert::AreEqual(16.0, d, 1e-12);
        }
    };
}
