#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "common.h"
#include "BaseType.h"
#include "StackDump.h"
#include "BaseFunc.h"
#include "CacheFile.h"
#include "logfile.h"
#include <time.h>
#include <stdio.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(SafeCopyTests)
{
public:
#ifdef	NDEBUG

	TEST_METHOD(NoTargetIsFalse)
	{
		Assert::IsFalse(SafeCopy(NULL, "abc", 8));
	}

	TEST_METHOD(NoSourceEmptiesTheTargetAndIsFalse)
	{
		char sz[8] = "xyz";
		Assert::IsFalse(SafeCopy(sz, NULL, 8));
		Assert::AreEqual('\0', sz[0]);
		Assert::AreEqual('y', sz[1]);
	}
#endif

	TEST_METHOD(NoLengthCopiesAll)
	{
		char sz[32];
		Assert::IsTrue(SafeCopy(sz, "a longer source text"));
		Assert::AreEqual("a longer source text", sz);
	}

	TEST_METHOD(ShorterThanTheBufferCopiesAll)
	{
		char sz[8];
		memset(sz, 'Q', sizeof(sz));
		Assert::IsTrue(SafeCopy(sz, "abcdef", 8));
		Assert::AreEqual("abcdef", sz);
		Assert::AreEqual('Q', sz[7]);
	}

	TEST_METHOD(EqualToTheBufferIsCut)
	{
		char sz[8];
		memset(sz, 'Q', sizeof(sz));
		Assert::IsFalse(SafeCopy(sz, "abcdefgh", 8));
		Assert::AreEqual("abcdefg", sz);
	}

	TEST_METHOD(LongerThanTheBufferIsCut)
	{
		char sz[12];
		memset(sz, 'Q', sizeof(sz));
		Assert::IsFalse(SafeCopy(sz, "abcdefghijklmnop", 8));
		Assert::AreEqual("abcdefg", sz);
		Assert::AreEqual('Q', sz[8]);
	}

	TEST_METHOD(TheCutCanSplitAGbkCharacter)
	{
		char sz[8];
		const char* pGbk = "\xCE\xB4\xC3\xFC\xC3\xFB";
		Assert::IsFalse(SafeCopy(sz, pGbk, 4));
		Assert::AreEqual(3, (int)strlen(sz));
		Assert::AreEqual((int)(unsigned char)0xCE, (int)(unsigned char)sz[0]);
		Assert::AreEqual((int)(unsigned char)0xC3, (int)(unsigned char)sz[2]);
		Assert::AreEqual('\0', sz[3]);
	}
};

TEST_CLASS(StringTests)
{
public:
	TEST_METHOD(FormatLongWritesDecimal)
	{
		String s;
		Assert::AreEqual("-2147483648", (const char*)s.FormatLong(-2147483647L - 1));
		Assert::AreEqual("0", (const char*)s.FormatLong(0));
		Assert::AreEqual("2147483647", (const char*)s.FormatLong(2147483647L));
	}

	TEST_METHOD(FormatDwordWritesUnsignedDecimal)
	{
		String s;
		Assert::AreEqual("4294967295", (const char*)s.FormatDword(0xFFFFFFFF));
	}

	TEST_METHOD(ConvertReadsDecimal)
	{
		String s;
		s.FormatLong(-12345);
		Assert::AreEqual(-12345L, s.ConvertLong());
		s.FormatLong(2147483647L);
		Assert::AreEqual((DWORD)2147483647, s.ConvertDword());
	}

	TEST_METHOD(AppendCompareAndAdd)
	{
		String a, b;
		a.FormatLong(12);
		b.FormatLong(3);
		a += b;
		a += 'x';
		Assert::AreEqual("123x", (const char*)a);
		Assert::AreEqual("123x3", (const char*)(a + b));
		Assert::IsTrue(a < b);
		Assert::IsFalse(a == b);
		String c;
		c.FormatLong(3);
		Assert::IsTrue(b == c);
	}

	TEST_METHOD(DefaultIsEmpty)
	{
		String s;
		Assert::AreEqual("", (const char*)s);
	}
};

static void	StackDumpTarget()	{}

TEST_CLASS(StackDumpTests)
{
public:
	TEST_METHOD(OneFrameFromTheContext)
	{
		CONTEXT ctx = {};
		ctx.Ebp	= 0;
		EXCEPTION_RECORD rec = {};
		rec.ExceptionAddress	= (PVOID)&StackDumpTarget;
		_EXCEPTION_POINTERS ep = { &rec, &ctx };
		char szBuf[128];
		memset(szBuf, 'Q', sizeof(szBuf));
		const char* p = DumpCallStack(6, szBuf, &ep);
		Assert::IsTrue(p == szBuf);
		char szExpect[32];
		sprintf(szExpect, "%p:%i ", (void*)&StackDumpTarget, 0);
		Assert::AreEqual(11, (int)strlen(szExpect));
		Assert::AreEqual((const char*)szExpect, szBuf);
	}

	TEST_METHOD(NoReadableFrameIsNull)
	{
		CONTEXT ctx = {};
		EXCEPTION_RECORD rec = {};
		rec.ExceptionAddress	= NULL;
		_EXCEPTION_POINTERS ep = { &rec, &ctx };
		char szBuf[16] = "xyz";
		Assert::IsNull(DumpCallStack(6, szBuf, &ep));
		Assert::AreEqual('\0', szBuf[0]);
	}

	TEST_METHOD(NegativeDepthIsNull)
	{
		char szBuf[16];
		Assert::IsNull(DumpCallStack(-1, szBuf, NULL));
	}

	TEST_METHOD(NoBufferGivesTheFramesAddress)
	{
		CONTEXT ctx = {};
		EXCEPTION_RECORD rec = {};
		rec.ExceptionAddress	= (PVOID)&StackDumpTarget;
		_EXCEPTION_POINTERS ep = { &rec, &ctx };
		Assert::IsTrue(DumpCallStack(0, NULL, &ep) == (const char*)&StackDumpTarget);
	}

	TEST_METHOD(TranslatorThrowsThePointers)
	{
		CSeTranslator xTrans;
		xTrans.Install();
		DWORD dwCode = 0;
		try
		{
			volatile int* pNull = NULL;
			*pNull = 1;
		}
		catch(_EXCEPTION_POINTERS e)
		{
			dwCode	= e.ExceptionRecord->ExceptionCode;
		}
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, dwCode);
	}
};

static void	TestOutPath(char* szPath, const char* pszName)
{
	strcpy(szPath, __FILE__);
	char* p = strrchr(szPath, '\\');
	strcpy(p ? p+1 : szPath, "out");
	::CreateDirectoryA(szPath, NULL);
	strcat(szPath, "\\");
	strcat(szPath, pszName);
}

static bool	TestReadFile(const char* pszFile, char* szBuf, int nSize)
{
	FILE* fp = fopen(pszFile, "rb");
	if(!fp)
		return false;
	int n = (int)fread(szBuf, 1, nSize-1, fp);
	szBuf[n] = 0;
	fclose(fp);
	return true;
}

static time_t	TestLocalTime(int nYear, int nMon, int nDay, int nHour, int nMin, int nSec)
{
	tm t = {};
	t.tm_year = nYear - 1900; t.tm_mon = nMon - 1; t.tm_mday = nDay;
	t.tm_hour = nHour; t.tm_min = nMin; t.tm_sec = nSec; t.tm_isdst = -1;
	return mktime(&t);
}

bool IsBetween(int nCurr, int nBegin, int nEnd);

TEST_CLASS(BaseFuncGroup1Tests)
{
public:
	TEST_METHOD(DumpBufferSeparatesEveryFourAndSixteen)
	{
		char buf[20];
		for(int i = 0; i < 20; i++)
			buf[i] = (char)(0xF0 + i);
		String s = DumpBuffer(buf, 20);
		Assert::AreEqual("f0f1f2f3-f4f5f6f7-f8f9fafb-fcfdfeff 00010203", (const char*)s);
	}

	TEST_METHOD(DateTextsAndStamps)
	{
		time_t t = TestLocalTime(2006, 10, 11, 9, 5, 7);
		char sz[32];
		DateTime(sz, t);
		Assert::AreEqual("2006-10-11 09:05:07", sz);
		DateTimeStamp(sz, t);
		Assert::AreEqual("20061011090507", sz);
		Assert::AreEqual(20061011, DateStamp(t));
		Assert::AreEqual(2006101109, DateHourStamp(t));
		Assert::AreEqual(20061101, DateStampPass(20061011, 21));
		Assert::AreEqual(20060930, DateStampPass(20061011, -11));
	}

	TEST_METHOD(ActiveTimeByMonthWeekAndDay)
	{
		time_t t = TestLocalTime(2006, 10, 11, 9, 5, 7);
		Assert::IsTrue(IsActiveTime(t, 1100090507));
		Assert::IsTrue(IsActiveTime(t, 3090507));
		Assert::IsTrue(IsActiveTime(t, 90507));
		Assert::IsFalse(IsActiveTime(t, 90508));
		Assert::IsFalse(IsActiveTime(t, 4090507));
	}

	TEST_METHOD(BetweenAndTimeRange)
	{
		Assert::IsTrue(IsBetween(5, 1, 10));
		Assert::IsFalse(IsBetween(10, 1, 10));
		Assert::IsTrue(IsBetween(11, 10, 1));
		Assert::IsTrue(IsBetween(0, 10, 1));
		Assert::IsFalse(IsBetween(5, 10, 1));
		time_t t = TestLocalTime(2006, 10, 11, 9, 5, 7);
		Assert::IsTrue(IsTimeRange(1100000000, 1110000000, t));
		Assert::IsTrue(IsTimeRange(3090000, 3100000, t));
		Assert::IsFalse(IsTimeRange(3100000, 3110000, t));
	}

	TEST_METHOD(StrStrChSkipsGbkTrailBytes)
	{
		const char* psz = "\xB0\x41" "A";
		Assert::IsTrue(StrStrCh(psz, "A") == psz + 2);
		Assert::IsNull(StrStrCh("abc", "abcd"));
		Assert::IsNull(StrStrCh("abc", ""));
	}
};

TEST_CLASS(CacheFileTests)
{
public:
	TEST_METHOD(BufferedUntilFlushed)
	{
		char szFile[MAX_PATH];
		TestOutPath(szFile, "cachefile_test.log");
		::DeleteFileA(szFile);
		Assert::IsTrue(CacheFile_Write(szFile, "%s -- %s", "one", "two\n"));
		char szText[256];
		Assert::IsFalse(TestReadFile(szFile, szText, sizeof(szText)));
		CacheFile_FlushAll();
		Assert::IsTrue(TestReadFile(szFile, szText, sizeof(szText)));
		Assert::AreEqual("one -- two\r\n", szText);
		::DeleteFileA(szFile);
	}

	TEST_METHOD(OneBufferPerNameWhateverTheCase)
	{
		char szFile[MAX_PATH], szUpper[MAX_PATH];
		TestOutPath(szFile, "cachefile_case.log");
		TestOutPath(szUpper, "CACHEFILE_CASE.LOG");
		::DeleteFileA(szFile);
		CacheFile_Write(szFile, "a");
		CacheFile_Write(szUpper, "b");
		CacheFile_FlushAll();
		char szText[64];
		Assert::IsTrue(TestReadFile(szFile, szText, sizeof(szText)));
		Assert::AreEqual("ab", szText);
		::DeleteFileA(szFile);
	}
};

