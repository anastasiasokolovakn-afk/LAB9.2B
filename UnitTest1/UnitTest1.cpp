#include "pch.h"
#include "CppUnitTest.h"
#include "../LAB9.2B/LAB9.2B.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestSort)
        {
			Student s[3] = {
				 {"Ivanov", 2, INFORMATICS, 4, 5, s[1].numMetods_grade = 5},
				 {"Petrov", 3, COMPUTER_SCIENCE, 3, 4, s[0].programing_grade = 4},
				 {"Sidorov", 1, MATH_ECON, 5, 5, s[2].pedagogy_grade = 5}
			};

			Sort(s, 3);

			
			Assert::AreEqual((int)s[0].spec, (int)COMPUTER_SCIENCE);
			Assert::AreEqual((int)s[1].spec, (int)INFORMATICS);
			Assert::AreEqual((int)s[2].spec, (int)MATH_ECON);

			Assert::IsTrue(s[0].prizv == "Petrov" || s[0].prizv == "Ivanov");
        }

       
        TEST_METHOD(TestBinSearch)
        {
			Student s[3] = {
				{"Ivanov", 2, INFORMATICS, 4, 5, s[1].numMetods_grade = 5},
				{"Petrov", 3, COMPUTER_SCIENCE, 3, 4, s[0].programing_grade = 4},
				{"Sidorov", 1, MATH_ECON, 5, 5, s[2].pedagogy_grade = 5}
			};

			
			Sort(s, 3);

			int idx = BinSearch(s, 3, "Petrov", COMPUTER_SCIENCE, 3);
			Assert::AreEqual(idx, 0); 

			idx = BinSearch(s, 3, "Sidorov", MATH_ECON, 5);
			Assert::AreEqual(idx, 2);

			idx = BinSearch(s, 3, "Noname", COMPUTER_SCIENCE, 5);
			Assert::AreEqual(idx, -1);
        }

	};
}
