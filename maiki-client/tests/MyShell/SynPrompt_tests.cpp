#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "SynPrompt.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(SynPromptKind) == 0x8 && offsetof(SynPromptKind, nData) == 0x4, "");
static_assert(sizeof(SynPromptInfo0C) == 0xC && offsetof(SynPromptInfo0C, usKey) == 0x0 && offsetof(SynPromptInfo0C, dwData08) == 0x8, "");
static_assert(sizeof(SynPromptInfo) == 0x1C && offsetof(SynPromptInfo, idItem) == 0x0 && offsetof(SynPromptInfo, nData08) == 0x8
	&& offsetof(SynPromptInfo, ucData0C) == 0xC && offsetof(SynPromptInfo, ucData0D) == 0xD, "");
static_assert(offsetof(SynPromptStarInfo, strOwner) < offsetof(SynPromptStarInfo, strName) && offsetof(SynPromptStarInfo, strName) < offsetof(SynPromptStarInfo, strList)
	&& offsetof(SynPromptStarInfo, strList) < offsetof(SynPromptStarInfo, nRank), "");
static_assert(offsetof(SynPromptRankInfo, strType) < offsetof(SynPromptRankInfo, strRank), "");
static_assert(sizeof(AntiAddictionStep) == 0x10 && offsetof(AntiAddictionStep, idStr) == 0x8 && offsetof(AntiAddictionStep, dwPosted) == 0xC, "");
static_assert(std::has_virtual_destructor<CSynPrompt>::value, "");
static_assert(!std::has_virtual_destructor<CAntiAddiction>::value, "");
static_assert(std::is_same<decltype(&CSynPrompt::AddInfo), void (CSynPrompt::*)(const SynPromptInfo*)>::value, "");
static_assert(std::is_same<decltype(&CSynPrompt::IsReady), bool (CSynPrompt::*)()>::value, "");
static_assert(std::is_same<decltype(&CSynPrompt::HasKey), bool (CSynPrompt::*)(USHORT, int)>::value, "");
static_assert(std::is_same<decltype(&CSynPrompt::MakeRankInfo), bool (CSynPrompt::*)(int*)>::value, "");
static_assert(std::is_same<decltype(&CAntiAddiction::SetTime), void (CAntiAddiction::*)(DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CAntiAddiction::GetState), int (CAntiAddiction::*)()>::value, "");
static_assert(std::is_same<decltype(&SynPromptQuery), CSynPrompt* (*)()>::value, "");
static_assert(std::is_same<decltype(&AntiAddictionQuery), CAntiAddiction* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(SynPromptTests)
	{
	public:
		TEST_METHOD(ThePromptRecordsFieldsLieAtTheirOffsets)
		{
			unsigned char buf[sizeof(SynPromptInfo)];
			memset(buf, 0, sizeof(buf));
			buf[0x0] = 0x41; buf[0x1] = 0x42; buf[0x2] = 0x0F;
			buf[0x8] = 0xFF; buf[0x9] = 0xFF; buf[0xA] = 0xFF; buf[0xB] = 0xFF;
			buf[0xC] = 0x01;
			buf[0xD] = 0x02;
			SynPromptInfo info;
			memcpy(&info, buf, sizeof(info));
			Assert::AreEqual((DWORD)1000001, (DWORD)info.idItem);
			Assert::AreEqual(-1, info.nData08);
			Assert::AreEqual((int)1, (int)info.ucData0C);
			Assert::AreEqual((int)2, (int)info.ucData0D);
		}

		TEST_METHOD(EachContributionKindHasItsText)
		{
			Assert::AreEqual((DWORD)160342, CSynPrompt::RankKindText(1));
			Assert::AreEqual((DWORD)160343, CSynPrompt::RankKindText(2));
			Assert::AreEqual((DWORD)160344, CSynPrompt::RankKindText(3));
			Assert::AreEqual((DWORD)160345, CSynPrompt::RankKindText(4));
			Assert::AreEqual((DWORD)160353, CSynPrompt::RankKindText(5));
			Assert::AreEqual((DWORD)190000, CSynPrompt::RankKindText(6));
		}
	};
}