TEST_CLASS(LogFileTests)
{
public:
	TEST_METHOD(MessageLineAfterTheHeader)
	{
		char szName[MAX_PATH];
		TestOutPath(szName, "logfile_test");
		time_t tNow = time(NULL);
		InitLog("title", szName, tNow);
		tm* pTm = localtime(&tNow);
		char szFile[MAX_PATH];
		sprintf(szFile, "%s %04d-%02d-%02d.LOG", szName, pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday);
		::DeleteFileA(szFile);
		LOGMSG("x %d", 5);
		static char szText[8192];
		Assert::IsTrue(TestReadFile(szFile, szText, sizeof(szText)));
		Assert::IsNotNull(strstr(szText, "title"));
		Assert::IsNotNull(strstr(szText, " Message: x 5\r\n"));
		::DeleteFileA(szFile);
	}
};

class CTestInOut
{
public:
	CTestInOut()
	{
		::GetCurrentDirectoryA(MAX_PATH, m_szOld);
		char szDir[MAX_PATH];
		TestOutPath(szDir, "logs");
		::CreateDirectoryA(szDir, NULL);
		::SetCurrentDirectoryA(szDir);
		::CreateDirectoryA("syslog", NULL);
		::CreateDirectoryA("gmlog", NULL);
	}
	~CTestInOut()	{ ::SetCurrentDirectoryA(m_szOld); }
private:
	char	m_szOld[MAX_PATH];
};

static void	TestToday(char* szDate)
{
	time_t t = time(NULL);
	tm* p = localtime(&t);
	sprintf(szDate, "%d-%d-%d", p->tm_year+1900, p->tm_mon+1, p->tm_mday);
}

TEST_CLASS(BaseFuncGroup2Tests)
{
public:
	TEST_METHOD(TimeTextNeedsMoreThanTwentyBytes)
	{
		time_t t = TestLocalTime(2006, 10, 11, 9, 5, 7);
		char sz[32];
		memset(sz, 'Q', sizeof(sz));
		FormatTimeText(sz, 20, &t);
		Assert::AreEqual('Q', sz[0]);
		FormatTimeText(sz, 21, &t);
		Assert::AreEqual("2006-10-11 09:05:07\n", sz);
	}

	TEST_METHOD(LogSaveNamesTheFileByTheDate)
	{
		CTestInOut xIn;
		char szDate[32], szFile[MAX_PATH], szText[4096];
		TestToday(szDate);
		sprintf(szFile, "syslog/sys %s 0.log", szDate);
		::DeleteFileA(szFile);
		LogSave("line %d", 7);
		Assert::IsTrue(TestReadFile(szFile, szText, sizeof(szText)));
		Assert::IsTrue(strncmp(szText, "line 7 -- ", 10) == 0);
		::DeleteFileA(szFile);
	}

	TEST_METHOD(MyLogSaveIsCached)
	{
		CTestInOut xIn;
		char szDate[32], szFile[MAX_PATH], szText[4096];
		TestToday(szDate);
		sprintf(szFile, "mylog %s.log", szDate);
		::DeleteFileA(szFile);
		MyLogSave("mylog", "v=%d", 3);
		Assert::IsFalse(TestReadFile(szFile, szText, sizeof(szText)));
		CacheFile_FlushAll();
		Assert::IsTrue(TestReadFile(szFile, szText, sizeof(szText)));
		Assert::IsTrue(strncmp(szText, "v=3 -- ", 7) == 0);
		::DeleteFileA(szFile);
	}

	TEST_METHOD(MsgLogSaveAddsTheTimeText)
	{
		CTestInOut xIn;
		char szDate[32], szFile[MAX_PATH], szText[4096];
		TestToday(szDate);
		sprintf(szFile, "msglog %s.log", szDate);
		::DeleteFileA(szFile);
		MsgLogSave("msglog", "%s", "sql");
		CacheFile_FlushAll();
		Assert::IsTrue(TestReadFile(szFile, szText, sizeof(szText)));
		Assert::IsTrue(strncmp(szText, "sql -- ", 7) == 0);
		Assert::AreEqual(7 + 20 + 1, (int)strlen(szText));
		::DeleteFileA(szFile);
	}
};

TEST_CLASS(BaseFuncGroup3Tests)
{
public:
	TEST_METHOD(RandGetDrawsFromRand)
	{
		srand(12345);
		int a = rand(), b = rand();
		srand(12345);
		Assert::AreEqual((int)((unsigned)((a << 15) + b) % 1000u), RandGet(1000));
		Assert::AreEqual(0, RandGet(0));
		Assert::AreEqual(0, RandGet(-5));
	}

	TEST_METHOD(RandomDeviationStaysInRange)
	{
		srand(1);
		for(int i = 0; i < 200; i++)
		{
			double d = RandomDeviationGet(0.3);
			Assert::IsTrue(d >= -0.3 && d <= 0.3);
		}
	}

	TEST_METHOD(MulDivThroughSixtyFourBits)
	{
		Assert::AreEqual((DWORD)3000000000u, MulDivDword(3000000000u, 1000000u, 1000000u));
		__int64 a = 30000000000, b = 3, c = 7;
		Assert::IsTrue(MulDivInt64(a, b, c) == 12857142857);
	}

	TEST_METHOD(TimeGetDayUsesTheRawYear)
	{
		time_t t = time(NULL);
		tm* p = localtime(&t);
		DWORD dwExpect = p->tm_year*10000 + (p->tm_mon+1)*100 + p->tm_mday;
		Assert::AreEqual(dwExpect, TimeGet(TIME_DAY));
		Assert::IsTrue(TimeGet(TIME_SECOND) - (DWORD)t <= 1);
	}

	TEST_METHOD(DdaLineStepsOnTheLongAxis)
	{
		vector<POINT> v;
		DDALineEx(0, 0, 3, 1, v);
		Assert::AreEqual(3, (int)v.size());
		Assert::AreEqual(1, (int)v[0].x); Assert::AreEqual(0, (int)v[0].y);
		Assert::AreEqual(2, (int)v[1].x); Assert::AreEqual(1, (int)v[1].y);
		Assert::AreEqual(3, (int)v[2].x); Assert::AreEqual(1, (int)v[2].y);
		DDALineEx(5, 5, 5, 5, v);
		Assert::AreEqual(0, (int)v.size());
	}
};

TEST_CLASS(BaseFuncGroup3bTests)
{
public:
	TEST_METHOD(StringCheckRefusesControlAndCutCharacters)
	{
		char sz1[] = "abc", sz2[] = "a\x01", sz3[] = "a\n", sz4[] = "\x80", sz5[] = "a\xB0";
		Assert::IsTrue(StringCheck(sz1));
		Assert::IsFalse(StringCheck(sz2));
		Assert::IsFalse(StringCheck(sz3));
		Assert::IsTrue(StringCheck(sz3, true));
		Assert::IsFalse(StringCheck(sz4));
		Assert::IsFalse(StringCheck(sz5));
	}

	TEST_METHOD(NameStrCheckRefusesWordsAndCharacters)
	{
		char szOk[] = "abc", szSpace[] = "a b", szGm[] = "xGMx", szNone[] = "无", szNoneEn[] = "None", szNoneIn[] = "Nonea", szEmpty[] = "", szGame[] = "魔域a",
			 szNew[] = "a外挂", szTibet[] = "TIBET";
		Assert::IsTrue(NameStrCheck(szOk));
		Assert::IsFalse(NameStrCheck(szSpace));
		Assert::IsFalse(NameStrCheck(szGm));
		Assert::IsFalse(NameStrCheck(szNone));
		Assert::IsFalse(NameStrCheck(szNoneEn));
		Assert::IsTrue(NameStrCheck(szNoneIn));
		Assert::IsFalse(NameStrCheck(szEmpty));
		Assert::IsFalse(NameStrCheck(szGame));
		Assert::IsFalse(NameStrCheck(szNew));
		Assert::IsFalse(NameStrCheck(szTibet));
	}

	TEST_METHOD(TalkQuoteAndEmptyChecks)
	{
		char szOk[] = "hi", szQuote[] = "a\"b", szWord[] = "x法轮", szLine[] = "a\r\nb";
		Assert::IsTrue(TalkStrCheck(szOk));
		Assert::IsFalse(TalkStrCheck(szQuote));
		Assert::IsFalse(TalkStrCheck(szWord));
		Assert::IsTrue(TalkStrCheck(szLine, true));
		Assert::IsTrue(QuoteCheck("abc"));
		Assert::IsFalse(QuoteCheck("a'b"));
		Assert::IsFalse(QuoteCheck("a\\b"));
		Assert::IsFalse(QuoteCheck(""));
		Assert::IsTrue(IsStrNotEmpty("a"));
		Assert::IsFalse(IsStrNotEmpty(""));
		Assert::IsFalse(IsStrNotEmpty(NULL));
	}

	TEST_METHOD(TimeAddHourCarries)
	{
		Assert::AreEqual((DWORD)6101201, TimeAddHour(6101123, 2));
		Assert::AreEqual((DWORD)6110101, TimeAddHour(6103123, 2));
		Assert::AreEqual((DWORD)7010101, TimeAddHour(6123123, 2));
		Assert::AreEqual((DWORD)6100300, TimeAddHour(6100100, 48));
	}

	TEST_METHOD(StampDifferences)
	{
		Assert::AreEqual(2, HourStampDiff(6101201, 6101123));
		Assert::AreEqual(-2, HourStampDiff(6101123, 6101201));
		Assert::AreEqual(21, DateStampDiff(61101, 61011));
		Assert::AreEqual(21, MonthDayDiff(1101, 1011));
	}
};

#include "MyHeap.h"

TEST_CLASS(MyHeapTests)
{
public:
	TEST_METHOD(AllocZeroesAndFreeReturns)
	{
		CMyHeap xHeap("test");
		Assert::IsNull(xHeap.Alloc(0));
		unsigned char* p = (unsigned char*)xHeap.Alloc(64);
		Assert::IsNotNull(p);
		for(int i = 0; i < 64; i++)
			Assert::AreEqual(0, (int)p[i]);
		Assert::IsTrue(xHeap.IsValidPt(p) != FALSE);
		xHeap.Free(p);
		xHeap.Free(NULL);
	}

	TEST_METHOD(IsValidPtRefusesOutOfRange)
	{
		CMyHeap xHeap;
		Assert::IsFalse(xHeap.IsValidPt(NULL) != FALSE);
		Assert::IsFalse(xHeap.IsValidPt((void*)0x0000FFFF) != FALSE);
		Assert::IsFalse(xHeap.IsValidPt((void*)0x7FFEFFFF) != FALSE);
	}
};

#include "IniFile.h"

static void	TestFixturePath(char* szPath, const char* pszName)
{
	strcpy(szPath, __FILE__);
	char* p = strrchr(szPath, '\\');
	strcpy(p ? p+1 : szPath, "fixtures\\");
	strcat(szPath, pszName);
}

TEST_CLASS(IniFileTests)
{
public:
	TEST_METHOD(GetStringTrimsAndSkipsComments)
	{
		char szFile[MAX_PATH], buf[64];
		TestFixturePath(szFile, "sample.ini");
		CIniFile ini(szFile, "section");
		Assert::IsTrue(ini.GetString(buf, "Name", sizeof(buf)));
		Assert::AreEqual("Value with tail", buf);
		Assert::IsTrue(ini.GetString(buf, "Tabbed", sizeof(buf)));
		Assert::AreEqual("tabs", buf);
		Assert::IsFalse(ini.GetString(buf, "Missing", sizeof(buf)));
		Assert::AreEqual("", buf);
	}

	TEST_METHOD(GetIntAndTheBufferBound)
	{
		char szFile[MAX_PATH], buf[6];
		TestFixturePath(szFile, "sample.ini");
		CIniFile ini(szFile, "Section");
		Assert::AreEqual(1234, ini.GetInt("number"));
		Assert::AreEqual(0, ini.GetInt("Missing"));
		Assert::IsTrue(ini.GetString(buf, "Name", sizeof(buf)));
		Assert::AreEqual("Value", buf);
	}

	TEST_METHOD(SetSectionMovesTheSearch)
	{
		char szFile[MAX_PATH], buf[64];
		TestFixturePath(szFile, "sample.ini");
		CIniFile ini(szFile, "Other");
		Assert::IsTrue(ini.GetString(buf, "Name", sizeof(buf)));
		Assert::AreEqual("other", buf);
		ini.SetSection("Last");
		Assert::IsTrue(ini.GetString(buf, "Name", sizeof(buf)));
		Assert::AreEqual("last", buf);
	}
};

