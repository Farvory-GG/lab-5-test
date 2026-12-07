#include "CppUnitTest.h"
#include <sstream>
#include <stdexcept>
#include "../lab5/calc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(calcNegative_x_minus2_n3_returns2)
        {
            Assert::AreEqual(2.0, calcNegative(-2, 3), 1e-9);
        }

        TEST_METHOD(calcNegative_x_minus0_5_n3_returns8_75)
        {
            Assert::AreEqual(8.75, calcNegative(-0.5, 3), 1e-9);
        }

        TEST_METHOD(calcPositive_x2_n1_returnsMinus2)
        {
            Assert::AreEqual(-2.0, calcPositive(2, 1), 1e-9);
        }

        TEST_METHOD(calcPositive_x0_n1_returns0)
        {
            Assert::AreEqual(0.0, calcPositive(0, 1), 1e-9);
        }

        TEST_METHOD(calcPositive_n3_throwsDomainError)
        {
            Assert::ExpectException<std::domain_error>([] { calcPositive(2, 3); });
        }

        TEST_METHOD(calculate_negative_usesFirstBranch)
        {
            Assert::AreEqual(2.0, calculate(-2, 3), 1e-9);
        }

        TEST_METHOD(calculate_positive_usesSecondBranch)
        {
            Assert::AreEqual(-2.0, calculate(2, 1), 1e-9);
        }

        TEST_METHOD(checkValidParams_correct_noThrow)
        {
            checkValidParams(3, -2, 2, 0.5);
        }

        TEST_METHOD(checkValidParams_zeroN_throws)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidParams(0, -2, 2, 0.5); });
        }

        TEST_METHOD(checkValidParams_zeroStep_throws)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidParams(3, -2, 2, 0); });
        }

        TEST_METHOD(checkValidParams_reversedInterval_throws)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidParams(3, 1, -1, 0.5); });
        }

        TEST_METHOD(readInt_number_parsed)
        {
            std::istringstream in("42");
            Assert::AreEqual(42, readInt(in));
        }

        TEST_METHOD(readInt_fraction_throws)
        {
            Assert::ExpectException<std::invalid_argument>([] { std::istringstream in("2.5"); readInt(in); });
        }

        TEST_METHOD(readDouble_number_parsed)
        {
            std::istringstream in("-0.5");
            Assert::AreEqual(-0.5, readDouble(in), 1e-9);
        }

        TEST_METHOD(readDouble_letters_throws)
        {
            Assert::ExpectException<std::invalid_argument>([] { std::istringstream in("abc"); readDouble(in); });
        }

    };
}
