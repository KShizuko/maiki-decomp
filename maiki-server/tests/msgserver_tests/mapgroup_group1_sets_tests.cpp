#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "SusPunishTypeSet.h"
#include "SuspicionPunishSet.h"
#include "IpAddressSet.h"
#include "SoulValueLevSet.h"
#include "PKBonusData.h"
#include "OfficialType.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;

#ifdef	NDEBUG
static_assert(sizeof(PKBONUS_INFO) == 0x30, "");
static_assert(offsetof(PKBONUS_INFO, idTarget) == 0x04 && offsetof(PKBONUS_INFO, szTargetName) == 0x08 && offsetof(PKBONUS_INFO, idHunter) == 0x18
		&& offsetof(PKBONUS_INFO, szHunterName) == 0x1C && offsetof(PKBONUS_INFO, nBonus) == 0x2C, "");
static_assert(sizeof(IPADDR_INFO) == 0x0C && offsetof(IPADDR_INFO, dwIP1) == 4 && offsetof(IPADDR_INFO, dwIP2) == 8, "");
static_assert(sizeof(CIPAddrSet) == 0x10 && offsetof(CIPAddrSet, m_setIP) == 4, "");
static_assert(offsetof(CSusPunishTypeSet, m_map) == 4 && offsetof(CSusPunishSet, m_map) == 4 && offsetof(CSoulValueLevSet, m_map) == 4
		&& offsetof(COfficialType, m_setType) == 4, "");
static_assert(offsetof(CPKBonusDataSet, m_setBonus) == 4 && offsetof(CPKBonusDataSet, m_pDb) - sizeof(CPKBonusDataSet::MAP_BONUS) == 0x10 - 0x0C, "");
static_assert(sizeof(CPunishTypeData) == 0x0C && sizeof(CPkBonusData) == 0x0C && sizeof(COfficialTypeData) == 0x0C, "");
#endif

struct CSetsFakeRecord : public IRecord
{
	CSetsFakeRecord(const int* pRow, const char (*pStr)[16])		{ memcpy(m_row, pRow, sizeof(m_row)); memcpy(m_str, pStr, sizeof(m_str)); s_nLive++; }
	virtual ~CSetsFakeRecord()								{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	virtual LPCTSTR	GetStr(int nIdx)						{ return m_str[nIdx]; }
	virtual void	SetInt(int nIdx, int nData)				{ m_row[nIdx] = nData; }
	virtual void	SetStr(int nIdx, LPCTSTR szData, int nSize)		{ strncpy(m_str[nIdx], szData, 15); m_str[nIdx][15] = 0; }
	virtual DWORD	InsertRecord()							{ m_row[0] = s_idNext++; return m_row[0]; }
	virtual bool	DeleteRecord(bool bFlag)				{ s_nDeleted++; return true; }
	int		m_row[12];
	char	m_str[12][16];
	static int		s_nLive;
	static int		s_nDeleted;
	static DWORD	s_idNext;
};
int		CSetsFakeRecord::s_nLive	= 0;
int		CSetsFakeRecord::s_nDeleted	= 0;
DWORD	CSetsFakeRecord::s_idNext	= 900;

struct CSetsFakeRecordset : public IRecordset
{
	CSetsFakeRecordset(const int (*pRows)[12], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{ memset(m_str, 0, sizeof(m_str)); }
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ static const int zero[12] = { 0 }; return new CSetsFakeRecord(m_nRow < m_nRows ? m_pRows[m_nRow] : zero, m_str); }
	virtual void		Release()							{ m_nReleased++; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow][nIdx]; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const int (*m_pRows)[12];
	int		m_nRows, m_nRow, m_nReleased;
	char	m_str[12][16];
};
struct CSetsFakeDb : public IDatabase
{
	CSetsFakeDb(IRecordset* pSet) : m_pSet(pSet), m_bNoEmpty(false)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return m_pSet; }
	IRecordset*	m_pSet;
	char		m_szSQL[1024];
	bool		m_bNoEmpty;
};

