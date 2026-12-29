#include "CppUnitTest.h"
#include <cstring>
#include <type_traits>
#include "SysTip.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(!std::has_virtual_destructor<CSysTip>::value, "");
static_assert(std::is_same<decltype(&CSysTip::SetText), void (CSysTip::*)(const std::string&)>::value, "");
static_assert(std::is_same<decltype(&CSysTip::IsNewText), BOOL (CSysTip::*)()>::value, "");
static_assert(std::is_same<decltype(&CSysTip::IsShow), BOOL (CSysTip::*)()>::value, "");
static_assert(std::is_same<decltype(&CSysTip::ShowAni), void (CSysTip::*)(int, int, int)>::value, "");
static_assert(std::is_same<decltype(&CSysTip::ShowText), void (CSysTip::*)()>::value, "");
static_assert(std::is_same<decltype(&CSysTip::SetBeginTime), void (CSysTip::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CSysTip::Reset), void (CSysTip::*)()>::value, "");
static_assert(std::is_same<decltype(&SysTipQuery), CSysTip* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(SysTipTests)
	{
	public:
		TEST_METHOD(TheFadeConstantIsTheFloatOneThreeThousandth)
		{
			float f = 1.0f / 3000;
			DWORD dw = 0;
			memcpy(&dw, &f, sizeof(dw));
			Assert::AreEqual((DWORD)0x39AEC33E, dw);
			Assert::AreEqual(255, (int)((1.0 - (double)0u * (double)(1.0f / 3000)) * 255.0));
			Assert::AreEqual(0, (int)((1.0 - (double)3000u * (double)(1.0f / 3000)) * 255.0));
			Assert::AreEqual(127, (int)((1.0 - (double)1500u * (double)(1.0f / 3000)) * 255.0));
		}
	};
}