#include "ThreadBase.h"

class CTestThread : public CThreadBase
{
public:
	CTestThread(int nRuns) : m_nRuns(nRuns), m_nDone(0), m_bCaught(false), m_bInit(false), m_bDestroy(false) {}
	int		m_nRuns, m_nDone;
	bool	m_bCaught, m_bInit, m_bDestroy;
protected:
	virtual void	OnInit()		{ m_bInit = true; }
	virtual void	OnDestroy()		{ m_bDestroy = true; }
	virtual bool	OnProcess()
	{
		if(m_nDone == 0)
		{
			try
			{
				volatile int* pNull = NULL;
				*pNull = 1;
			}
			catch(_EXCEPTION_POINTERS)
			{
				m_bCaught = true;
			}
		}
		return ++m_nDone < m_nRuns;
	}
};

TEST_CLASS(ThreadBaseTests)
{
public:
	TEST_METHOD(RunsUntilOnProcessStopsWithTheTranslator)
	{
		CTestThread xThread(3);
		Assert::IsFalse(xThread.SetThreadPriority(1));
		Assert::IsTrue(xThread.CreateThread(true));
		Assert::IsTrue(xThread.SetThreadPriority(THREAD_PRIORITY_NORMAL));
		for(int i = 0; i < 200 && !xThread.m_bDestroy; i++)
			::Sleep(10);
		Assert::IsTrue(xThread.m_bInit);
		Assert::AreEqual(3, xThread.m_nDone);
		Assert::IsTrue(xThread.m_bDestroy);
		Assert::IsTrue(xThread.m_bCaught);
		Assert::IsTrue(xThread.CloseThread(1000));
	}

	TEST_METHOD(SuspendedUntilResumedOrClosed)
	{
		CTestThread xThread(1000000);
		Assert::IsTrue(xThread.CreateThread(false));
		::Sleep(50);
		Assert::IsFalse(xThread.m_bInit);
		Assert::IsTrue(xThread.CloseThread(5000));
		Assert::IsTrue(xThread.m_bDestroy);
	}
};

#include "TimeOut.h"

TEST_CLASS(TimeOutTests)
{
public:
	TEST_METHOD(MillisecondTimerStartsFiresAndClears)
	{
		CTimeOutMS tLong;
		tLong.Startup(100000);
		Assert::IsTrue(tLong.IsActive());
		Assert::IsFalse(tLong.TimeOver());
		CTimeOutMS t;
		Assert::IsFalse(t.IsActive());
		t.Startup(1);
		::Sleep(50);
		Assert::IsTrue(t.TimeOver());
		Assert::IsFalse(t.IsActive());
		Assert::AreEqual(0, t.GetInterval());
	}

	TEST_METHOD(MillisecondTickAccumulates)
	{
		CTimeOutMS t;
		t.Startup(1000);
		Assert::IsFalse(t.ToNextTick(1000));
		for(int i = 0; i < 20; i++)
		{
			CTimeOutMS u;
			u.Startup(200);
			const clock_t tStart	= clock();
			while(clock() - tStart < 250)
				::Sleep(5);
			const bool bDue		= u.ToNextTick(200);
			const int nRemain	= u.GetRemain();
			if(clock() - tStart >= 390)
				continue;
			Assert::IsTrue(bDue);
			Assert::IsTrue(nRemain <= 200);
			return;
		}
		Assert::Fail(L"no try of 20 ran undisturbed: the machine is too loaded for this test");
	}
};

#include "NetStringPacker.h"

TEST_CLASS(NetStringPackerTests)
{
public:
	TEST_METHOD(PacksCountLengthsAndBytes)
	{
		char buf[16];
		CNetStringPacker xPacker;
		xPacker.SetBuf(buf, sizeof(buf));
		Assert::IsTrue(xPacker.AddString("ab") != FALSE);
		Assert::IsTrue(xPacker.AddString(NULL) != FALSE);
		Assert::IsTrue(xPacker.AddString("c") != FALSE);
		const unsigned char expect[] = { 3, 2, 'a', 'b', 0, 1, 'c', 0 };
		Assert::AreEqual(0, memcmp(buf, expect, sizeof(expect)));
		Assert::AreEqual(3u, xPacker.GetStrAmount());
		Assert::AreEqual(7u, xPacker.GetSize());
	}

	TEST_METHOD(GetStringNeedsRoomForTheTerminator)
	{
		char buf[16], out[8];
		CNetStringPacker xPacker;
		xPacker.SetBuf(buf, sizeof(buf));
		xPacker.AddString("abc");
		xPacker.AddString("de");
		Assert::IsTrue(xPacker.GetString(1, out, sizeof(out)) != FALSE);
		Assert::AreEqual("de", out);
		Assert::IsFalse(xPacker.GetString(0, out, 3) != FALSE);
		Assert::AreEqual("", out);
		Assert::IsFalse(xPacker.GetString(2, out, sizeof(out)) != FALSE);
	}

	TEST_METHOD(GetStringStaysInsideThePack)
	{
		char area[12], out[64];
		memset(area, 'x', sizeof(area));
		CNetStringPacker xPacker;
		xPacker.SetBuf(area, 8);
		area[0] = 2; area[1] = 3; memcpy(area + 2, "abc", 3); area[5] = 6;
		Assert::IsTrue(xPacker.GetString(0, out, sizeof(out)) != FALSE);
		Assert::AreEqual("abc", out);
		Assert::IsFalse(xPacker.GetString(1, out, sizeof(out)) != FALSE);
		Assert::AreEqual("", out);
		area[0] = 4; area[5] = 200;
		Assert::IsFalse(xPacker.GetString(3, out, sizeof(out)) != FALSE);
		Assert::AreEqual(206u, xPacker.GetSize());
	}

	TEST_METHOD(AddStringRefusesLongOrUnset)
	{
		CNetStringPacker xPacker;
		Assert::IsFalse(xPacker.AddString("x") != FALSE);
		char buf[300], sz[257];
		memset(sz, 'a', 256); sz[256] = 0;
		xPacker.SetBuf(buf, sizeof(buf));
		Assert::IsFalse(xPacker.AddString(sz) != FALSE);
		char szSmall[4];
		xPacker.SetBuf(szSmall, sizeof(szSmall));
		Assert::IsFalse(xPacker.AddString("abcd") != FALSE);
	}
};

TEST_CLASS(MySingleLockTests)
{
public:
	TEST_METHOD(EntersForItsScope)
	{
		CRITICAL_SECTION cs;
		::InitializeCriticalSection(&cs);
		{
			CMySingleLock xLock(&cs);
			Assert::AreEqual(1L, cs.RecursionCount);
			Assert::IsTrue((DWORD)(DWORD_PTR)cs.OwningThread == ::GetCurrentThreadId());
		}
		Assert::AreEqual(0L, cs.RecursionCount);
		::DeleteCriticalSection(&cs);
	}
};

#include "MyCriticalSection.h"

class CTestCs : public CMyCriticalSection
{
public:
	LONG	Recursion() const	{ return m_xCritSect.RecursionCount; }
};

TEST_CLASS(MyCriticalSectionTests)
{
public:
	TEST_METHOD(LockAndUnlockNest)
	{
		CTestCs xCs;
		xCs.Lock();
		xCs.Lock();
		Assert::AreEqual(2L, xCs.Recursion());
		xCs.Unlock();
		Assert::AreEqual(1L, xCs.Recursion());
		xCs.Unlock();
		Assert::AreEqual(0L, xCs.Recursion());
	}
};

#include "mycom.h"

struct CTestComA;
struct CTestComB;
GUID_DECLARE(CTestComA, 4321)
GUID_DECLARE(CTestComB, 4322)
struct ITestCom
{
	template<TYPENAME T>
		T*			QueryInterface(T** ppT)		{ return (T*)QueryInterface(GUID_OF(T), (void**)ppT); }
	virtual void*	QueryInterface(int id, void** ppT)	= 0;
};
struct CTestComA : ITestCom
{
	virtual void*	QueryInterface(int id, void** ppT)	{ void* p = (id == GUID_OF(CTestComA)) ? this : NULL; if(ppT) *ppT = p; return p; }
};
struct CTestComB
{
	CTestComB(CTestComA* pA) : m_pA(pA) {}
	DEFINE_QI(CTestComA, m_pA)
	CTestComA*	m_pA;
};

TEST_CLASS(MyComTests)
{
public:
	TEST_METHOD(CastThroughTheInterfaceAsksForTheTypesId)
	{
		CTestComA xA;
		ITestCom* pI = &xA;
		CTestComA* p = NULL;
		Assert::IsTrue(Cast(&p, pI));
		Assert::IsTrue(p == &xA);
		CTestComB* pWrong = NULL;
		Assert::IsFalse(Cast(&pWrong, pI));
		Assert::IsNull(pWrong);
		ITestCom* pNull = NULL;
		p = &xA;
		Assert::IsFalse(Cast(&p, pNull));
		Assert::IsNull(p);
	}

	TEST_METHOD(OneArgumentCastReturnsThePointer)
	{
		CTestComA xA;
		ITestCom* pI = &xA;
		Assert::IsTrue(Cast<CTestComA>(pI) == &xA);
		Assert::IsNull(Cast<CTestComB>(pI));
		ITestCom* pNull = NULL;
		Assert::IsNull(Cast<CTestComA>(pNull));
	}

	TEST_METHOD(CastThroughDefineQiReturnsTheMember)
	{
		CTestComA xA;
		CTestComB xB(&xA);
		CTestComA* p = NULL;
		Assert::IsTrue(Cast(&p, &xB));
		Assert::IsTrue(p == &xA);
	}
};

#include "Array.h"

TEST_CLASS(ArrayTests)
{
public:
	TEST_METHOD(IteratorVisitsEachInOrder)
	{
		Array<int> a;
		a.Push(1); a.Push(2); a.Push(3);
		String str;
		for(Array<int>::Iterator it = a.NewEnum(); it.Next(); )
			str += ::DumpString(*(int*)it);
		Assert::AreEqual("123", (const char*)str);
	}

	TEST_METHOD(DeleteDuringTheWalkVisitsTheNext)
	{
		Array<int> a;
		a.Push(1); a.Push(2); a.Push(3);
		String str;
		for(Array<int>::Iterator it = a.NewEnum(); it.Next(); )
		{
			str += ::DumpString(*(int*)it);
			if(*(int*)it == 2)
				Assert::IsTrue(a.DelObj(it));
		}
		Assert::AreEqual("123", (const char*)str);
		Assert::AreEqual(2, a.Size());
		Assert::AreEqual(3, a[1]);
	}

	TEST_METHOD(PushDuringTheWalkIsNotVisited)
	{
		Array<int> a;
		a.Push(1); a.Push(2);
		int n = 0;
		for(Array<int>::Iterator it = a.NewEnum(); it.Next(); n++)
			a.Push(9);
		Assert::AreEqual(2, n);
		Assert::AreEqual(4, a.Size());
	}

	TEST_METHOD(ConstIteratorVisitsEachInOrder)
	{
		Array<int> a;
		a.Push(4); a.Push(5);
		const Array<int>& c = a;
		int nSum = 0;
		for(Array<int>::ConstIterator it = c.NewEnum(); it.Next(); )
			nSum += *(const int*)it;
		Assert::AreEqual(9, nSum);
	}

	TEST_METHOD(IndexersAndDelete)
	{
		Array<int> a(3);
		Assert::AreEqual(3, a.Size());
		a[0] = 7; a.At(1) = 8; a[2] = 9;
		Assert::IsTrue(a.DelObj(0));
		Assert::AreEqual(8, a.At(0));
		const Array<int> b(a);
		Assert::AreEqual(9, b[1]);
		Assert::AreEqual("{ 8, 9 }", (const char*)b.Dump());
		a.Clear();
		Assert::AreEqual(0, a.Size());
		Assert::AreEqual(2, b.Size());
	}
};

