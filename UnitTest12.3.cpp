#include "pch.h"
#define _CRT_SECURE_NO_WARNINGS
#include "CppUnitTest.h"
#include "C:\Users\Admin\source\repos\12.3B\12.3B\12.3B.cpp"   

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(UnitTest)
    {
    public:   

        TEST_METHOD(TestCompareStrings)
        {
            Assert::AreEqual(0, CompareStrings("abc", "abc"));
            Assert::IsTrue(CompareStrings("abc", "abd") < 0);
            Assert::IsTrue(CompareStrings("b", "a") > 0);
            Assert::IsTrue(CompareStrings("ab", "abc") < 0);
            Assert::IsTrue(CompareStrings("", "a") < 0);
        }

        TEST_METHOD(TestCopy)
        {
            char s[64] = "xxxxxxxxxx";
            Copy(s, "Smith");
            Assert::AreEqual(0, CompareStrings(s, "Smith"));
            Assert::AreEqual('\0', s[5]);
        }

        TEST_METHOD(TestMakeKey)
        {
            Student k = MakeKey("Ivanov", 3, 4);
            Assert::AreEqual(0, CompareStrings(k.surname, "Ivanov"));
            Assert::AreEqual(3, k.course);
            Assert::AreEqual(4, k.math);
        }

        TEST_METHOD(TestCreateFileAndCountRecords)
        {
            Assert::IsTrue(CreateEmptyFile("test_data.bin"));
            Assert::AreEqual(0, CountRecords("test_data.bin"));
            Assert::AreEqual(-1, CountRecords("no_such_file.bin"));
        }     
        
    };
}