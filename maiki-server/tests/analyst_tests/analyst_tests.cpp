#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "Analyst.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

class CTestInOut
{
public:
	CTestInOut()
	{
		::GetCurrentDirectoryA(MAX_PATH, m_szOld);
		char szDir[MAX_PATH];
		strcpy(szDir, __FILE__);
		char* p = strrchr(szDir, '\\');
		strcpy(p ? p+1 : szDir, "out");
		::CreateDirectoryA(szDir, NULL);
		::SetCurrentDirectoryA(szDir);
		::CreateDirectoryA("syslog", NULL);
	}
	~CTestInOut()	{ ::SetCurrentDirectoryA(m_szOld); }
private:
	char	m_szOld[MAX_PATH];
};

static void TestReportName(char* szFile)
{
	time_t t = time(NULL);
	tm* p = localtime(&t);
	sprintf(szFile, "syslog\\analyst %04d-%02d-%02d.LOG", p->tm_year+1900, p->tm_mon+1, p->tm_mday);
}

static int TestReadReport(char* szBuf, int nSize)
{
	char szFile[MAX_PATH];
	TestReportName(szFile);
	FILE* fp = fopen(szFile, "rb");
	if(!fp)
		return 0;
	int n = (int)fread(szBuf, 1, nSize-1, fp);
	fclose(fp);
	szBuf[n] = 0;
	return n;
}

TEST_CLASS(AnalystTests)
{
public:
	TEST_METHOD(TheLowResolutionClockIsMilliseconds)
	{
		Assert::IsFalse(CAnalyst::InitClock(false));
		Assert::AreEqual((DWORD)1234, CAnalyst::TickToMs(1234));
		DWORD t0 = CAnalyst::GetTick();
		::Sleep(20);
		DWORD t1 = CAnalyst::GetTick();
		Assert::IsTrue(t1 - t0 >= 10 && t1 - t0 < 2000);
	}

	TEST_METHOD(TheReportHoldsWhatWasAdded)
	{
		CTestInOut out;
		char szFile[MAX_PATH];
		TestReportName(szFile);
		::DeleteFileA(szFile);

		CAnalyst* p = CAnalyst::Instance();
		Assert::IsNotNull(p);
		Assert::IsTrue(p == CAnalyst::Instance());
		CAnalyst::InitClock(false);
		Assert::IsTrue(p->Register(0, ANALYST_MASK_TIME, "T0"));
		Assert::IsTrue(p->Register(1, ANALYST_MASK_SIZE, "S1"));
		Assert::IsTrue(p->Register(3, ANALYST_MASK_TIME, "T3"));
		p->AddTime(0, 10);
		p->AddTime(0, 30);
		p->AddTime(1, 99);
		p->AddSize(1, 100);
		p->AddSize(1, 50);
		p->AddTime("named", 7);
		p->Report();

		static char szText[8192];
		Assert::IsTrue(TestReadReport(szText, sizeof(szText)) > 0);
		Assert::IsNotNull(strstr(szText, "T0: " "count[2], total[40]ms, average[20.00]ms, max[30]ms.\r\n"));
		Assert::IsNotNull(strstr(szText, "S1: " "count[2], size[150], average[75], max["));
		Assert::IsNotNull(strstr(szText, "named: " "count[1], total[7]ms, average[7.00]ms, max[7]ms.\r\n"));
		Assert::IsNotNull(strstr(szText, "Total used: 47 ms.\r\n"));
		Assert::IsTrue(strncmp(szText, "==============", 14) == 0);

		p->Reset();
		::DeleteFileA(szFile);
		p->Report();
		Assert::IsTrue(TestReadReport(szText, sizeof(szText)) > 0);
		Assert::IsNotNull(strstr(szText, "T0: " "count[0], total[0]ms, average[0.00]ms, max[0]ms.\r\n"));
		Assert::IsNotNull(strstr(szText, "named: " "count[0], total[0]ms, average[0.00]ms, max[0]ms.\r\n"));
		Assert::IsNotNull(strstr(szText, "Total used: 0 ms.\r\n"));
	}
};