#include "MyArray.h"

TEST_CLASS(MyArrayTests)
{
public:
	TEST_METHOD(IndexReachesTheElement)
	{
		CMyArray<int, 4> a;
		a[0] = 10; a[3] = 13;
		Assert::AreEqual(10, a[0]);
		Assert::AreEqual(13, a[(unsigned char)3]);
		const CMyArray<int, 4>& c = a;
		Assert::AreEqual(13, c[3L]);
	}

	TEST_METHOD(BufferConstructorAndCharView)
	{
		const int buf[2] = { 0x41424344, 0x45464748 };
		CMyArray<int, 3> a(buf, 2);
		Assert::AreEqual(0x45464748, a[1]);
		char* p = a;
		Assert::AreEqual((int)'D', (int)p[0]);
	}
};

#include "TickOver.h"

TEST_CLASS(TickOverTests)
{
public:
	TEST_METHOD(StartupSetsTheSpan)
	{
		CTickOver t;
		Assert::AreEqual(0, t.GetEnd());
		t.Startup(100, 30);
		Assert::AreEqual(100, t.GetBegin());
		Assert::AreEqual(130, t.GetEnd());
		Assert::AreEqual(30, t.GetDurable());
		Assert::AreEqual(10, t.GetDurable(120));
		Assert::IsFalse(t.IsTickOver(129));
		Assert::IsTrue(t.IsTickOver(130));
	}

	TEST_METHOD(ToNextTimeStepsBySpan)
	{
		CTickOver t;
		t.Startup(100, 30);
		Assert::IsFalse(t.ToNextTime(129));
		Assert::IsTrue(t.ToNextTime(200));
		Assert::AreEqual(130, t.GetBegin());
		Assert::AreEqual(160, t.GetEnd());
		Assert::IsTrue(t.ToNextTime(200));
		Assert::AreEqual(190, t.GetEnd());
	}
};

#include "AutoLink.h"

struct CTestLinkOwner
{
	CTestLinkOwner()													{ m_link.Init(this); }
	CAutoLink<CTestLinkOwner>&	QueryLink(const CAutoLink<CTestLinkOwner>&)	{ return m_link; }
	CAutoLink<CTestLinkOwner>	m_link;
};

TEST_CLASS(AutoLinkTests)
{
public:
	TEST_METHOD(SlaveSeesTheOwner)
	{
		CTestLinkOwner xOwner;
		CAutoLink<CTestLinkOwner> a(&xOwner);
		CAutoLink<CTestLinkOwner> b(a);
		Assert::IsTrue((CTestLinkOwner*)a == &xOwner);
		Assert::IsTrue((CTestLinkOwner*)b == &xOwner);
	}

	TEST_METHOD(MasterClearClearsEverySlave)
	{
		CTestLinkOwner xOwner;
		CAutoLink<CTestLinkOwner> a, b, c;
		a = &xOwner; b = &xOwner; c = a;
		xOwner.m_link.Clear();
		Assert::IsNull((CTestLinkOwner*)a);
		Assert::IsNull((CTestLinkOwner*)b);
		Assert::IsNull((CTestLinkOwner*)c);
		Assert::IsNull((CTestLinkOwner*)xOwner.m_link);
	}

	TEST_METHOD(SlaveClearLeavesOnlyItself)
	{
		CTestLinkOwner xOwner;
		CAutoLink<CTestLinkOwner> a(&xOwner);
		{
			CAutoLink<CTestLinkOwner> b(&xOwner);
			CAutoLink<CTestLinkOwner> c(&xOwner);
			b.Clear();
			Assert::IsNull((CTestLinkOwner*)b);
			Assert::IsTrue((CTestLinkOwner*)c == &xOwner);
		}
		Assert::IsTrue((CTestLinkOwner*)a == &xOwner);
		xOwner.m_link.Clear();
		Assert::IsNull((CTestLinkOwner*)a);
	}
};

typedef	unsigned long	OBJID;
#include "AutoLinkSet.h"

struct CTestSetOwner
{
	CTestSetOwner(OBJID id) : m_id(id)										{ m_link.Init(this); }
	OBJID						GetID()										{ return m_id; }
	CAutoLink<CTestSetOwner>&	QueryLink(const CAutoLink<CTestSetOwner>&)	{ return m_link; }
	OBJID						m_id;
	CAutoLink<CTestSetOwner>	m_link;
};

TEST_CLASS(AutoLinkSetTests)
{
public:
	TEST_METHOD(AddFindAndCount)
	{
		CTestSetOwner a(1), b(2);
		CAutoLinkSet<CTestSetOwner> set;
		Assert::IsTrue(set.AddObj(&a));
		Assert::IsTrue(set.AddObj(&b));
		Assert::AreEqual(2, set.Size());
		Assert::IsTrue(set.GetObj(2) == &b);
		Assert::IsNull(set.GetObj(3));
	}

	TEST_METHOD(DelObjById)
	{
		CTestSetOwner a(1), b(2);
		CAutoLinkSet<CTestSetOwner> set;
		set.AddObj(&a); set.AddObj(&b);
		Assert::IsTrue(set.DelObj(1));
		Assert::IsFalse(set.DelObj(1));
		Assert::AreEqual(1, set.Size());
		Assert::IsTrue(set.GetObj(2) == &b);
	}

	TEST_METHOD(GetObjByIndexReturnsTheOwner)
	{
		CTestSetOwner a(1), b(2);
		CAutoLinkSet<CTestSetOwner> set;
		set.AddObj(&a); set.AddObj(&b);
		Assert::IsTrue(set.GetObjByIndex(0) == &a);
		Assert::IsTrue(set.GetObjByIndex(1) == &b);
		Assert::AreEqual(2, set.Size());
	}

	TEST_METHOD(NextWalksFromTheLast)
	{
		CTestSetOwner a(1), b(2), c(3);
		CAutoLinkSet<CTestSetOwner> set;
		set.AddObj(&a); set.AddObj(&b); set.AddObj(&c);
		CAutoLinkSet<CTestSetOwner>::Iterator it = set.NewEnum();
		Assert::IsTrue(it.Next()); Assert::IsTrue((CTestSetOwner*)it == &c);
		Assert::IsTrue(it.Next()); Assert::IsTrue((CTestSetOwner*)it == &b);
		Assert::IsTrue(it.Next()); Assert::IsTrue((CTestSetOwner*)it == &a);
		Assert::IsFalse(it.Next());
		Assert::IsNull((CTestSetOwner*)it);
	}
};

#include "AutoPtr.h"

struct CTestReleased
{
	static CTestReleased*	CreateNew()			{ s_nCreated++; return new CTestReleased; }
	virtual void			Release()			{ s_nReleased++; delete this; }
	int						Value()				{ return 7; }
	static int	s_nCreated;
	static int	s_nReleased;
};
int CTestReleased::s_nCreated = 0;
int CTestReleased::s_nReleased = 0;

TEST_CLASS(AutoPtrTests)
{
public:
	TEST_METHOD(DestructorReleasesTheObject)
	{
		CTestReleased::s_nReleased = 0;
		{
			CAutoPtr<CTestReleased> p;
			p = new CTestReleased;
			Assert::AreEqual(7, p->Value());
		}
		Assert::AreEqual(1, CTestReleased::s_nReleased);
		{
			CAutoPtr<CTestReleased> q;
		}
		Assert::AreEqual(1, CTestReleased::s_nReleased);
	}

	TEST_METHOD(PopHandsTheObjectBack)
	{
		CTestReleased::s_nReleased = 0;
		CTestReleased* pObj = NULL;
		{
			CAutoPtr<CTestReleased> p(new CTestReleased);
			pObj = p.pop();
			Assert::IsNull((CTestReleased*)p);
		}
		Assert::AreEqual(0, CTestReleased::s_nReleased);
		pObj->Release();
	}

	TEST_METHOD(JavaObjMadeOnFirstUse)
	{
		CTestReleased::s_nCreated = 0;
		CTestReleased::s_nReleased = 0;
		{
			CJavaObj<CTestReleased> o;
			Assert::AreEqual(0, CTestReleased::s_nCreated);
			Assert::AreEqual(7, o->Value());
			Assert::AreEqual(7, o->Value());
			Assert::AreEqual(1, CTestReleased::s_nCreated);
		}
		Assert::AreEqual(1, CTestReleased::s_nReleased);
	}
};

#include "GameObjSet.h"

struct CTestSetObj
{
	CTestSetObj(OBJID id) : m_id(id), m_nReleased(0)	{}
	virtual OBJID	GetID()					{ return m_id; }
	virtual void	ReleaseByOwner()		{ m_nReleased++; }
	OBJID	m_id;
	int		m_nReleased;
};

TEST_CLASS(GameObjSetTests)
{
public:
	TEST_METHOD(AddAndFind)
	{
		CTestSetObj a(1), b(2);
		IGameObjSet<CTestSetObj>* pSet = CGameObjSet<CTestSetObj>::CreateNew(true);
		Assert::IsTrue(pSet->AddObj(&a));
		Assert::IsTrue(pSet->AddObj(&b));
		Assert::AreEqual(2, pSet->GetAmount());
		Assert::IsTrue(pSet->GetObjByIndex(1) == &b);
		Assert::IsTrue(pSet->GetObj(1) == &a);
		Assert::IsNull(pSet->GetObj(3));
		pSet->Release();
	}

	TEST_METHOD(DelReleasesPopDoesNot)
	{
		CTestSetObj a(1), b(2);
		IGameObjSet<CTestSetObj>* pSet = CGameObjSet<CTestSetObj>::CreateNew(true);
		pSet->AddObj(&a); pSet->AddObj(&b);
		Assert::IsTrue(pSet->DelObj(1));
		Assert::AreEqual(1, a.m_nReleased);
		Assert::IsFalse(pSet->DelObj(1));
		Assert::IsTrue(pSet->PopObj(2) == &b);
		Assert::AreEqual(0, b.m_nReleased);
		Assert::AreEqual(0, pSet->GetAmount());
		pSet->Release();
	}

	TEST_METHOD(NotOwnerReleasesNothing)
	{
		CTestSetObj a(1);
		IGameObjSet<CTestSetObj>* pSet = CGameObjSet<CTestSetObj>::CreateNew(false);
		pSet->AddObj(&a);
		Assert::IsTrue(pSet->DelObj(1));
		Assert::AreEqual(0, a.m_nReleased);
		pSet->Release();
	}

	TEST_METHOD(ReleaseClearsTheOwnedObjects)
	{
		CTestSetObj a(1), b(2);
		IGameObjSet<CTestSetObj>* pSet = CGameObjSet<CTestSetObj>::CreateNew(true);
		pSet->AddObj(&a); pSet->AddObj(&b);
		pSet->Release();
		Assert::AreEqual(1, a.m_nReleased);
		Assert::AreEqual(1, b.m_nReleased);
	}

	TEST_METHOD(NextAndDelObjByIterator)
	{
		CTestSetObj a(1), b(2), c(3);
		CGameObjSet<CTestSetObj>* pSet = CGameObjSet<CTestSetObj>::CreateNew(true);
		pSet->AddObj(&a); pSet->AddObj(&b); pSet->AddObj(&c);
		CGameObjSet<CTestSetObj>::Iterator it = pSet->NewEnum();
		Assert::IsTrue(it.Next()); Assert::IsTrue((CTestSetObj*)it == &c);
		Assert::IsTrue(it.Next()); Assert::IsTrue((CTestSetObj*)it == &b);
		Assert::IsTrue(pSet->DelObj(it));
		Assert::AreEqual(1, b.m_nReleased);
		Assert::IsTrue(it.Next()); Assert::IsTrue((CTestSetObj*)it == &a);
		Assert::IsFalse(it.Next());
		Assert::AreEqual(2, pSet->Size());
		pSet->Release();
	}
};

