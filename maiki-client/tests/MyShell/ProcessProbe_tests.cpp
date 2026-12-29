#include "CppUnitTest.h"
#include <cstddef>
#include <stdio.h>
#include <string.h>
#include "ProcessProbe.h"
#include "MD5.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct ProcessEnumProbe : CProcessEnum
{
	static size_t Process() { return offsetof(ProcessEnumProbe, m_process); }
	static size_t Module() { return offsetof(ProcessEnumProbe, m_module); }
	static size_t CreateSnapshot() { return offsetof(ProcessEnumProbe, m_pCreateSnapshot); }
};

static_assert(sizeof(CProcessInfo) == 0x10C, "");
static_assert(sizeof(CModuleInfo) == 0x10C, "");
static_assert(sizeof(CProcessEnum) == 0x3A0, "");
static_assert(sizeof(CCrc32) == 0x400, "");

TEST_CLASS(ClientProcessProbe)
{
public:
	TEST_METHOD(EnumeratorMembersFollowTheStores)
	{
		Assert::IsTrue(ProcessEnumProbe::Process() == 0x40);
		Assert::IsTrue(ProcessEnumProbe::Module() == 0x168);
		Assert::IsTrue(ProcessEnumProbe::CreateSnapshot() == 0x38C);
	}

	TEST_METHOD(CrcIsTheStandardCrc32)
	{
		CCrc32 crc;
		crc.Init();
		Assert::AreEqual(0xCBF43926UL, crc.Calc((const unsigned char*) "123456789", 9));
		Assert::AreEqual(0UL, crc.Calc(NULL, 0));
	}

	TEST_METHOD(ReflectTurnsTheBitsOver)
	{
		CCrc32 crc;
		Assert::AreEqual(0x80UL, crc.Reflect(1, 8));
		Assert::AreEqual(0x80000000UL, crc.Reflect(1, 32));
		Assert::AreEqual(0UL, crc.Reflect(1, 0));
	}

	TEST_METHOD(SumTakesWordsThenBytes)
	{
		unsigned char data[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
		Assert::IsTrue(ProbeSum(data, 8) == 36);
		Assert::IsTrue(ProbeSum(data, 9) == 0x0807060504030201ULL + 9);
		Assert::IsTrue(ProbeSum(data, 0) == 0);
	}

	TEST_METHOD(ParseRefusesFlagsOutOfRange)
	{
		ProbeSpec spec;
		Assert::IsFalse(ProbeParse("00000000", &spec));
		Assert::IsFalse(ProbeParse("00000001", &spec));
		Assert::IsFalse(ProbeParse("00000800", &spec));
		Assert::IsFalse(ProbeParse("", &spec));
		Assert::IsFalse(ProbeParse("zzzzzzzz", &spec));
	}

	TEST_METHOD(ParseReadsEachField)
	{
		ProbeSpec spec;
		Assert::IsTrue(ProbeParse("0000003Ename.exe 0000000000001234ABCD00010000FF00digest", &spec));
		Assert::AreEqual("name.exe", spec.strName.c_str());
		Assert::IsTrue(spec.i64Sum == 0x1234);
		Assert::AreEqual((DWORD) 0xABCD0001, spec.dwCrc);
		Assert::AreEqual((DWORD) 0x0000FF00, spec.dwSize);
		Assert::AreEqual("digest", spec.strDigest.c_str());
	}

	TEST_METHOD(ParseSkipsWhatTheFlagsDoNotName)
	{
		ProbeSpec spec;
		Assert::IsTrue(ProbeParse("0000000800000010", &spec));
		Assert::AreEqual((DWORD) 0x10, spec.dwCrc);
		Assert::IsFalse(spec.flags.test(_PROBE_NAME));
		Assert::IsFalse(ProbeParse("00000008", &spec));
	}

	TEST_METHOD(FileGivesLengthCrcAndSum)
	{
		const char* szPath = "processprobe.tmp";
		FILE* fp = fopen(szPath, "wb");
		fwrite("123456789", 1, 9, fp);
		fclose(fp);

		DWORD dwCrc = 0, dwSize = 0;
		unsigned __int64 i64Sum = 0;
		Assert::IsTrue(ProbeFile(szPath, &dwCrc, &dwSize, &i64Sum));
		Assert::AreEqual((DWORD) 0xCBF43926, dwCrc);
		Assert::AreEqual((DWORD) 9, dwSize);
		Assert::IsTrue(i64Sum == 0x3837363534333231ULL + '9');
		Assert::IsTrue(ProbeFile(szPath, NULL, NULL, NULL));
		DeleteFileA(szPath);

		Assert::IsFalse(ProbeFile(szPath, NULL, NULL, NULL));
		Assert::IsFalse(ProbeFile(NULL, NULL, NULL, NULL));
	}

	TEST_METHOD(WindowBytesFollowTheFlags)
	{
		ProbeSpec spec;
		spec.flags.set(_PROBE_WNDCLASS);
		spec.flags.set(_PROBE_WNDTITLE);
		spec.flags.set(_PROBE_WNDPOS);
		spec.flags.set(_PROBE_WNDSTYLE);
		ProbeWindow window;
		window.strClass = "ab";
		window.strTitle = "cd";
		window.nX = 1;
		window.nY = 2;
		window.dwStyle = 0x10;

		char buf[64];
		memset(buf, 0x7F, sizeof(buf));
		Assert::AreEqual(16, ProbeWriteWindow(&spec, &window, buf, sizeof(buf)));
		Assert::AreEqual(0, memcmp(buf, "abcd", 4));
		Assert::AreEqual(1, *(int*) (buf + 4));
		Assert::AreEqual(2, *(int*) (buf + 8));
		Assert::AreEqual((DWORD) 0x10, *(DWORD*) (buf + 12));
		Assert::AreEqual(0, ProbeWriteWindow(&spec, NULL, buf, sizeof(buf)));
	}

	TEST_METHOD(WindowBytesStopAtTheCapacity)
	{
		ProbeSpec spec;
		spec.flags.set(_PROBE_WNDPOS);
		spec.flags.set(_PROBE_WNDSTYLE);
		ProbeWindow window;
		char buf[16];
		Assert::AreEqual(0, ProbeWriteWindow(&spec, &window, buf, 4));
		Assert::AreEqual(4, ProbeWriteWindow(&spec, &window, buf, 8));
		Assert::AreEqual(8, ProbeWriteWindow(&spec, &window, buf, 12));
		Assert::AreEqual(12, ProbeWriteWindow(&spec, &window, buf, 13));
	}

	TEST_METHOD(ProbeOfANameNobodyRunsAnswersNo)
	{
		Assert::IsFalse(ProcessProbe("00000002no-such-process.exe"));
		Assert::IsFalse(ProcessProbe("bad"));
	}
};
