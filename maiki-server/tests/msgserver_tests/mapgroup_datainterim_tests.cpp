#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include <map>
#include <time.h>
#include "CppUnitTest.h"
#include "BaseFunc.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "DataInterim.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(MK_DATAINTERIM_DATA) == 0x10, "");
static_assert(offsetof(MK_DATAINTERIM_DATA, dwExpire) == 0x00 && offsetof(MK_DATAINTERIM_DATA, dwData0) == 0x04 && offsetof(MK_DATAINTERIM_DATA, dwData1) == 0x08
		&& offsetof(MK_DATAINTERIM_DATA, dwData2) == 0x0C, "");
static_assert(DATAINTERIM_CLEAR_SECS == 0x3C, "");
static_assert(std::is_polymorphic<CDataInterim>::value && std::has_virtual_destructor<CDataInterim>::value, "");
static_assert(std::is_same<decltype(((CDataInterim*)0)->Set(0, 0, 0, 0, 0, 0)), bool>::value, "");
static_assert(std::is_same<decltype(((CDataInterim*)0)->Get(0, 0)), MK_DATAINTERIM_DATA*>::value, "");

#ifdef	NDEBUG
static_assert(offsetof(CDataInterim, m_setData) == 0x04, "");
static_assert(offsetof(CDataInterim, m_nLastClearSecs) - offsetof(CDataInterim, m_dwPart20) == 4, "");
#endif

namespace
{
	class CDiTest : public CDataInterim
	{
	public:
		void	SetLastClear(int n)		{ m_nLastClearSecs = n; }
		int		GetLastClear() const	{ return m_nLastClearSecs; }
		size_t	GetSize() const			{ return m_setData.size(); }
		DWORD	GetPart20() const		{ return m_dwPart20; }
	};

	const OBJID	ID_A = 1000123;
	const OBJID	ID_B = 1000456;
}

TEST_CLASS(MapGroupDataInterimTests)
{
public:
	TEST_METHOD(StartsEmptyAndZeroed)
	{
		CDiTest	obj;
		Assert::AreEqual((size_t)0, obj.GetSize());
		Assert::AreEqual(0, obj.GetLastClear());
		Assert::AreEqual((DWORD)0, obj.GetPart20());
		Assert::IsNull(obj.Get(ID_A, 1));
	}

	TEST_METHOD(SetThenGetReturnsTheValueAndItsExpiry)
	{
		CDiTest	obj;
		DWORD	dwBefore = ::TimeGet(TIME_SECOND);
		Assert::IsTrue(obj.Set(ID_A, 1, 180, 1002, 345, 678));
		DWORD	dwAfter = ::TimeGet(TIME_SECOND);
		MK_DATAINTERIM_DATA* pData = obj.Get(ID_A, 1);
		Assert::IsNotNull(pData);
		Assert::AreEqual((DWORD)1002, pData->dwData0);
		Assert::AreEqual((DWORD)345, pData->dwData1);
		Assert::AreEqual((DWORD)678, pData->dwData2);
		Assert::IsTrue(pData->dwExpire >= dwBefore + 180 && pData->dwExpire <= dwAfter + 180);
	}

	TEST_METHOD(TheKeyIsBothHalves)
	{
		CDiTest	obj;
		obj.Set(ID_A, 1, 180, 11, 12, 13);
		obj.Set(ID_A, 2, 180, 21, 22, 23);
		obj.Set(ID_B, 1, 180, 31, 32, 33);
		Assert::AreEqual((size_t)3, obj.GetSize());
		Assert::AreEqual((DWORD)11, obj.Get(ID_A, 1)->dwData0);
		Assert::AreEqual((DWORD)21, obj.Get(ID_A, 2)->dwData0);
		Assert::AreEqual((DWORD)31, obj.Get(ID_B, 1)->dwData0);
		Assert::IsNull(obj.Get(ID_B, 2));
	}

	TEST_METHOD(SetAgainReplacesInPlace)
	{
		CDiTest	obj;
		obj.Set(ID_A, 1, 180, 1, 2, 3);
		MK_DATAINTERIM_DATA* pFirst = obj.Get(ID_A, 1);
		Assert::IsTrue(obj.Set(ID_A, 1, 3600, 4, 5, 6));
		Assert::AreEqual((size_t)1, obj.GetSize());
		MK_DATAINTERIM_DATA* pData = obj.Get(ID_A, 1);
		Assert::IsTrue(pFirst == pData);
		Assert::AreEqual((DWORD)4, pData->dwData0);
		Assert::AreEqual((DWORD)5, pData->dwData1);
		Assert::AreEqual((DWORD)6, pData->dwData2);
		Assert::IsTrue(pData->dwExpire + 1 >= ::TimeGet(TIME_SECOND) + 3600);
	}

	TEST_METHOD(DelRemovesOnlyItsPair)
	{
		CDiTest	obj;
		obj.Set(ID_A, 1, 180, 1, 2, 3);
		obj.Set(ID_B, 1, 180, 4, 5, 6);
		obj.Del(ID_A, 1);
		Assert::IsNull(obj.Get(ID_A, 1));
		Assert::IsNotNull(obj.Get(ID_B, 1));
		obj.Del(ID_A, 1);
		Assert::AreEqual((size_t)1, obj.GetSize());
	}

	TEST_METHOD(GetDoesNotTestTheExpiry)
	{
		CDiTest	obj;
		obj.Set(ID_A, 1, -5, 7, 8, 9);
		Assert::IsNotNull(obj.Get(ID_A, 1));
	}

	TEST_METHOD(OnTimerPurgesTheDuePairsOnceAMinute)
	{
		CDiTest	obj;
		obj.Set(ID_A, 1, -5, 1, 2, 3);
		obj.Set(ID_A, 2, 0, 1, 2, 3);
		obj.Set(ID_B, 1, 3600, 4, 5, 6);

		obj.SetLastClear(0x7FFFFF00);
		obj.OnTimer(0);
		Assert::AreEqual((size_t)3, obj.GetSize());
		Assert::AreEqual(0x7FFFFF00, obj.GetLastClear());

		obj.SetLastClear(-DATAINTERIM_CLEAR_SECS - 1000);
		obj.OnTimer(0);
		Assert::AreEqual((size_t)1, obj.GetSize());
		Assert::IsNull(obj.Get(ID_A, 1));
		Assert::IsNull(obj.Get(ID_A, 2));
		Assert::IsNotNull(obj.Get(ID_B, 1));
		int nClock = (int)(clock()/CLOCKS_PER_SEC);
		Assert::IsTrue(obj.GetLastClear() >= 0 && obj.GetLastClear() <= nClock);
	}
};