#include "Index.h"

TEST_CLASS(IndexTests)
{
public:
	TEST_METHOD(AddFindAndRead)
	{
		Index<int, int> idx;
		Assert::IsTrue(idx.Add(3, 30));
		Assert::IsTrue(idx.Add(1, 10));
		Assert::IsTrue(idx.IsIn(3));
		Assert::IsFalse(idx.IsIn(2));
		Assert::AreEqual(30, idx[3]);
		Assert::AreEqual(10, idx.At(1));
		idx[3] = 31;
		Assert::AreEqual(31, idx.At(3));
		Assert::AreEqual(2ul, idx.Size());
	}

	TEST_METHOD(ReplaceDeleteAndWalk)
	{
		Index<int, int> idx;
		idx.Add(2, 20); idx.Add(1, 10); idx.Add(2, 21);
		Assert::AreEqual(2ul, idx.Size());
		Assert::AreEqual(21, idx[2]);
		Index<int, int>::Iterator it = idx.Begin();
		Assert::AreEqual(1, idx.Key(it));
		it++;
		Assert::AreEqual(21, idx.Data(it));
		it++;
		Assert::IsTrue(it == idx.End());
		Assert::IsTrue(idx.Del(1));
		Assert::IsFalse(idx.IsIn(1));
		idx.Clear();
		Assert::AreEqual(0ul, idx.Size());
	}
};

#include "MyStack.h"

TEST_CLASS(MyStackTests)
{
public:
	TEST_METHOD(PushPopLastFirst)
	{
		CMyStack<int> s;
		s.push(1); s.push(2); s.push(3);
		Assert::AreEqual(3, s.size());
		Assert::AreEqual(3, s.pop());
		Assert::AreEqual(2, s.pop());
		Assert::AreEqual(1, s.size());
		s.clear();
		Assert::AreEqual(0, s.size());
	}

	TEST_METHOD(IndexFromTheBottom)
	{
		CMyStack<int> s;
		s.push(10); s.push(20);
		Assert::AreEqual(10, s[0]);
		Assert::AreEqual(20, s[1]);
		const CMyStack<int>& c = s;
		Assert::AreEqual(20, c[1]);
	}
};

#include "T_SingleMap.h"

struct CTestMapObj
{
	CTestMapObj(OBJID id) : m_id(id), m_nReleased(0)	{}
	virtual void	ReleaseByOwner()		{ m_nReleased++; }
	virtual OBJID	GetID()					{ return m_id; }
	OBJID	m_id;
	int		m_nReleased;
};

static int	s_nDupCalls = 0;
static void	TestDupFunc(CTestMapObj*, CTestMapObj*)		{ s_nDupCalls++; }

TEST_CLASS(SingleMapTests)
{
public:
	TEST_METHOD(AddAndFind)
	{
		CTestMapObj a(1), b(2);
		s_nDupCalls = 0;
		ISingleMap<CTestMapObj>* pMap = CSingleMap<CTestMapObj>::CreateNew(true);
		pMap->SetDupFunc(TestDupFunc);
		Assert::IsTrue(pMap->AddObj(&a));
		Assert::IsTrue(pMap->AddObj(&b));
		Assert::AreEqual(2, pMap->GetAmount());
		Assert::IsTrue(pMap->GetObj(2) == &b);
		Assert::IsNull(pMap->GetObj(3));
		Assert::AreEqual(0, s_nDupCalls);
		pMap->Release();
	}

	TEST_METHOD(DelObjReleasesWhenOwner)
	{
		CTestMapObj a(1), b(2);
		ISingleMap<CTestMapObj>* pOwner = CSingleMap<CTestMapObj>::CreateNew(true);
		pOwner->AddObj(&a);
		Assert::IsTrue(pOwner->DelObj(1));
		Assert::AreEqual(1, a.m_nReleased);
		Assert::IsFalse(pOwner->DelObj(1));
		pOwner->Release();
		ISingleMap<CTestMapObj>* pView = CSingleMap<CTestMapObj>::CreateNew(false);
		pView->AddObj(&b);
		Assert::IsTrue(pView->DelObj(2));
		Assert::IsFalse(pView->DelObj(2));
		Assert::AreEqual(0, b.m_nReleased);
		pView->Release();
	}

	TEST_METHOD(ClearReleasesEveryObject)
	{
		CTestMapObj a(1), b(2);
		ISingleMap<CTestMapObj>* pMap = CSingleMap<CTestMapObj>::CreateNew(true);
		pMap->AddObj(&a); pMap->AddObj(&b);
		pMap->Clear();
		Assert::AreEqual(0, pMap->GetAmount());
		Assert::AreEqual(1, a.m_nReleased);
		pMap->AddObj(&a);
		pMap->Release();
		Assert::AreEqual(2, a.m_nReleased);
		Assert::AreEqual(1, b.m_nReleased);
	}

	TEST_METHOD(NextAndDelObjByIterator)
	{
		CTestMapObj a(1), b(2), c(3);
		CSingleMap<CTestMapObj>* pMap = CSingleMap<CTestMapObj>::CreateNew(true);
		pMap->AddObj(&a); pMap->AddObj(&b); pMap->AddObj(&c);
		CSingleMap<CTestMapObj>::Iterator it = pMap->NewEnum();
		int nSeen = 0;
		while(it.Next())
		{
			nSeen++;
			if(((CTestMapObj*)it)->GetID() == 2)
				Assert::IsTrue(pMap->DelObj(it));
		}
		Assert::AreEqual(3, nSeen);
		Assert::AreEqual(1, b.m_nReleased);
		Assert::AreEqual(2, pMap->GetAmount());
		Assert::IsNull(pMap->GetObj(2));
		pMap->Release();
	}
};

#include "GameObjOrderSet.h"

TEST_CLASS(GameObjOrderSetTests)
{
public:
	TEST_METHOD(AddKeepsIdOrder)
	{
		CTestSetObj a(5), b(2), c(9), d(7);
		IGameObjSet<CTestSetObj>* pSet = CGameObjOrderSet<CTestSetObj>::CreateNew(true);
		pSet->AddObj(&a); pSet->AddObj(&b); pSet->AddObj(&c); pSet->AddObj(&d);
		Assert::AreEqual(4, pSet->GetAmount());
		Assert::IsTrue(pSet->GetObjByIndex(0) == &b);
		Assert::IsTrue(pSet->GetObjByIndex(1) == &a);
		Assert::IsTrue(pSet->GetObjByIndex(2) == &d);
		Assert::IsTrue(pSet->GetObjByIndex(3) == &c);
		pSet->Release();
	}

	TEST_METHOD(FindDeleteAndPop)
	{
		CTestSetObj a(5), b(2), c(9);
		IGameObjSet<CTestSetObj>* pSet = CGameObjOrderSet<CTestSetObj>::CreateNew(true);
		pSet->AddObj(&a); pSet->AddObj(&b); pSet->AddObj(&c);
		Assert::IsTrue(pSet->GetObj(9) == &c);
		Assert::IsNull(pSet->GetObj(4));
		Assert::IsTrue(pSet->DelObj(5));
		Assert::AreEqual(1, a.m_nReleased);
		Assert::IsFalse(pSet->DelObj(5));
		Assert::IsTrue(pSet->PopObj(2) == &b);
		Assert::AreEqual(0, b.m_nReleased);
		Assert::AreEqual(1, pSet->GetAmount());
		pSet->Release();
		Assert::AreEqual(1, c.m_nReleased);
	}
};

#include "VarType.h"

TEST_CLASS(VarTypeTests)
{
public:
	TEST_METHOD(IntAndString)
	{
		VarType n(42), s("abc");
		Assert::IsTrue(n.IsIntType());
		Assert::IsTrue(s.IsStringType());
		Assert::AreEqual(42, (int)n);
		Assert::AreEqual("abc", (const char*)(const String&)s);
		Assert::IsFalse(VarType().IsValid());
	}

	TEST_METHOD(EqualityByTypeAndValue)
	{
		Assert::IsTrue(VarType(3) == VarType(3));
		Assert::IsFalse(VarType(3) == VarType(4));
		Assert::IsTrue(VarType("x") == VarType("x"));
		Assert::IsFalse(VarType("x") == VarType(1));
		Assert::IsFalse(VarType() == VarType());
	}

	TEST_METHOD(AssignAndCopy)
	{
		VarType a("abc"), b(7);
		VarType c(a);
		Assert::IsTrue(c == a);
		b = a;
		Assert::IsTrue(b.IsStringType());
		Assert::IsTrue(b == a);
		b = VarType(9);
		Assert::IsTrue(b.IsIntType());
		Assert::AreEqual(9, (int)b);
	}
};

#include "MemBucket.h"

TEST_CLASS(MemBucketTests)
{
public:
	TEST_METHOD(AllocCutsFromTheBlock)
	{
		MEM_BUCKET* pBucket = MemBucketOpen();
		Assert::IsNotNull(pBucket);
		int* p1 = (int*)B_Alloc(pBucket, 10);
		int* p2 = (int*)B_Alloc(pBucket, 4);
		Assert::AreEqual(20, p1[-2]);
		Assert::AreEqual(12, p2[-2]);
		Assert::IsTrue((char*)p2 == (char*)p1 + 20);
		Assert::AreEqual(32, pBucket->pCur->nUsed);
		MemBucketClose(pBucket);
		free(pBucket);
	}

	TEST_METHOD(FreedChunkIsReused)
	{
		MEM_BUCKET* pBucket = MemBucketOpen();
		void* p1 = B_Alloc(pBucket, 10);
		void* p2 = B_Alloc(pBucket, 12);
		B_Free(pBucket, p1);
		B_Free(pBucket, p2);
		Assert::IsTrue(B_Alloc(pBucket, 9) == p2);
		Assert::IsTrue(B_Alloc(pBucket, 12) == p1);
		Assert::IsTrue(B_Alloc(pBucket, 12) != p2);
		MemBucketClose(pBucket);
		free(pBucket);
	}

	TEST_METHOD(LargeGoesToMalloc)
	{
		MEM_BUCKET* pBucket = MemBucketOpen();
		int* p = (int*)B_Alloc(pBucket, 0x2000);
		Assert::AreEqual(0x2008, p[-2]);
		Assert::AreEqual(0, pBucket->pCur->nUsed);
		B_Free(pBucket, p);
		MemBucketClose(pBucket);
		free(pBucket);
	}
};

TEST_CLASS(Vc6AtoxTests)
{
public:
	TEST_METHOD(SkipsLeadingSpace)
	{
		Assert::AreEqual(42, atoi(" \t\n\v\f\r42"));
		Assert::AreEqual(0, atoi("\xA1" "42"));
	}

	TEST_METHOD(TakesOneSign)
	{
		Assert::AreEqual(7, atoi("+7"));
		Assert::AreEqual(-7, atoi("-7"));
		Assert::AreEqual(0, atoi("--7"));
		Assert::AreEqual(0, atoi("- 7"));
	}

	TEST_METHOD(StopsAtTheFirstNonDigit)
	{
		Assert::AreEqual(12, atoi("12abc"));
		Assert::AreEqual(0, atoi(""));
		Assert::AreEqual(0, atoi("x1"));
		Assert::AreEqual(3, atoi("3.9"));
	}

	TEST_METHOD(WrapsPastTheRange)
	{
		Assert::AreEqual(-1, atoi("4294967295"));
		Assert::AreEqual((int)0x80000000, atoi("2147483648"));
		Assert::AreEqual(1, atoi("4294967297"));
		Assert::AreEqual((int)0x80000000, atoi("-2147483648"));
		Assert::AreEqual(0xFFFFFFFFu, (unsigned int)atol("4294967295"));
	}

	TEST_METHOD(AtoiIsAtol)
	{
		Assert::AreEqual((long)atoi("123456"), atol("123456"));
		Assert::AreEqual((long)atoi("99999999999"), atol("99999999999"));
	}

	TEST_METHOD(Atoi64WrapsIn64Bits)
	{
		Assert::IsTrue(_atoi64("  -9000000000x") == -9000000000LL);
		Assert::IsTrue(_atoi64("18446744073709551615") == -1LL);
		Assert::IsTrue(_atoi64("9223372036854775808") == (__int64)0x8000000000000000ULL);
	}
};

