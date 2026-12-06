#include "pch.h"
#define _CRT_SECURE_NO_WARNINGS
#include "CppUnitTest.h"
#include "C:\Users\Admin\source\repos\12.1C\12.1C\12.1C.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(UnitTest)
    {
    public:

        TEST_METHOD(TestIsNotSinValue)
        {
            Assert::AreEqual(1, IsNotSinValue(2));
            Assert::AreEqual(1, IsNotSinValue(-2.5));
            Assert::AreEqual(0, IsNotSinValue(0.3));
            Assert::AreEqual(0, IsNotSinValue(1));
            Assert::AreEqual(0, IsNotSinValue(-1));
        }
    };
}
