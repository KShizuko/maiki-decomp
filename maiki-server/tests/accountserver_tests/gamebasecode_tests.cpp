#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "mydb.h"
#include "BaseFunc.h"
#include "PrcHeap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct CTestField : public CMyField
	{
		using CMyField::operator =;
		void	SetLong(unsigned long ulType, long lVal)	{ m_ulType = ulType; m_lVal = lVal; m_pMyField = this; }
		void	SetTiny(unsigned char ucVal)				{ m_ulType = FIELD_TYPE_TINY; m_ucVal = ucVal; m_pMyField = this; }
		void	SetDouble(double dVal)						{ m_ulType = FIELD_TYPE_DOUBLE; m_dVal = dVal; m_pMyField = this; }
		void	SetString(char* psz)						{ m_ulType = FIELD_TYPE_STRING; m_szVal = psz; m_pMyField = this; }
		unsigned long	Type() const						{ return m_ulType; }
		long			LongVal() const						{ return m_lVal; }
		unsigned char	TinyVal() const						{ return m_ucVal; }
	};
}

TEST_CLASS(GameBaseCodeBaseFuncTests)
{
public:
	TEST_METHOD(Double2IntRoundsHalfUp)
	{
		Assert::AreEqual(2, Double2Int(1.5));
		Assert::AreEqual(1, Double2Int(1.49));
		Assert::AreEqual(3, Double2Int(3.0));
	}
	TEST_METHOD(RandGetStaysInRange)
	{
		::srand(12345);
		for (int i = 0; i < 1000; i++)
		{
			int n = RandGet(7);
			Assert::IsTrue(n >= 0 && n < 7);
		}
		Assert::AreEqual(0, RandGet(0));
		Assert::AreEqual(0, RandGet(-5));
	}
	TEST_METHOD(StringCheckLeadAndLoneBytes)
	{
		char szAscii[] = "abc123";
		char szLone80[] = "ab\x80" "c";
		char szCutLead[] = "ab\xB0";
		char szPair[] = "\xB0\xA1x";
		Assert::IsTrue(StringCheck(szAscii) != FALSE);
		Assert::IsFalse(StringCheck(szLone80) != FALSE);
		Assert::IsFalse(StringCheck(szCutLead) != FALSE);
		Assert::IsTrue(StringCheck(szPair) != FALSE);
		Assert::IsFalse(StringCheck(NULL) != FALSE);
	}
	TEST_METHOD(NameStrCheckRefusals)
	{
		char szOk[] = "Player1";
		char szSpace[] = "a b";
		char szQuote[] = "a'b";
		char szGm[] = "xGMx";
		char szNone[] = "\xCE\xDE";
		Assert::IsTrue(NameStrCheck(szOk) != FALSE);
		Assert::IsFalse(NameStrCheck(szSpace) != FALSE);
		Assert::IsFalse(NameStrCheck(szQuote) != FALSE);
		Assert::IsFalse(NameStrCheck(szGm) != FALSE);
		Assert::IsFalse(NameStrCheck(szNone) != FALSE);
	}
	TEST_METHOD(SysTimeGetIsHourMinute)
	{
		DWORD dw = SysTimeGet();
		Assert::IsTrue(dw < 2400 && dw % 100 < 60);
	}
};

TEST_CLASS(GameBaseCodePrcHeapTests)
{
public:
	TEST_METHOD(NewIsSafeDelete)
	{
		CPrcHeap heap;
		void* p = heap.New(64);
		Assert::IsNotNull(p);
		Assert::IsTrue(heap.IsSafe(p) != FALSE);
		Assert::IsFalse(heap.IsSafe(NULL) != FALSE);
		heap.Delete(p);
		heap.Delete(NULL);
		Assert::IsTrue(IsValidPtr(NULL) == FALSE);
	}
};

TEST_CLASS(GameBaseCodeMyFieldTests)
{
public:
	TEST_METHOD(ClassHeapCountsAndCloses)
	{
		UINT nBefore = CMyField::s_uNumAllocsInHeap;
		CMyField* p1 = new CMyField;
		CMyField* p2 = new CMyField;
		Assert::AreEqual(nBefore + 2, CMyField::s_uNumAllocsInHeap);
		Assert::IsTrue(CMyField::IsValidPt(p1) != FALSE);
		delete p1;
		delete p2;
		Assert::AreEqual(nBefore, CMyField::s_uNumAllocsInHeap);
		if (nBefore == 0)
			Assert::IsTrue(CMyField::s_hHeap == NULL);
	}
	TEST_METHOD(ConversionsOnTheirTypes)
	{
		CTestField f;
		f.SetLong(FIELD_TYPE_LONG, -7);
		Assert::AreEqual(-7, (int)f);
		Assert::AreEqual(-7L, (long)f);
		Assert::AreEqual((unsigned long)-7L, (unsigned long)f);
		f.SetLong(FIELD_TYPE_FLOAT, 1);
		Assert::AreEqual(-1, (int)f);
		f.SetTiny(200);
		Assert::AreEqual((int)200, (int)(unsigned char)f);
		char sz[] = "abc";
		f.SetString(sz);
		Assert::AreEqual("abc", (char*)f);
	}
	TEST_METHOD(AssignmentsWriteTheirType)
	{
		CTestField f;
		f.SetLong(FIELD_TYPE_LONG, 0);
		f = (long)123;
		Assert::AreEqual(123L, f.LongVal());
		f = (unsigned long)456;
		Assert::AreEqual(456L, f.LongVal());
		f.SetTiny(0);
		f = (unsigned char)9;
		Assert::AreEqual((unsigned char)9, f.TinyVal());
		f.SetLong(FIELD_TYPE_FLOAT, 77);
		f = (long)5;
		Assert::AreEqual(77L, f.LongVal());
	}
	TEST_METHOD(CopyToBounds)
	{
		CTestField f;
		char szVal[] = "abcdefgh";
		f.SetString(szVal);
		char szOut[5];
		f.CopyTo(szOut, sizeof(szOut));
		Assert::AreEqual("abcd", szOut);
	}
};