#include "T_SingleMap2.h"

struct CTestMap2Rs : public IRecordset
{
	CTestMap2Rs(UINT nRows) : m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual	void	Release()			{ m_nReleased++; }
	virtual UINT	RecordCount()		{ return m_nRows; }
	virtual bool	MoveNext()			{ m_nRow++; return m_nRow < m_nRows; }
	UINT	m_nRows;
	UINT	m_nRow;
	int		m_nReleased;
};

struct CTestMap2Db : public IDatabase
{
	CTestMap2Db(IRecordset* pRes) : m_pRes(pRes), m_bNoEmpty(false), m_nCalls(0)	{}
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ m_nCalls++; m_bNoEmpty = bNoEmpty; return m_pRes; }
	IRecordset*	m_pRes;
	bool		m_bNoEmpty;
	int			m_nCalls;
};

static int	s_nMap2FailAt = -1;
static int	s_nMap2Released = 0;
struct CTestMap2Row
{
	static CTestMap2Row*	CreateNew()		{ return new CTestMap2Row; }
	bool	Create(IRecordset* pRes)
	{
		UINT nRow = ((CTestMap2Rs*)pRes)->m_nRow;
		if((int)nRow == s_nMap2FailAt)
			return false;
		m_id = 100 + nRow;
		return true;
	}
	OBJID	GetID()					{ return m_id; }
	void	ReleaseByOwner()		{ s_nMap2Released++; delete this; }
	OBJID	m_id;
};

static int	CountMap2(ISingleMap2<CTestMap2Row>* pMap)
{
	int n = 0;
	for(ISingleMap2<CTestMap2Row>::Iter i = pMap->Begin(); i != pMap->End(); i++)
		n++;
	return n;
}

TEST_CLASS(SingleMap2Tests)
{
public:
	TEST_METHOD(CreateLoadsEveryRow)
	{
		CTestMap2Rs rs(3);
		CTestMap2Db db(&rs);
		s_nMap2FailAt = -1; s_nMap2Released = 0;
		ISingleMap2<CTestMap2Row>* pMap = CSingleMap2<CTestMap2Row>::CreateNew(true);
		Assert::IsTrue(pMap->Create("SELECT * FROM cq_test", &db));
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, rs.m_nReleased);
		Assert::AreEqual(3, CountMap2(pMap));
		Assert::IsTrue(pMap->GetObj(102)->GetID() == 102);
		Assert::IsNull(pMap->GetObj(103));
		pMap->Release();
		Assert::AreEqual(3, s_nMap2Released);
	}

	TEST_METHOD(AnEmptyTableLoadsNothing)
	{
		CTestMap2Db db(NULL);
		ISingleMap2<CTestMap2Row>* pMap = CSingleMap2<CTestMap2Row>::CreateNew(true);
		Assert::IsTrue(pMap->Create("SELECT * FROM cq_test", &db));
		Assert::AreEqual(1, db.m_nCalls);
		Assert::AreEqual(0, CountMap2(pMap));
		pMap->Release();
	}

	TEST_METHOD(ARowThatFailsStopsTheLoad)
	{
		CTestMap2Rs rs(3);
		CTestMap2Db db(&rs);
		s_nMap2FailAt = 1; s_nMap2Released = 0;
		ISingleMap2<CTestMap2Row>* pMap = CSingleMap2<CTestMap2Row>::CreateNew(true);
		Assert::IsFalse(pMap->Create("SELECT * FROM cq_test", &db));
		Assert::AreEqual(1, rs.m_nReleased);
		Assert::AreEqual(1, s_nMap2Released);
		Assert::AreEqual(1, CountMap2(pMap));
		Assert::IsNotNull(pMap->GetObj(100));
		pMap->Release();
		Assert::AreEqual(2, s_nMap2Released);
		s_nMap2FailAt = -1;
	}

	TEST_METHOD(AddDelGet)
	{
		s_nMap2Released = 0;
		ISingleMap2<CTestMap2Row>* pOwner = CSingleMap2<CTestMap2Row>::CreateNew(true);
		CTestMap2Row* pRow = CTestMap2Row::CreateNew();
		pRow->m_id = 7;
		Assert::IsTrue(pOwner->AddObj(pRow));
		Assert::IsTrue(pOwner->GetObj(7) == pRow);
		Assert::IsTrue(pOwner->DelObj(7));
		Assert::AreEqual(1, s_nMap2Released);
		Assert::IsFalse(pOwner->DelObj(7));
		pOwner->Release();

		CTestMap2Row row;
		row.m_id = 8;
		ISingleMap2<CTestMap2Row>* pView = CSingleMap2<CTestMap2Row>::CreateNew(false);
		Assert::IsTrue(pView->AddObj(&row));
		Assert::IsTrue(pView->DelObj(8));
		Assert::IsFalse(pView->DelObj(8));
		Assert::IsTrue(pView->AddObj(&row));
		pView->Release();
		Assert::AreEqual(1, s_nMap2Released);
	}
};

#include "T_SingleObjSet2.h"

TEST_CLASS(SingleObjSet2Tests)
{
public:
	TEST_METHOD(CreateLoadsEveryRowInOrder)
	{
		CTestMap2Rs rs(3);
		CTestMap2Db db(&rs);
		s_nMap2FailAt = -1; s_nMap2Released = 0;
		ISingleObjSet2<CTestMap2Row>* pSet = CSingleObjSet2<CTestMap2Row>::CreateNew(true);
		Assert::IsTrue(pSet->Create("SELECT * FROM cq_test", &db));
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, rs.m_nReleased);
		Assert::AreEqual(3, pSet->GetAmount());
		Assert::IsTrue(pSet->GetObjByIndex(0)->GetID() == 100);
		Assert::IsTrue(pSet->GetObjByIndex(2)->GetID() == 102);
		Assert::IsTrue(pSet->GetObj(101) == pSet->GetObjByIndex(1));
		pSet->Release();
		Assert::AreEqual(3, s_nMap2Released);
	}

	TEST_METHOD(CreateFromARecordset)
	{
		CTestMap2Rs rs(2);
		s_nMap2FailAt = -1; s_nMap2Released = 0;
		ISingleObjSet2<CTestMap2Row>* pSet = CSingleObjSet2<CTestMap2Row>::CreateNew(true);
		Assert::IsTrue(pSet->Create(&rs));
		Assert::AreEqual(0, rs.m_nReleased);
		Assert::AreEqual(2, pSet->GetAmount());
		Assert::IsTrue(pSet->Create((IRecordset*)NULL));
		Assert::AreEqual(2, pSet->GetAmount());
		pSet->Release();
		Assert::AreEqual(2, s_nMap2Released);
	}

	TEST_METHOD(ARowThatFailsStopsTheLoad)
	{
		CTestMap2Rs rs(3);
		CTestMap2Db db(&rs);
		s_nMap2FailAt = 1; s_nMap2Released = 0;
		ISingleObjSet2<CTestMap2Row>* pSet = CSingleObjSet2<CTestMap2Row>::CreateNew(true);
		Assert::IsFalse(pSet->Create("SELECT * FROM cq_test", &db));
		Assert::AreEqual(1, rs.m_nReleased);
		Assert::AreEqual(1, s_nMap2Released);
		Assert::AreEqual(1, pSet->GetAmount());
		pSet->Release();
		Assert::AreEqual(2, s_nMap2Released);
		CTestMap2Rs rs2(3);
		s_nMap2FailAt = 2; s_nMap2Released = 0;
		ISingleObjSet2<CTestMap2Row>* pSet2 = CSingleObjSet2<CTestMap2Row>::CreateNew(true);
		Assert::IsFalse(pSet2->Create(&rs2));
		Assert::AreEqual(0, rs2.m_nReleased);
		Assert::AreEqual(1, s_nMap2Released);
		Assert::AreEqual(2, pSet2->GetAmount());
		pSet2->Release();
		s_nMap2FailAt = -1;
	}

	TEST_METHOD(DelObjAndPopObj)
	{
		s_nMap2Released = 0;
		ISingleObjSet2<CTestMap2Row>* pSet = CSingleObjSet2<CTestMap2Row>::CreateNew(true);
		CTestMap2Row* pA = CTestMap2Row::CreateNew();	pA->m_id = 5;
		CTestMap2Row* pB = CTestMap2Row::CreateNew();	pB->m_id = 6;
		Assert::IsTrue(pSet->AddObj(pA));
		Assert::IsTrue(pSet->AddObj(pB));
		Assert::IsTrue(pSet->DelObj(5));
		Assert::AreEqual(1, s_nMap2Released);
		Assert::IsFalse(pSet->DelObj(5));
		Assert::IsTrue(pSet->PopObj(6) == pB);
		Assert::AreEqual(0, pSet->GetAmount());
		Assert::AreEqual(1, s_nMap2Released);
		Assert::IsNull(pSet->PopObj(6));
		pSet->Release();
		delete pB;
	}
};

#include "FileStream.h"

TEST_CLASS(FileStreamTests)
{
public:
	TEST_METHOD(OpensAFileAndReadsIt)
	{
		char szPath[MAX_PATH];
		TestFixturePath(szPath, "stream.bin");
		FILE_STREAM* fp = FileStreamFromFile(szPath, "rb");
		Assert::IsNotNull(fp);
		Assert::AreEqual(1, fp->autoclose);
		char buf[8] = { 0 };
		Assert::AreEqual(3, fp->read(fp, buf, 2, 3));
		Assert::AreEqual(0, strncmp(buf, "ABCDEF", 6));
		Assert::AreEqual(0, fp->close(fp));
	}

	TEST_METHOD(AMissingFileGivesNull)
	{
		char szPath[MAX_PATH];
		TestFixturePath(szPath, "no such file.bin");
		Assert::IsNull(FileStreamFromFile(szPath, "rb"));
	}

	TEST_METHOD(ReadPastTheEndStops)
	{
		char szPath[MAX_PATH];
		TestFixturePath(szPath, "stream.bin");
		FILE_STREAM* fp = FileStreamFromFile(szPath, "rb");
		char buf[16];
		Assert::AreEqual(2, fp->read(fp, buf, 3, 5));
		Assert::AreEqual(0, fp->read(fp, buf, 1, 4));
		fp->close(fp);
	}

	TEST_METHOD(WriteAppends)
	{
		char szPath[MAX_PATH];
		TestOutPath(szPath, "stream_append.bin");
		::DeleteFileA(szPath);
		for(int i = 0; i < 2; i++)
		{
			FILE_STREAM* fp = FileStreamFromFile(szPath, "a");
			Assert::IsNotNull(fp);
			int n = 0x41424344 + i;
			Assert::AreEqual(1, fp->write(fp, &n, 4, 1));
			Assert::AreEqual(0, fp->close(fp));
		}
		FILE* f = fopen(szPath, "rb");
		int nRead[3] = { 0 };
		Assert::AreEqual((size_t)2, fread(nRead, 4, 3, f));
		fclose(f);
		Assert::AreEqual(0x41424344, nRead[0]);
		Assert::AreEqual(0x41424345, nRead[1]);
		::DeleteFileA(szPath);
	}

	TEST_METHOD(CloseAnswersZero)
	{
		char szPath[MAX_PATH];
		TestFixturePath(szPath, "stream.bin");
		FILE* f = fopen(szPath, "rb");
		FILE_STREAM* fp = FileStreamFromFP(f, 0);
		Assert::AreEqual(0, fp->close(fp));
		Assert::AreEqual('A', (char)fgetc(f));
		fclose(f);
		FILE_STREAM* pNull = FileStreamFromFP(NULL, 0);
		Assert::AreEqual(0, pNull->close(NULL));
		pNull->close(pNull);
	}

	TEST_METHOD(SeekAnswersThePosition)
	{
		char szPath[MAX_PATH];
		TestFixturePath(szPath, "stream.bin");
		FILE_STREAM* fp = FileStreamFromFile(szPath, "rb");
		Assert::AreEqual(5, fp->seek(fp, 5, SEEK_SET));
		Assert::AreEqual(8, fp->seek(fp, 0, SEEK_END));
		Assert::AreEqual(-1, fp->seek(fp, -20, SEEK_SET));
		char c = 0;
		fp->seek(fp, 2, SEEK_SET);
		fp->read(fp, &c, 1, 1);
		Assert::AreEqual('C', c);
		fp->close(fp);
	}
};

