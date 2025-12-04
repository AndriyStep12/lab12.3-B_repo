#include "pch.h"
#include "CppUnitTest.h"
#include <cstring>
#include "../Student.h"
#include "../Logic.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest12_3B)
	{
	public:

		TEST_METHOD(TestCompare_Spec)
		{
			Student s1; s1.spec = KN; // 0
			Student s2; s2.spec = ME; // 2

			Assert::IsTrue(CompareStudents(s1, s2) < 0, L"KN should be less than ME");
		}

		TEST_METHOD(TestCompare_Math)
		{
			Student s1; s1.spec = KN; s1.math = 3;
			Student s2; s2.spec = KN; s2.math = 5;

			Assert::IsTrue(CompareStudents(s1, s2) < 0, L"Math 3 should be less than Math 5");
		}
	};
}