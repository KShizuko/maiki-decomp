#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <windows.h>
#include "ExeSum.h"
#include "CombatRegion.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CExeSum) == 0x408, "");
static_assert(sizeof(CExeSum) == 0x408, "");
static_assert(sizeof(CCombatRegion) == 0x38, "");
static_assert(offsetof(CCombatRegion, m_posCorner) == 0x4 && offsetof(CCombatRegion, m_nOwner) == 0x24 && offsetof(CCombatRegion, m_pEffect) == 0x28, "");

static const char* ExeSumFixture(char* buf, size_t cb, const char* name)
{
	const char* file = __FILE__;
	const char* slash = strrchr(file, '\\');
	const char* slash2 = strrchr(file, '/');
	if (slash2 > slash) slash = slash2;
	size_t n = slash ? (size_t)(slash - file + 1) : 0;
	if (n + strlen("fixtures\\") + strlen(name) + 1 > cb) { buf[0] = 0; return buf; }
	memcpy(buf, file, n);
	buf[n] = 0;
	strcat(buf, "fixtures\\");
	strcat(buf, name);
	return buf;
}

TEST_CLASS(ClientExeSum)
{
public:
	TEST_METHOD(SumsSignedBytesAcrossBlocks)
	{
		char szFile[MAX_PATH];
		Assert::AreEqual(-512, ::ExeSum(ExeSumFixture(szFile, sizeof(szFile), "exesum.bin")));
	}

	TEST_METHOD(InstanceIsDestroyed)
	{
		CExeSum* pSum = CExeSum::GetInstance();
		Assert::IsNotNull(pSum);
		Assert::IsTrue(CExeSum::GetInstance() == pSum);
		Assert::AreEqual(0, (int)CExeSum::DestroyInstance());
	}
};
