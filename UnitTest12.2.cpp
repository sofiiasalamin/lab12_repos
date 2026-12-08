#include "pch.h"
#include "CppUnitTest.h"
#include <cstdio>              
#include "C:\Users\Admin\source\repos\12.2B\12.2B\12.2B.cpp"  

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest122
{
   
    TEST_CLASS(SpecialtyAndUnionTests)
    {
    public:

        TEST_METHOD(GetSpecialtyName_ReturnsCorrectNames)
        {
            Assert::AreEqual("Комп'ютерні науки", GetSpecialtyName(COMPUTER_SCIENCE));
            Assert::AreEqual("Інформатика", GetSpecialtyName(INFORMATICS));
            Assert::AreEqual("Математика та економіка", GetSpecialtyName(MATH_AND_ECONOMICS));
            Assert::AreEqual("Фізика та інформатика", GetSpecialtyName(PHYSICS_AND_INFORMATICS));
            Assert::AreEqual("Трудове навчання", GetSpecialtyName(LABOR_TRAINING));
        }

        TEST_METHOD(SetThirdGrade_ComputerScience_WritesProgramming)
        {
            Student s = {};
            s.specialty = COMPUTER_SCIENCE;
            SetThirdGrade(s, 4);
            Assert::AreEqual(4, s.third.programming);
        }

        TEST_METHOD(SetThirdGrade_Informatics_WritesNumericalMethods)
        {
            Student s = {};
            s.specialty = INFORMATICS;
            SetThirdGrade(s, 3);
            Assert::AreEqual(3, s.third.numericalMethods);
        }

        TEST_METHOD(SetThirdGrade_OtherSpecialties_WritePedagogy)
        {
            Student s = {};

            s.specialty = MATH_AND_ECONOMICS;
            SetThirdGrade(s, 2);
            Assert::AreEqual(2, s.third.pedagogy);

            s.specialty = PHYSICS_AND_INFORMATICS;
            SetThirdGrade(s, 4);
            Assert::AreEqual(4, s.third.pedagogy);

            s.specialty = LABOR_TRAINING;
            SetThirdGrade(s, 5);
            Assert::AreEqual(5, s.third.pedagogy);
        }

        TEST_METHOD(GetThirdGrade_ReturnsWhatWasSet_ForEverySpecialty)
        {
            for (int sp = 0; sp < SPECIALTY_COUNT; sp++)
                for (int grade = 1; grade <= 5; grade++)
                {
                    Student s = {};
                    s.specialty = (Specialty)sp;
                    SetThirdGrade(s, grade);
                    Assert::AreEqual(grade, GetThirdGrade(s));
                }
        }
    };

    
    TEST_CLASS(StudentPredicateTests)
    {
    public:

        TEST_METHOD(HasNoThrees_AllFives_True)
        {
            Student s = {};
            s.specialty = COMPUTER_SCIENCE;
            s.physics = 5;
            s.math = 5;
            SetThirdGrade(s, 5);
            Assert::IsTrue(HasNoThrees(s));
        }

        TEST_METHOD(HasNoThrees_AllFours_True_Boundary)
        {
            Student s = {};
            s.specialty = INFORMATICS;
            s.physics = 4;
            s.math = 4;
            SetThirdGrade(s, 4);
            Assert::IsTrue(HasNoThrees(s));
        }

        TEST_METHOD(HasNoThrees_ThreeInPhysics_False)
        {
            Student s = {};
            s.specialty = COMPUTER_SCIENCE;
            s.physics = 3;
            s.math = 5;
            SetThirdGrade(s, 5);
            Assert::IsFalse(HasNoThrees(s));
        }

        TEST_METHOD(HasNoThrees_ThreeInMath_False)
        {
            Student s = {};
            s.specialty = COMPUTER_SCIENCE;
            s.physics = 5;
            s.math = 3;
            SetThirdGrade(s, 5);
            Assert::IsFalse(HasNoThrees(s));
        }

        TEST_METHOD(HasNoThrees_ThreeInThirdSubject_False_ForEverySpecialty)
        {
            for (int sp = 0; sp < SPECIALTY_COUNT; sp++)
            {
                Student s = {};
                s.specialty = (Specialty)sp;
                s.physics = 5;
                s.math = 5;
                SetThirdGrade(s, 3);
                Assert::IsFalse(HasNoThrees(s));
            }
        }

        TEST_METHOD(HasNoThrees_TwoInAnySubject_False)
        {
            Student s = {};
            s.specialty = LABOR_TRAINING;

            s.physics = 5;
            s.math = 5;
            SetThirdGrade(s, 2);
            Assert::IsFalse(HasNoThrees(s));

            s.physics = 2;
            SetThirdGrade(s, 5);
            Assert::IsFalse(HasNoThrees(s));
        }

        TEST_METHOD(HasPhysics5Or4_OnlyFiveAndFour_True)
        {
            Student s = {};
            for (int g = 1; g <= 5; g++)
            {
                s.physics = g;
                bool expected = (g == 4 || g == 5);
                Assert::AreEqual(expected, HasPhysics5Or4(s));
            }
        }

        TEST_METHOD(HasPhysics5Or4_IgnoresOtherSubjects)
        {
            
            Student s = {};
            s.specialty = COMPUTER_SCIENCE;
            s.physics = 3;
            s.math = 5;
            SetThirdGrade(s, 5);
            Assert::IsFalse(HasPhysics5Or4(s));
        }
    };

   
    TEST_CLASS(CharCountTests)
    {
    public:

        TEST_METHOD(CountChars_Ascii)
        {
            Assert::AreEqual(3, CountChars("abc"));
        }

        TEST_METHOD(CountChars_EmptyString_Zero)
        {
            Assert::AreEqual(0, CountChars(""));
        }

        TEST_METHOD(CountChars_UkrainianLettersCountedAsOneChar)
        {
            Assert::AreEqual(8, CountChars("Іваненко"));
            Assert::AreEqual(17, CountChars("Комп'ютерні науки"));
            Assert::AreEqual(1, CountChars("№"));
        }
    };

    
   
}