TEST_CLASS(MapGroupGroup1SetsTests)
{
public:
	TEST_METHOD(PunishTypesKeyedById)
	{
		static const int rows[3][12] = { { 1, 1, 7200 }, { 11, 2, 7200 }, { 12, 2, 360 } };
		CSetsFakeRecordset res(rows, 3);
		CSetsFakeDb db(&res);
		g_pDb = &db;
		int nLive = CSetsFakeRecord::s_nLive;
		CSusPunishTypeSet* pSet = new CSusPunishTypeSet;
		Assert::IsTrue(pSet->Create());
		Assert::AreEqual("SELECT * FROM cq_punish_type", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 3, CSetsFakeRecord::s_nLive);
		Assert::AreEqual(360, pSet->GetObj(12)->GetInt(PUNISHTYPEDATA_TIME));
		Assert::AreEqual(2, pSet->GetObj(11)->GetInt(PUNISHTYPEDATA_PUNISH_STATUS));
		Assert::IsNull(pSet->GetObj(5));
		pSet->Release();
		Assert::AreEqual(nLive, CSetsFakeRecord::s_nLive);
		g_pDb = NULL;
	}

	TEST_METHOD(PunishmentsMatchedBySuspicions)
	{
		static const int rows[3][12] = { { 1, 50, 0, 3, 3 }, { 2, 60, 0, 4 }, { 3, 70, 0, 3, 4 } };
		CSetsFakeRecordset res(rows, 3);
		CSetsFakeDb db(&res);
		g_pDb = &db;
		CSusPunishSet* pSet = new CSusPunishSet;
		Assert::IsTrue(pSet->Create());
		Assert::AreEqual("SELECT * FROM cq_suspicion_punish", db.m_szSQL);

		CSusPunishSet::SUS_SET setSus;
		Assert::IsNull(pSet->QueryPunish(setSus));
		setSus[3] = 1;
		Assert::IsNull(pSet->QueryPunish(setSus));
		setSus[3] = 2;
		Assert::AreEqual(50, pSet->QueryPunish(setSus)->GetInt(SUSPUNISHDATA_PUNISH_RESULT));
		setSus.clear();
		setSus[4] = 1;
		Assert::AreEqual(60, pSet->QueryPunish(setSus)->GetInt(SUSPUNISHDATA_PUNISH_RESULT));
		setSus[3] = 1;
		Assert::AreEqual(60, pSet->QueryPunish(setSus)->GetInt(SUSPUNISHDATA_PUNISH_RESULT));

		CSusPunishSet::SUS_SET setNeed, setEmpty;
		setNeed[3] = 1;
		setNeed[4] = 1;
		setNeed[5] = 1;
		Assert::IsFalse(pSet->IsMatch(setSus, setNeed));
		Assert::IsFalse(pSet->IsMatch(setSus, setEmpty));
		Assert::IsFalse(pSet->IsMatch(setEmpty, setNeed));
		pSet->Release();
		g_pDb = NULL;
	}

	TEST_METHOD(SoulLevelsKeyedBySoulLev)
	{
		static const int rows[3][12] = { { 7, 1, 1, 30000 }, { 5, 2, 50, 60000 }, { 9, 3, 70, 90000 } };
		CSetsFakeRecordset res(rows, 3);
		CSetsFakeDb db(&res);
		g_pDb = &db;
		CSoulValueLevSet* pSet = new CSoulValueLevSet;
		Assert::IsTrue(pSet->Create());
		Assert::AreEqual("SELECT * FROM cq_soul_value_lev", db.m_szSQL);
		Assert::AreEqual(60000, pSet->GetObj(2)->GetInt(SOULVALUELEVDATA_SOUL_MAX));
		Assert::IsNull(pSet->GetObj(5));
		Assert::AreEqual(3, pSet->FindByReqLev(70)->GetInt(SOULVALUELEVDATA_SOUL_LEV));
		Assert::IsNull(pSet->FindByReqLev(60));
		Assert::AreEqual(3, pSet->GetMaxSoulLev());
		pSet->Release();
		g_pDb = NULL;
	}

	TEST_METHOD(AddressRangesSearched)
	{
		static const int rows[3][12] = { { 1, 10, 0x01000000, 0x01FFFFFF }, { 2, 20, 0x0A000000, 0x0AFFFFFF }, { 3, 30, (int)0xC0A80000, (int)0xC0A8FFFF } };
		CSetsFakeRecordset res(rows, 3);
		CSetsFakeDb db(&res);
		g_pDb = &db;
		CIPAddrSet* pSet = new CIPAddrSet;
		Assert::IsTrue(pSet->Create());
		Assert::AreEqual("SELECT id, code, ip1, ip2 FROM cq_ip_address ORDER BY id", db.m_szSQL);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual((DWORD)20, pSet->GetCode(htonl(0x0A010203)));
		Assert::AreEqual((DWORD)10, pSet->GetCode(htonl(0x01000000)));
		Assert::AreEqual((DWORD)30, pSet->GetCode(htonl(0xC0A8FFFF)));
		Assert::AreEqual((DWORD)0, pSet->GetCode(htonl(0x0B000000)));
		Assert::AreEqual((DWORD)0, pSet->GetCode(htonl(0xFFFFFFFF)));
		pSet->Release();
		g_pDb = NULL;
	}

	TEST_METHOD(BountiesAddedAndDeleted)
	{
		static const int rows[2][12] = { { 3, 100, 0, 200, 0, 500 }, { 7, 101, 0, 200, 0, 0 } };
		CSetsFakeRecordset res(rows, 2);
		CSetsFakeDb db(&res);
		int nLive = CSetsFakeRecord::s_nLive;
		CPKBonusDataSet* pSet = new CPKBonusDataSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_pk_bonus", db.m_szSQL);
		Assert::AreEqual((OBJID)3, pSet->QueryByHunter(200)->GetID());
		Assert::IsNull(pSet->QueryByHunter(0));
		Assert::AreEqual(1, pSet->CountByHunter(200));
		Assert::AreEqual((OBJID)7, pSet->QueryByTarget(101, 0)->GetID());
		Assert::IsNull(pSet->QueryByTarget(101, 1));
		Assert::IsTrue(pSet->IsExist(200, true, 500, 0));
		Assert::IsTrue(pSet->IsExist(200, true, 400, 1));
		Assert::IsFalse(pSet->IsExist(200, true, 500, 1));
		Assert::IsTrue(pSet->IsExist(100, false, 500, 0));
		Assert::IsFalse(pSet->IsExist(100, true, 500, 0));
		Assert::IsFalse(pSet->IsExist(200, true, 500, 2));

		static const int defrow[1][12] = { { 0 } };
		CSetsFakeRecordset* pDefault = new CSetsFakeRecordset(defrow, 1);
		db.m_pSet = pDefault;
		PKBONUS_INFO info;
		memset(&info, 0, sizeof(info));
		info.id = 3;
		Assert::AreEqual((OBJID)3, pSet->AddBonus(&info)->GetID());
		info.id = 0;
		info.idTarget = 300;
		strcpy(info.szTargetName, "target");
		info.idHunter = 400;
		strcpy(info.szHunterName, "hunter");
		info.nBonus = 77;
		CSetsFakeRecord::s_idNext = 900;
		CPkBonusData* pData = pSet->AddBonus(&info);
		Assert::AreEqual("SELECT * FROM cq_pk_bonus WHERE id=0 LIMIT 1", db.m_szSQL);
		Assert::IsFalse(db.m_bNoEmpty);
		Assert::AreEqual((OBJID)900, pData->GetID());
		Assert::IsTrue(pData == pSet->GetObj(900));
		Assert::AreEqual(300, pData->GetInt(PKBONUSDATA_TARGET_ID));
		Assert::AreEqual("hunter", pData->GetStr(PKBONUSDATA_HUNTER_NAME));
		Assert::AreEqual(77, pSet->QueryByHunter(400)->GetInt(PKBONUSDATA_BONUS));

		int nDeleted = CSetsFakeRecord::s_nDeleted;
		Assert::IsFalse(pSet->DeleteBonus(0));
		Assert::IsTrue(pSet->DeleteBonus(55));
		Assert::AreEqual(nDeleted, CSetsFakeRecord::s_nDeleted);
		Assert::IsTrue(pSet->DeleteBonus(3));
		Assert::AreEqual(nDeleted + 1, CSetsFakeRecord::s_nDeleted);
		Assert::IsNull(pSet->GetObj(3));
		Assert::AreEqual(nLive + 2, CSetsFakeRecord::s_nLive);
		pSet->Release();
		Assert::AreEqual(nLive, CSetsFakeRecord::s_nLive);
	}

	TEST_METHOD(OfficialRanksByTypeAndLevel)
	{
		static const int rows[4][12] = { { 1, 5, 10, 100 }, { 2, 5, 20, 300 }, { 3, 5, 30, 200 }, { 4, 6, 1, 0 } };
		CSetsFakeRecordset res(rows, 4);
		CSetsFakeDb db(&res);
		int nLive = CSetsFakeRecord::s_nLive;
		COfficialType* pSet = new COfficialType;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_official_type", db.m_szSQL);
		Assert::AreEqual((OBJID)2, pSet->GetData(5, 20)->GetID());
		Assert::AreEqual((OBJID)2, pSet->GetData(5, 25)->GetID());
		Assert::AreEqual((OBJID)1, pSet->GetData(5, 10)->GetID());
		Assert::AreEqual((OBJID)3, pSet->GetData(5, 99)->GetID());
		Assert::IsNull(pSet->GetData(5, 5));
		Assert::IsNull(pSet->GetData(7, 20));
		Assert::AreEqual((OBJID)3, pSet->GetData(5, 35, 25)->GetID());
		Assert::IsNull(pSet->GetData(5, 35, 31));
		Assert::AreEqual((OBJID)2, pSet->GetData(5, 20, 99)->GetID());
		Assert::AreEqual((OBJID)1, pSet->GetFirst(5)->GetID());
		Assert::AreEqual((OBJID)4, pSet->GetFirst(6)->GetID());
		Assert::IsNull(pSet->GetFirst(7));
		Assert::AreEqual((OBJID)2, pSet->GetMaxData0(5)->GetID());
		Assert::AreEqual(nLive + 4, CSetsFakeRecord::s_nLive);
		pSet->Release();
		Assert::AreEqual(nLive, CSetsFakeRecord::s_nLive);
	}
};
