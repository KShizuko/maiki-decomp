#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "AuctionStorage.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(AUCTION_STORAGE_INFO) == 0x28, "");
static_assert(offsetof(AUCTION_STORAGE_INFO, id) == 0x00 && offsetof(AUCTION_STORAGE_INFO, idAuction) == 0x04 && offsetof(AUCTION_STORAGE_INFO, szPlayer) == 0x08
		&& offsetof(AUCTION_STORAGE_INFO, idPlayer) == 0x18 && offsetof(AUCTION_STORAGE_INFO, idItem) == 0x1C && offsetof(AUCTION_STORAGE_INFO, dwValue) == 0x20
		&& offsetof(AUCTION_STORAGE_INFO, iState) == 0x24, "");
static_assert(SYSTEM_ITEM == 0 && PLAYER_ITEM == 1, "");
static_assert(AUCTION_PACKAGE_MAX == 0x32 && AUCTION_SYSTEM_MAX == 0x0A, "");
static_assert(AUCTION_INTERVAL * 1000 == 0x7530 && AUCTION_BROADCAST_BID * 1000 == 0x0BB8 && AUCTION_DEGREE_MAX == 3 && AUCTION_REVENUE == 3, "");

namespace
{
	struct AsRow { UINT id, idAuction, idItem, dwValue, iState; const char* szPlayer; };

	struct CAsFakeRecordset : public IRecordset
	{
		CAsFakeRecordset(const AsRow* pRows, int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
		virtual void		Release()							{ m_nReleased++; }
		virtual UINT		LoadUInt(LPCTSTR szField)
		{
			const AsRow& r = m_pRows[m_nRow];
			if(strcmp(szField, "id") == 0)			return r.id;
			if(strcmp(szField, "auction_id") == 0)	return r.idAuction;
			if(strcmp(szField, "item_id") == 0)		return r.idItem;
			if(strcmp(szField, "value") == 0)		return r.dwValue;
			if(strcmp(szField, "state") == 0)		return r.iState;
			return 0xDEADBEEF;
		}
		virtual void		LoadString(char* szData, LPCTSTR szField, int nSize)	{ m_nStringSize = nSize; strcpy(szData, strcmp(szField, "auction_player") == 0 ? m_pRows[m_nRow].szPlayer : "?"); }
		virtual UINT		RecordCount()						{ return m_nRows; }
		virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
		const AsRow*	m_pRows;
		int		m_nRows, m_nRow, m_nReleased, m_nStringSize;
	};

	struct CAsFakeDb : public IDatabase
	{
		CAsFakeDb(IRecordset* pSet) : m_pSet(pSet), m_nQuery(0), m_nExec(0), m_bNoEmpty(false), m_bExec(true)	{ m_szSQL[0] = m_szExec[0] = 0; }
		virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; m_nQuery++; return m_pSet; }
		virtual bool		ExecuteSQL(char* szSQL, bool bFlag)		{ strcpy(m_szExec, szSQL); m_bExec = bFlag; m_nExec++; return true; }
		virtual int			GetInsertId()							{ return 4711; }
		IRecordset*	m_pSet;
		int		m_nQuery, m_nExec;
		bool	m_bNoEmpty, m_bExec;
		char	m_szSQL[256];
		char	m_szExec[256];
	};

	void FreeQueue(CMyQueue<pAUCTION_STORAGE_INFO>& q)
	{
		pAUCTION_STORAGE_INFO p;
		while((p = q.pop()) != NULL)
			delete p;
	}
}

TEST_CLASS(AuctionStorageTests)
{
public:
#ifdef	NDEBUG
	template<class F> static int Slot(F f)
	{
		static_assert(sizeof(F) == 4, "");
		unsigned char* p = 0;
		memcpy(&p, &f, sizeof(f));
		while (p[0] == 0xE9)
			p += 5 + *(int*)(p + 1);
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x60)
			return p[4] / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x20)
			return 0;
		return -1 - 0x100 * p[0] - 0x10000 * p[1];
	}

	TEST_METHOD(CreateSlots)
	{
		Assert::AreEqual(1, Slot(static_cast<bool (CAuctionStorage::*)(OBJID, int, IDatabase*)>(&CAuctionStorage::Create)));
		Assert::AreEqual(2, Slot(static_cast<bool (CAuctionStorage::*)(IRecordset*)>(&CAuctionStorage::Create)));
	}
