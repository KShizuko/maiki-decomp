#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <string>
#include <vector>
#include "CppUnitTest.h"

#include "I_mydb.h"
#include "RecordCacheItem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMkCacheSlotProbe : public IRecordCache
{
	virtual void		Release()					{ s_nLast = 0; }
	virtual bool		Create(IDatabase* pDb)		{ s_nLast = 1; return true; }
	virtual IRecord*	PopRecord()					{ s_nLast = 2; return NULL; }
	virtual void		PushRecord(IRecord* pRec)	{ s_nLast = 3; }
	virtual bool		IsEmpty()					{ s_nLast = 4; return true; }
	static int	s_nLast;
};
int CMkCacheSlotProbe::s_nLast = -1;
static_assert(sizeof(IRecordCache) == 4, "");

static std::vector<std::string>	s_setCall;
struct CMkFakeItemRecord : public IRecord
{
	explicit CMkFakeItemRecord(int nTag) : m_nTag(nTag), m_nRelease(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)			{ char sz[64]; sprintf(sz, "copy %d key %d", m_nTag, (int)idNewKey); s_setCall.push_back(sz); return new CMkFakeItemRecord(m_nTag); }
	virtual void		Release()								{ m_nRelease++; }
	virtual bool		UpdateRecord(bool bFlag)				{ s_setCall.push_back(bFlag ? "update true" : "update false"); return true; }
	virtual void		SetInt(int nIdx, int nData)				{ char sz[64]; sprintf(sz, "int %d %d", nIdx, nData); s_setCall.push_back(sz); }
	virtual void		SetStr(int nIdx, LPCTSTR szData, int nSize)	{ char sz[64]; sprintf(sz, "str %d '%s' %d", nIdx, szData, nSize); s_setCall.push_back(sz); }
	int		m_nTag;
	int		m_nRelease;
};

struct CMkFakeItemDb : public IDatabase
{
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ m_strSQL = szSQL; m_bNoEmpty = bNoEmpty; return NULL; }
	std::string		m_strSQL;
	bool			m_bNoEmpty;
};

struct CMkRecordCacheItemView : public CRecordCacheItem
{
	int		GetRecycleCount()		{ return m_nRecycleCount; }
};

TEST_CLASS(MapGroupRecordCacheItemTests)
{
public:
	TEST_METHOD(InterfaceSlotOrder)
	{
		CMkCacheSlotProbe probe;
		typedef void (__thiscall* SLOT)(void*);
		void** pTable = *(void***)&probe;
		for(int i = 0; i < 5; i++)
		{
			CMkCacheSlotProbe::s_nLast = -1;
			if(i == 0)		((SLOT)pTable[0])(&probe);
			else if(i == 1)	((bool (__thiscall*)(void*, IDatabase*))pTable[1])(&probe, NULL);
			else if(i == 2)	((IRecord* (__thiscall*)(void*))pTable[2])(&probe);
			else if(i == 3)	((void (__thiscall*)(void*, IRecord*))pTable[3])(&probe, NULL);
			else			((bool (__thiscall*)(void*))pTable[4])(&probe);
			Assert::AreEqual(i, CMkCacheSlotProbe::s_nLast);
		}
	}

	TEST_METHOD(CreateAsksForTheParkedRows)
	{
		CMkFakeItemDb db;
		CMkRecordCacheItemView* pCache = new CMkRecordCacheItemView;
		Assert::IsTrue(pCache->IsEmpty());
		Assert::IsTrue(pCache->Create(&db));
		Assert::AreEqual(std::string("SELECT * FROM cq_item WHERE owner_id=0 && player_id=0 && position=253 LIMIT 5000"), db.m_strSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::IsTrue(pCache->IsEmpty());
		Assert::IsTrue(pCache->PopRecord() == NULL);
		Assert::AreEqual(0, pCache->GetRecycleCount());
	}

	TEST_METHOD(PushRecordParksTheRow)
	{
		s_setCall.clear();
		CMkRecordCacheItemView* pCache = new CMkRecordCacheItemView;
		CMkFakeItemRecord rec(7);
		pCache->PushRecord(&rec);
		const char* szExpect[] = { "int 2 0", "int 3 0", "int 7 253", "str 22 '' 16", "int 24 0", "int 25 0", "update true", "copy 7 key -1" };
		Assert::AreEqual(8, (int)s_setCall.size());
		for(int i = 0; i < 8; i++)
			Assert::AreEqual(std::string(szExpect[i]), s_setCall[i]);
		Assert::AreEqual(0, rec.m_nRelease);
		Assert::IsFalse(pCache->IsEmpty());
		Assert::AreEqual(1, pCache->GetRecycleCount());
	}

	TEST_METHOD(PopRecordIsFirstInFirstOut)
	{
		CMkRecordCacheItemView* pCache = new CMkRecordCacheItemView;
		CMkFakeItemRecord rec1(1), rec2(2), rec3(3);
		pCache->PushRecord(&rec1);
		pCache->PushRecord(&rec2);
		pCache->PushRecord(&rec3);
		Assert::AreEqual(3, pCache->GetRecycleCount());
		for(int i = 1; i <= 3; i++)
		{
			CMkFakeItemRecord* pRec = static_cast<CMkFakeItemRecord*>(pCache->PopRecord());
			Assert::IsTrue(pRec != NULL);
			Assert::AreEqual(i, pRec->m_nTag);
			delete pRec;
		}
		Assert::IsTrue(pCache->IsEmpty());
		Assert::IsTrue(pCache->PopRecord() == NULL);
		Assert::AreEqual(3, pCache->GetRecycleCount());
	}
};
