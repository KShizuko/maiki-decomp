#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "AutoRun.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(StepInfo) == 0xC && offsetof(StepInfo, posStep) == 0x4, "");
static_assert(!std::has_virtual_destructor<CAutoRun>::value, "");
static_assert(std::is_same<decltype(&CAutoRun::Start), int (CAutoRun::*)(int, int, const char*, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CAutoRun::ResetStep), DEQUE_STEP& (CAutoRun::*)()>::value, "");
static_assert(std::is_same<decltype(&CAutoRun::GetNextPos), void (CAutoRun::*)(CMyPos&)>::value, "");
static_assert(std::is_same<decltype(&CAutoRun::InsertPath), void (CAutoRun::*)(int, int, CPath&)>::value, "");
static_assert(std::is_same<decltype(&CAutoRun::FillPath), void (CAutoRun::*)(CPath&)>::value, "");
static_assert(std::is_same<decltype(&CAutoRun::SetArriveData), void (CAutoRun::*)(int)>::value, "");
static_assert(std::is_same<decltype(&AutoRunQuery), CAutoRun* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(AutoRunTests)
	{
	public:
		TEST_METHOD(TheStepsFieldsLieAtTheirOffsets)
		{
			unsigned char buf[sizeof(StepInfo)];
			memset(buf, 0, sizeof(buf));
			buf[0x0] = 0x05;
			buf[0x4] = 0x10;
			buf[0x8] = 0xFF; buf[0x9] = 0xFF; buf[0xA] = 0xFF; buf[0xB] = 0xFF;
			StepInfo info;
			memcpy(&info, buf, sizeof(info));
			Assert::AreEqual((int)5, (int)info.cStepDir);
			Assert::AreEqual(16, info.posStep.x);
			Assert::AreEqual(-1, info.posStep.y);
		}
	};
}
