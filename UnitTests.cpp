#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TEST
#include "C:\Users\m1816\OneDrive\Рабочий стол\Лабораторні\laba1_OIPZ\laba1_OIPZ\laba1_OIPZ.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests {
    TEST_CLASS(Variant11Tests) {
public:

    TEST_METHOD(Calculate_NegativeX) {
        Assert::AreEqual(
            -17.0 / 12,
            calculate(-3, 2),
            0.000001
        );
    }

    TEST_METHOD(Calculate_PositiveX) {
        Assert::AreEqual(
            0.1875,
            calculate(4, 2),
            0.000001
        );
    }

    TEST_METHOD(Calculate_ZeroResult) {
        Assert::AreEqual(
            0.0,
            calculate(2, 2),
            0.000001
        );
    }

    TEST_METHOD(Calculate_DivisionByZero) {
        Assert::ExpectException<const char*>([] {
            calculate(-1, 2);
            });
    }

    TEST_METHOD(Calculate_ZeroX) {
        Assert::ExpectException<const char*>([] {
            calculate(0, 2);
            });
    }

    TEST_METHOD(Calculate_InvalidN) {
        Assert::ExpectException<const char*>([] {
            calculate(4, 0);
            });
    }

    TEST_METHOD(Params_Valid) {
        checkValidParams(-3, 4, 1, 2);
    }

    TEST_METHOD(Params_InvalidN) {
        Assert::ExpectException<const char*>([] {
            checkValidParams(-3, 4, 1, 0);
            });
    }

    TEST_METHOD(Params_InvalidInterval) {
        Assert::ExpectException<const char*>([] {
            checkValidParams(4, -3, 1, 2);
            });
    }

    TEST_METHOD(Params_ZeroStep) {
        Assert::ExpectException<const char*>([] {
            checkValidParams(-3, 4, 0, 2);
            });
    }

    TEST_METHOD(Input_Valid) {
        checkValidInput(true);
        Assert::AreEqual(2, readInteger("2"));
    }

    TEST_METHOD(Input_Invalid) {
        Assert::ExpectException<const char*>([] {
            checkValidInput(false);
            });

        Assert::ExpectException<const char*>([] {
            readInteger("abc");
            });
    }

    TEST_METHOD(Input_FractionalN) {
        Assert::ExpectException<const char*>([] {
            readInteger("2.5");
            });
    }
    };
}