#include "Digest.h"

static void	Md5Hex(const char* pszText, char* szHex)
{
	unsigned char digest[16];
	Md5String(pszText, digest, 16);
	for(int i = 0; i < 16; i++)
		sprintf(szHex + i*2, "%02x", digest[i]);
}

TEST_CLASS(DigestTests)
{
public:
	TEST_METHOD(Md5OfTexts)
	{
		char szHex[33];
		Md5Hex("", szHex);
		Assert::AreEqual("d41d8cd98f00b204e9800998ecf8427e", szHex);
		Md5Hex("abc", szHex);
		Assert::AreEqual("900150983cd24fb0d6963f7d28e17f72", szHex);
		Md5Hex("message digest", szHex);
		Assert::AreEqual("f96b697d7cb7938d525a2f31aaf161d0", szHex);
		Md5Hex("12345678901234567890123456789012345678901234567890123456789012345678901234567890", szHex);
		Assert::AreEqual("57edf4a22be3c955ac49da2e2107b67a", szHex);
	}

	TEST_METHOD(Md5CopiesTheSizeAsked)
	{
		unsigned char out[16];
		memset(out, 0xEE, sizeof(out));
		Md5String("abc", out, 4);
		Assert::AreEqual(0x90, (int)out[0]);
		Assert::AreEqual(0x98, (int)out[3]);
		Assert::AreEqual(0xEE, (int)out[4]);
	}

	TEST_METHOD(TheBlockIsTea)
	{
		unsigned char key[16] = { 0 }, blk[8] = { 0 };
		EncryptBlocks(key, blk, 1);
		const unsigned char exp[8] = { 0x0A, 0x3A, 0xEA, 0x41, 0x40, 0xA9, 0xBA, 0x94 };
		Assert::AreEqual(0, memcmp(exp, blk, 8));
		DecryptBlocks(key, blk, 1);
		Assert::AreEqual(0, memcmp(key, blk, 8));
	}

	TEST_METHOD(ABlockByHand)
	{
		const unsigned char key[16] = { 0xB0, 0xB5, 0x7B, 0xE3, 0x37, 0x2D, 0x55, 0xF9, 0xB2, 0x66, 0xB1, 0xA4, 0x9A, 0xFF, 0x17, 0x5C };
		unsigned char blk[8];
		memcpy(blk, "maiki-01", 8);
		EncryptBlocks(key, blk, 1);
		const unsigned char exp[8] = { 0xCC, 0x49, 0xED, 0x38, 0xBC, 0xF8, 0x92, 0x1A };
		Assert::AreEqual(0, memcmp(exp, blk, 8));
		DecryptBlocks(key, blk, 1);
		Assert::AreEqual(0, memcmp("maiki-01", blk, 8));
	}

	TEST_METHOD(SeventyTwoBytesRoundTrip)
	{
		const unsigned char key[16] = { 0xB0, 0xB5, 0x7B, 0xE3, 0x37, 0x2D, 0x55, 0xF9, 0xB2, 0x66, 0xB1, 0xA4, 0x9A, 0xFF, 0x17, 0x5C };
		unsigned char org[72], buf[72];
		for(int i = 0; i < 72; i++)
			org[i] = (unsigned char)(i*37 + 11);
		memcpy(buf, org, sizeof(buf));
		EncryptBlocks(key, buf, 9);
		for(int b = 0; b < 9; b++)
			Assert::AreNotEqual(0, memcmp(org + 8*b, buf + 8*b, 8));
		DecryptBlocks(key, buf, 9);
		Assert::AreEqual(0, memcmp(org, buf, sizeof(buf)));
		EncryptBlocks(key, buf, 0);
		DecryptBlocks(key, buf, -1);
		Assert::AreEqual(0, memcmp(org, buf, sizeof(buf)));
	}
};
#include "AuthCoder.h"

static void	WriteVerifyDat(int nRecords)
{
	FILE* fp = fopen("verify.dat", "wb");
	for(int i = 0; i < nRecords; i++)
	{
		DWORD rec[5] = { 1000110 + i, 100 + i, 200 + i, 300 + i, 1 };
		fwrite(rec, 4, 5, fp);
	}
	fclose(fp);
}

TEST_CLASS(AuthCoderTests)
{
public:
	TEST_METHOD(LoadsAndAnswers)
	{
		CTestInOut out;
		WriteVerifyDat(3);
		CAuthCoder coder;
		Assert::IsTrue(coder.Init());
		::DeleteFileA("verify.dat");
		Assert::AreEqual((DWORD)101, coder.GetCode(1000111, 1000001));
		Assert::AreEqual((DWORD)201, coder.GetCode(1000111, 1000002));
		Assert::AreEqual((DWORD)302, coder.GetCode(1000112, 1000000));
		Assert::AreEqual((DWORD)201, coder.GetCode(1000111, 0));
		Assert::AreEqual((DWORD)0, coder.GetCode(999, 3));
	}

	TEST_METHOD(AsksAKeyOfTheFile)
	{
		CTestInOut out;
		WriteVerifyDat(5);
		CAuthCoder coder;
		Assert::IsTrue(coder.Init());
		::DeleteFileA("verify.dat");
		srand(7);
		int nExpect = rand() % 5;
		srand(7);
		Assert::AreEqual((DWORD)(1000110 + nExpect), coder.GetRandKey());
		CAuthCoder empty;
		Assert::AreEqual((DWORD)0, empty.GetRandKey());
	}

	TEST_METHOD(NoFileFails)
	{
		CTestInOut out;
		::DeleteFileA("verify.dat");
		CAuthCoder coder;
		Assert::IsFalse(coder.Init());
	}
};
#include "LinkCipher.h"

class CLinkCipherPeek : public CLinkCipher
{
public:
	const unsigned char*	Code(int n) const	{ return n == 1 ? m_bufCode1 : n == 2 ? m_bufCode2 : n == 3 ? m_bufCode3 : m_bufCode4; }
	const unsigned char*	Key() const			{ return m_key; }
	DWORD	Key1() const		{ return m_dwKey1; }
	DWORD	Key2() const		{ return m_dwKey2; }
	long	Ref() const			{ return m_nRef; }
	int		Counters() const	{ return m_nEncryptPos1 | m_nEncryptPos2 << 8 | m_nDecryptPos1 << 16 | m_nDecryptPos2 << 24; }
	void	SetCounters()		{ m_nEncryptPos1 = 1; m_nEncryptPos2 = 2; m_nDecryptPos1 = 3; m_nDecryptPos2 = 4; }
	void	SetPositions(int nEncrypt, int nDecrypt)	{ m_nEncryptPos1 = (unsigned char)nEncrypt; m_nEncryptPos2 = (unsigned char)(nEncrypt >> 8); m_nDecryptPos1 = (unsigned char)nDecrypt; m_nDecryptPos2 = (unsigned char)(nDecrypt >> 8); }
};

static CLinkCipherPeek*	NpcCipher()
{
	return static_cast<CLinkCipherPeek*>(CLinkCipher::CreateNew(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E));
}