#endif

	TEST_METHOD(CreateRecordSql)
	{
		CAsFakeDb db(NULL);
		CAuctionStorage as;
		OBJID id = as.CreateRecord(1900, "Seller", 123456, 2500, PLAYER_ITEM, &db);
		Assert::AreEqual((OBJID)4711, id);
		Assert::AreEqual(1, db.m_nExec);
		Assert::IsFalse(db.m_bExec);
		Assert::AreEqual("INSERT cq_auction SET auction_id=1900, auction_player='Seller', item_id=123456, value=2500, state=1", db.m_szExec);
		Assert::AreEqual(0, as.m_SetAuctionQueue.size());
	}

	TEST_METHOD(DeleteRecordSql)
	{
		CAsFakeDb db(NULL);
		CAuctionStorage as;
		Assert::IsTrue(as.DeleteRecord(77, &db));
		Assert::AreEqual("DELETE FROM cq_auction WHERE id=77", db.m_szExec);
		Assert::IsFalse(db.m_bExec);
	}

	TEST_METHOD(CreateInfoFields)
	{
		pAUCTION_STORAGE_INFO p = CAuctionStorage::CreateInfo(31, 1900, "Bidder", 5005, 300, PLAYER_ITEM);
		Assert::IsNotNull(p);
		Assert::AreEqual(31, p->id);
		Assert::AreEqual(1900, p->idAuction);
		Assert::AreEqual("Bidder", (const char*)p->szPlayer);
		Assert::AreEqual(5005, p->idItem);
		Assert::AreEqual((DWORD)300, p->dwValue);
		Assert::AreEqual(1, p->iState);
		delete p;
	}

	TEST_METHOD(CreateLoadsPlayerQueue)
	{
		static const AsRow rows[2] = { { 11, 1900, 1001, 150, 1, "Alpha" }, { 12, 1900, 1002, 260, 1, "Beta" } };
		CAsFakeRecordset set(rows, 2);
		CAsFakeDb db(&set);
		CAuctionStorage as;
		Assert::IsTrue(as.Create(1900, PLAYER_ITEM, &db));
		Assert::AreEqual("SELECT * FROM cq_auction WHERE auction_id=1900 and state=1 LIMIT 50", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, set.m_nReleased);
		Assert::AreEqual(16, set.m_nStringSize);
		Assert::AreEqual(2, as.m_SetAuctionQueue.size());
		Assert::AreEqual(0, as.m_SetSysAuction.size());
		pAUCTION_STORAGE_INFO p = as.m_SetAuctionQueue.pop();
		Assert::AreEqual(11, p->id);
		Assert::AreEqual(1900, p->idAuction);
		Assert::AreEqual(1001, p->idItem);
		Assert::AreEqual((DWORD)150, p->dwValue);
		Assert::AreEqual(1, p->iState);
		Assert::AreEqual("Alpha", (const char*)p->szPlayer);
		delete p;
		p = as.m_SetAuctionQueue.pop();
		Assert::AreEqual(12, p->id);
		Assert::AreEqual("Beta", (const char*)p->szPlayer);
		delete p;
	}

	TEST_METHOD(CreateLoadsSystemQueue)
	{
		static const AsRow rows[2] = { { 21, 1900, 2001, 400, 0, "" }, { 22, 1900, 2002, 500, 0, "Named" } };
		CAsFakeRecordset set(rows, 2);
		CAsFakeDb db(&set);
		CAuctionStorage as;
		Assert::IsTrue(as.Create(1900, SYSTEM_ITEM, &db));
		Assert::AreEqual("SELECT * FROM cq_auction WHERE auction_id=1900 and state=0 LIMIT 10", db.m_szSQL);
		Assert::AreEqual(0, as.m_SetAuctionQueue.size());
		Assert::AreEqual(2, as.m_SetSysAuction.size());
		pAUCTION_STORAGE_INFO p = as.m_SetSysAuction.pop();
		Assert::AreEqual("SYSTEM", (const char*)p->szPlayer);
		Assert::AreEqual(0, p->idPlayer);
		delete p;
		p = as.m_SetSysAuction.pop();
		Assert::AreEqual("Named", (const char*)p->szPlayer);
		delete p;
	}

	TEST_METHOD(CreateNoRecordset)
	{
		CAsFakeDb db(NULL);
		CAuctionStorage as;
		Assert::IsTrue(as.Create(1900, PLAYER_ITEM, &db));
		Assert::AreEqual(1, db.m_nQuery);
		Assert::AreEqual(0, as.m_SetAuctionQueue.size());
		FreeQueue(as.m_SetAuctionQueue);
	}

	TEST_METHOD(CreateFromRecordsetIsTrue)
	{
		CAuctionStorage as;
		Assert::IsTrue(as.Create((IRecordset*)NULL));
	}
};