TEST_CLASS(LinkCipherTests)
{
public:
	TEST_METHOD(BuildsTheTables)
	{
		CLinkCipherPeek* p = NpcCipher();
		const unsigned char key[8] = { 0x2A, 0x9A, 0xCD, 0x37, 0x63, 0x7E, 0x2F, 0x30 };
		Assert::AreEqual(0, memcmp(key, p->Key(), 8));
		Assert::AreEqual((DWORD)0x37CD9A2A, p->Key1());
		Assert::AreEqual((DWORD)0x37CD9A2A, p->Key2());
		Assert::AreEqual(1L, p->Ref());
		Assert::AreEqual(0, p->Counters());
		Assert::AreEqual((int)0x9A, (int)p->Code(1)[0]);
		Assert::AreEqual((int)0x71, (int)p->Code(1)[1]);
		Assert::AreEqual((int)0x7E, (int)p->Code(2)[0]);
		for(int t = 0; t < 2; t++)
		{
			unsigned int a = key[4*t], b = key[4*t+2], c = key[4*t+3];
			for(int i = 0; i < 255; i++)
			{
				unsigned int n = p->Code(t + 1)[i];
				Assert::AreEqual((int)((a*n*n + b*n + c) & 0xFF), (int)p->Code(t + 1)[i+1]);
			}
		}
		for(int i = 0; i < 256; i++)
		{
			Assert::AreEqual((int)(p->Code(1)[i] ^ p->Code(2)[i]), (int)p->Code(3)[i]);
			Assert::AreEqual((int)(p->Code(1)[i] & p->Code(2)[i]), (int)p->Code(4)[i]);
		}
		p->Release();
	}

	TEST_METHOD(TheTwoEndsAgree)
	{
		CLinkCipherPeek* n = NpcCipher();
		CLinkCipherPeek* m = static_cast<CLinkCipherPeek*>(CLinkCipher::CreateNew(0x896035F4, 0x8E82D1BD));
		Assert::AreEqual(0, memcmp(n->Key(), m->Key(), 8));
		for(int t = 1; t <= 4; t++)
			Assert::AreEqual(0, memcmp(n->Code(t), m->Code(t), 256));
		Assert::AreEqual((DWORD)0x896035F4, m->Key1());
		Assert::AreEqual((DWORD)0x8E82D1BD, m->Key2());
		Assert::AreEqual(1L, m->Ref());
		n->Release();
		m->Release();
	}

	TEST_METHOD(EncryptByHand)
	{
		CLinkCipherPeek* a = static_cast<CLinkCipherPeek*>(CLinkCipher::CreateNew(0xEA, 0xFD, 0x59, 0x07, 0x35, 0x0C, 0x0D, 0xC1));
		CLinkCipherPeek* n = NpcCipher();
		unsigned char ba[16], bn[16];
		for(int i = 0; i < 16; i++)
			ba[i] = bn[i] = (unsigned char)i;
		a->Encrypt(ba, sizeof(ba));
		n->Encrypt(bn, sizeof(bn));
		const unsigned char expA[16] = { 0xD0, 0xF0, 0x3B, 0xDF, 0x1D, 0xBF, 0xFE, 0x97, 0xD1, 0x7F, 0xB3, 0x57, 0x9D, 0x37, 0x7F, 0x1F };
		const unsigned char expN[16] = { 0xA1, 0xB7, 0xC9, 0x9F, 0x61, 0x77, 0x0A, 0xDF, 0x22, 0x37, 0x4A, 0x13, 0xE0, 0xFB, 0x89, 0x50 };
		Assert::AreEqual(0, memcmp(expA, ba, 16));
		Assert::AreEqual(0, memcmp(expN, bn, 16));
		Assert::AreEqual(16, a->Counters());
		a->Release();
		n->Release();
	}

	TEST_METHOD(TheCounterCarries)
	{
		CLinkCipherPeek* p = NpcCipher();
		p->SetPositions(0x00FF, 0);
		unsigned char buf[2] = { 0, 0 };
		p->Encrypt(buf, 2);
		Assert::AreEqual(0x83, (int)buf[0]);
		Assert::AreEqual(0x0F, (int)buf[1]);
		Assert::AreEqual(0x0101, p->Counters());
		p->SetPositions(0xFFFF, 0);
		p->Encrypt(buf, 1);
		Assert::AreEqual(0, p->Counters());
		p->Release();
	}

	TEST_METHOD(TheTwoEndsAgreeOnAMessage)
	{
		CLinkCipherPeek* n = NpcCipher();
		CLinkCipherPeek* m = static_cast<CLinkCipherPeek*>(CLinkCipher::CreateNew(0x896035F4, 0x8E82D1BD));
		static unsigned char org[70000], buf[70000];
		for(int i = 0; i < 70000; i++)
			org[i] = buf[i] = (unsigned char)(i*7 + (i >> 8));
		for(int i = 0, k = 1; i < 70000; i += k, k = k % 997 + 13)
			n->Encrypt(buf + i, min(k, 70000 - i));
		Assert::AreNotEqual(0, memcmp(org, buf, sizeof(buf)));
		for(int i = 0, k = 5; i < 70000; i += k, k = k % 1499 + 7)
			m->Decrypt(buf + i, min(k, 70000 - i));
		Assert::AreEqual(0, memcmp(org, buf, sizeof(buf)));
		Assert::AreEqual((70000 & 0xFFFF) << 16, m->Counters());
		CLinkCipherPeek* q = NpcCipher();
		unsigned char e1[4] = { 1, 2, 3, 4 }, e2[4] = { 1, 2, 3, 4 };
		n->Reset();
		n->Encrypt(e1, 4);
		q->Encrypt2(e2, 4);
		q->Empty5(5);
		Assert::AreEqual(0, memcmp(e1, e2, 4));
		n->Release();
		m->Release();
		q->Release();
	}

	TEST_METHOD(ChangeCodeSquaresTheHalves)
	{
		CLinkCipherPeek* p = NpcCipher();
		CLinkCipherPeek* q = NpcCipher();
		p->SetCounters();
		const DWORD dwKey = 0x1234ABCD;
		p->ChangeCode(dwKey);
		const DWORD lo = 0xABCD * 0xABCD, hi = 0x1234 * 0x1234;
		for(int i = 0; i < 256; i += 4)
		{
			DWORD c1 = *(const DWORD*)&q->Code(1)[i] ^ lo, c2 = *(const DWORD*)&q->Code(2)[i] ^ hi;
			Assert::AreEqual(c1, *(const DWORD*)&p->Code(1)[i]);
			Assert::AreEqual(c2, *(const DWORD*)&p->Code(2)[i]);
			Assert::AreEqual(c1 ^ c2, *(const DWORD*)&p->Code(3)[i]);
			Assert::AreEqual(c1 & c2, *(const DWORD*)&p->Code(4)[i]);
		}
		Assert::AreEqual(0x04030201, p->Counters());
		p->Release();
		q->Release();
	}

	TEST_METHOD(CloneResetRelease)
	{
		CLinkCipherPeek* p = NpcCipher();
		p->ChangeCode(77);
		p->SetCounters();
		CLinkCipherPeek* c = static_cast<CLinkCipherPeek*>(p->Clone());
		Assert::IsTrue(c != p);
		Assert::AreEqual(0, memcmp((char*)p + 4, (char*)c + 4, 0x418));
		c->Reset();
		Assert::AreEqual(0, c->Counters());
		for(int t = 1; t <= 4; t++)
			Assert::AreEqual(0, memcmp(p->Code(t), c->Code(t), 256));
		Assert::AreEqual(0L, c->Release());
		Assert::AreEqual(0L, p->Release());
	}
};

#include "T_StlHashMap.h"

TEST_CLASS(StlHashMapTests)
{
public:
	TEST_METHOD(BucketsThenNewestFirst)
	{
		CStlHashMap<unsigned long, int> map;
		Assert::AreEqual((size_t)193, map.bucket_count());
		map[5] = 1;
		map[198] = 2;
		map[3] = 3;
		CStlHashMap<unsigned long, int>::iterator i = map.begin();
		Assert::AreEqual(3ul, i->first);	++i;
		Assert::AreEqual(198ul, i->first);	++i;
		Assert::AreEqual(5ul, i->first);	++i;
		Assert::IsTrue(i == map.end());
		Assert::AreEqual(2, map[198]);
		Assert::AreEqual((size_t)3, map.size());
	}

	TEST_METHOD(GrowthMovesBucketByBucket)
	{
		CStlHashMap<unsigned long, int> map;
		map[0] = 0;	map[389] = 0;	map[778] = 0;
		for(unsigned long k = 2000; k < 2190; k++)
			map[k] = 0;
		Assert::AreEqual((size_t)193, map.bucket_count());
		map[2190] = 0;
		Assert::AreEqual((size_t)389, map.bucket_count());
		CStlHashMap<unsigned long, int>::iterator i = map.begin();
		Assert::AreEqual(778ul, i->first);	++i;
		Assert::AreEqual(389ul, i->first);	++i;
		Assert::AreEqual(0ul, i->first);
	}

	TEST_METHOD(EraseAndClear)
	{
		CStlHashMap<unsigned long, int> map;
		map[7] = 70;	map[200] = 2000;	map[9] = 90;
		CStlHashMap<unsigned long, int>::iterator i = map.find(7);
		Assert::AreEqual((size_t)1, map.erase(200));
		Assert::AreEqual(70, i->second);
		++i;
		Assert::AreEqual(9ul, i->first);
		Assert::AreEqual((size_t)0, map.erase(200));
		map.erase(map.find(9));
		Assert::AreEqual((size_t)1, map.size());
		for(unsigned long k = 0; k < 300; k++)
			map[k] = 0;
		map.clear();
		Assert::IsTrue(map.begin() == map.end());
		Assert::AreEqual((size_t)389, map.bucket_count());
	}
};

#include "T_StlSort.h"
#include <vector>

struct StlSortElem { int nKey; int nId; };
struct StlSortGreater { bool operator()(const StlSortElem& a, const StlSortElem& b) const { return a.nKey > b.nKey; } };

static std::vector<StlSortElem> MakeStlSortSet(int nAmount, int nKey)
{
	std::vector<StlSortElem> set;
	for(int i = 0; i < nAmount; i++)
	{
		StlSortElem e = { nKey, i };
		set.push_back(e);
	}
	return set;
}

TEST_CLASS(StlSortTests)
{
public:
	TEST_METHOD(SixteenEqualKeepTheirOrder)
	{
		std::vector<StlSortElem> set = MakeStlSortSet(16, 7);
		StlSort(set.begin(), set.end(), StlSortGreater());
		for(int i = 0; i < 16; i++)
			Assert::AreEqual(i, set[i].nId);
	}
	TEST_METHOD(SeventeenEqualComeOutReversed)
	{
		std::vector<StlSortElem> set = MakeStlSortSet(17, 0);
		StlSort(set.begin(), set.end(), StlSortGreater());
		for(int i = 0; i < 17; i++)
			Assert::AreEqual(16 - i, set[i].nId);
	}
	TEST_METHOD(MixedKeysAreOrdered)
	{
		std::vector<StlSortElem> set;
		for(int i = 0; i < 100; i++)
		{
			StlSortElem e = { (i * 37) % 11 - 5, i };
			set.push_back(e);
		}
		StlSort(set.begin(), set.end(), StlSortGreater());
		int nSum = 0;
		for(int i = 0; i < 100; i++)
		{
			if(i > 0)
				Assert::IsTrue(set[i - 1].nKey >= set[i].nKey);
			nSum += set[i].nId;
		}
		Assert::AreEqual(4950, nSum);
	}
	TEST_METHOD(MedianOfThree)
	{
		StlSortElem a = { 1, 0 }, b = { 2, 1 }, c = { 3, 2 }, d = { 2, 3 }, e = { 2, 4 };
		Assert::AreEqual(1, StlMedian(a, b, c, StlSortGreater()).nId);
		Assert::AreEqual(1, StlMedian(c, b, a, StlSortGreater()).nId);
		Assert::AreEqual(3, StlMedian(b, d, e, StlSortGreater()).nId);
		Assert::AreEqual(1, StlMedian(a, b, d, StlSortGreater()).nId);
	}
	TEST_METHOD(HeapFallbackOrder)
	{
		std::vector<StlSortElem> set = MakeStlSortSet(3, 5);
		StlMakeHeap(set.begin(), set.end(), StlSortGreater());
		Assert::AreEqual(2, set[0].nId);
		Assert::AreEqual(1, set[1].nId);
		Assert::AreEqual(0, set[2].nId);
		StlSortHeap(set.begin(), set.end(), StlSortGreater());
		for(int i = 0; i < 3; i++)
			Assert::AreEqual(i, set[i].nId);
		std::vector<StlSortElem> mixed;
		for(int i = 0; i < 20; i++)
		{
			StlSortElem el = { (i * 7) % 5, i };
			mixed.push_back(el);
		}
		StlMakeHeap(mixed.begin(), mixed.end(), StlSortGreater());
		StlSortHeap(mixed.begin(), mixed.end(), StlSortGreater());
		for(int i = 1; i < 20; i++)
			Assert::IsTrue(mixed[i - 1].nKey >= mixed[i].nKey);
	}
	TEST_METHOD(EmptyAndSingle)
	{
		std::vector<StlSortElem> set;
		StlSort(set.begin(), set.end(), StlSortGreater());
		Assert::AreEqual((size_t)0, set.size());
		set = MakeStlSortSet(1, 3);
		StlSort(set.begin(), set.end(), StlSortGreater());
		Assert::AreEqual(0, set[0].nId);
	}
};

#include <crtdbg.h>
TEST_CLASS(Vc6RuntimeTests)
{
public:
	TEST_METHOD(BadArgumentFaultsIntoCatchAll)
	{
		_invalid_parameter_handler pOld = _get_invalid_parameter_handler();
		int nOldMode = _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG);
		MkInstallVc6Runtime();
		bool bCaught = false;
		try
		{
			fclose(NULL);
		}
		catch(...)
		{
			bCaught = true;
		}
		_set_invalid_parameter_handler(pOld);
		_CrtSetReportMode(_CRT_ASSERT, nOldMode);
		_set_printf_count_output(0);
		Assert::IsTrue(bCaught);
		Assert::IsTrue(_get_invalid_parameter_handler() == pOld);
	}
	TEST_METHOD(PercentNStoresTheCount)
	{
		_invalid_parameter_handler pOld = _get_invalid_parameter_handler();
		int nOld = _get_printf_count_output();
		MkInstallVc6Runtime();
		char szBuf[32];
		int nCount = -1;
		sprintf(szBuf, "abc%nde", &nCount);
		_set_printf_count_output(nOld);
		_set_invalid_parameter_handler(pOld);
		Assert::AreEqual(3, nCount);
		Assert::AreEqual("abcde", szBuf);
	}
	TEST_METHOD(InstallSetsBoth)
	{
		_invalid_parameter_handler pOld = _set_invalid_parameter_handler(NULL);
		int nOld = _get_printf_count_output();
		_set_printf_count_output(0);
		MkInstallVc6Runtime();
		bool bHandler = _get_invalid_parameter_handler() == MkVc6InvalidParameter;
		bool bCount = _get_printf_count_output() != 0;
		_set_invalid_parameter_handler(pOld);
		_set_printf_count_output(nOld);
		Assert::IsTrue(bHandler);
		Assert::IsTrue(bCount);
	}
};
