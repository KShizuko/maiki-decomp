#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "Npc.h"
#include "CastleLandPointMgr.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

class CFakeNpcData : public IGameData<NPCDATA>
{
public:
	CFakeNpcData()									{ memset(m_nData, 0, sizeof(m_nData)); memset(m_i64Data, 0, sizeof(m_i64Data)); }
	virtual	void		Release()					{}
	virtual	DWORD		GetID()						{ return 1; }
	virtual	int			GetInt(NPCDATA idx)			{ return m_nData[idx]; }
	virtual	LPCTSTR		GetStr(NPCDATA idx)			{ return ""; }
	virtual	void		SetInt(NPCDATA idx, int nData)	{ m_nData[idx] = nData; }
	virtual	void		SetStr(NPCDATA idx, LPCTSTR szData, int nSize)	{}
	virtual	__int64		GetInt64(NPCDATA idx)		{ return m_i64Data[idx]; }
	virtual	void		SetInt64(NPCDATA idx, __int64 nData)	{ m_i64Data[idx] = nData; }
	virtual	bool		Create(DWORD id, IDatabase* pDb)		{ return true; }
	virtual	bool		Create(IRecordset* pRecordset)			{ return true; }
	virtual	bool		Create(IRecord* pDefaultRes, DWORD id)	{ return true; }
	virtual	bool		Update()					{ return true; }
	virtual	DWORD		InsertRecord()				{ return 1; }
	virtual	bool		DeleteRecord()				{ return true; }
	virtual	void		ClearUpdateFlags()			{}
	int			m_nData[NPCDATA_HARVEST_DATE+1];
	__int64		m_i64Data[NPCDATA_HARVEST_DATE+1];
};

struct CNpcTest : CNpc
{
	CNpcTest(CFakeNpcData* pData, bool bDyna)		{ m_pData = (INpcData*)pData; m_bDynaNpc = bDyna; }
	using CNpc::CheckSortMutex;
};

TEST_CLASS(CoreNpcTests)
{
public:
	TEST_METHOD(ShopKindPredicates)
	{
		CFakeNpcData data; CNpcTest& npc = *new CNpcTest(&data, false);
		data.m_nData[NPCDATA_TYPE] = _SHOPKEEPER_NPC; data.m_nData[NPCDATA_DATA1] = 2;
		Assert::IsTrue(npc.CNpc::IsShopNpcKind2()); Assert::IsFalse(npc.CNpc::IsShopNpcKind1()); Assert::IsFalse(npc.CNpc::IsShopNpcKind4());
		data.m_nData[NPCDATA_DATA1] = 1;
		Assert::IsTrue(npc.CNpc::IsShopNpcKind1());
		data.m_nData[NPCDATA_DATA1] = 4;
		Assert::IsTrue(npc.CNpc::IsShopNpcKind4());
		data.m_nData[NPCDATA_TYPE] = 123;
		Assert::IsTrue(npc.CNpc::IsShopNpc123()); Assert::IsFalse(npc.CNpc::IsShopNpcKind4());
		data.m_nData[NPCDATA_DATA0] = 0;
		Assert::IsTrue(npc.CNpc::IsShopNpcEmpty());
		data.m_nData[NPCDATA_DATA0] = 5;
		Assert::IsFalse(npc.CNpc::IsShopNpcEmpty());
	}
	TEST_METHOD(EudemonAndMissionPredicates)
	{
		CFakeNpcData data; CNpcTest& npc = *new CNpcTest(&data, false);
		data.m_nData[NPCDATA_TYPE] = _EUDEMON_TRAINPLACE_NPC;
		Assert::IsTrue(npc.CNpc::IsEudemonBrooderVipNpc()); Assert::IsTrue(npc.CNpc::IsEudemonBatchBrooderNpc()); Assert::IsTrue(npc.CNpc::IsEudemonTrusteeshipNpc());
		Assert::IsFalse(npc.CNpc::IsEudemonStorageVipNpc());
		data.m_nData[NPCDATA_DATA0] = 1;
		Assert::IsTrue(npc.CNpc::IsEudemonStorageVipNpc());
		data.m_nData[NPCDATA_TYPE] = 32;
		Assert::IsTrue(npc.CNpc::IsEudemonEvoNpc()); Assert::IsFalse(npc.CNpc::IsEudemonBrooderVipNpc());
		data.m_nData[NPCDATA_TYPE] = 121;
		Assert::IsTrue(npc.CNpc::IsMercenaryMissionNpc());
	}
	TEST_METHOD(CannotBeDelAndKindB)
	{
		CFakeNpcData data; CNpcTest& npc = *new CNpcTest(&data, false);
		data.m_nData[NPCDATA_TYPE] = _SYNFLAG_NPC;
		Assert::IsTrue(npc.IsCannotBeDel()); Assert::IsTrue(npc.CNpc::IsNpcKindB());
		data.m_nData[NPCDATA_TYPE] = 124;
		Assert::IsTrue(npc.IsCannotBeDel()); Assert::IsTrue(npc.CNpc::IsNpcKindB());
		data.m_nData[NPCDATA_TYPE] = _ROLE_CITY_GATE_NPC;
		Assert::IsFalse(npc.IsCannotBeDel()); Assert::IsTrue(npc.CNpc::IsNpcKindB());
		data.m_nData[NPCDATA_TYPE] = _WEAPONGOAL_NPC;
		Assert::IsFalse(npc.IsCannotBeDel()); Assert::IsFalse(npc.CNpc::IsNpcKindB());
	}
	TEST_METHOD(DefenceOnlyForDynaNpc)
	{
		CFakeNpcData data; data.m_nData[NPCDATA_DEFENCE] = 300; data.m_nData[NPCDATA_MAGIC_DEF] = 70;
		CNpcTest& npcStatic = *new CNpcTest(&data, false);
		Assert::AreEqual((DWORD)0, npcStatic.CNpc::GetDefence()); Assert::AreEqual((DWORD)0, npcStatic.CNpc::GetMagicDef());
		CNpcTest& npcDyna = *new CNpcTest(&data, true);
		Assert::AreEqual((DWORD)300, npcDyna.CNpc::GetDefence()); Assert::AreEqual((DWORD)70, npcDyna.CNpc::GetMagicDef());
	}
	TEST_METHOD(BusValueAndPrice)
	{
		CFakeNpcData data; CNpcTest& npc = *new CNpcTest(&data, true);
		data.m_nData[NPCDATA_TYPE] = 33; data.m_nData[NPCDATA_INITIAL_PRICE] = 500000;
		data.m_i64Data[NPCDATA_PRICE] = 3000000; data.m_i64Data[NPCDATA_DEPOSIT] = 1000000; data.m_nData[NPCDATA_BUY_RATIO] = 12;
		data.m_nData[NPCDATA_OWNERTYPE] = 0;
		Assert::AreEqual((__int64)500000, npc.GetBusValue()); Assert::AreEqual((__int64)500000, npc.GetBusPrice());
		data.m_nData[NPCDATA_OWNERTYPE] = 1;
		Assert::AreEqual((__int64)4800000, npc.GetBusValue());
		Assert::AreEqual((__int64)4000000, npc.GetBusPrice());
	}
	TEST_METHOD(SortMutexNeverFound)
	{
		CFakeNpcData data; CNpcTest& npc = *new CNpcTest(&data, false);
		data.m_nData[NPCDATA_TYPE] = _SYNTRANS_NPC; data.m_nData[NPCDATA_SORT] = NPCSORT_LINKMAP;
		Assert::IsFalse(npc.CheckSortMutex());
		data.m_nData[NPCDATA_TYPE] = _NPC_NONE; data.m_nData[NPCDATA_SORT] = NPCSORT_LINKMAP | NPCSORT_DIEACTION;
		Assert::IsTrue(npc.CheckSortMutex());
		data.m_nData[NPCDATA_SORT] = NPCSORT_TASK;
		Assert::IsTrue(npc.CheckSortMutex());
	}
};

struct CNpcTestRecord : public IRecord
{
	CNpcTestRecord()								{ memset(m_n, 0, sizeof(m_n)); memset(m_i64, 0, sizeof(m_i64)); }
	virtual ~CNpcTestRecord()						{}
	virtual void	Release()						{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)		{ return strcmp(szField, "id") == 0 ? m_n[0] : 0; }
	virtual int		GetInt(int nIdx)				{ return m_n[nIdx]; }
	virtual LPCTSTR	GetStr(int nIdx)				{ return ""; }
	virtual void	SetInt(int nIdx, int nData)		{ m_n[nIdx] = nData; }
	virtual __int64	GetInt64(int nIdx)				{ return m_i64[nIdx]; }
	virtual void	SetInt64(int nIdx, __int64 nData)	{ m_i64[nIdx] = nData; }
	virtual bool	UpdateRecord(bool bFlag)		{ return true; }
	int				m_n[47];
	__int64			m_i64[47];
};
struct CNpcTestRecordset : public IRecordset
{
	CNpcTestRecordset(OBJID id) : m_id(id)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ CNpcTestRecord* p = new CNpcTestRecord; p->m_n[0] = m_id; return p; }
	virtual void		Release()							{}
	virtual int			GetInt(int nIdx)					{ return 0; }
	virtual LPCTSTR		GetStr(int nIdx)					{ return ""; }
	virtual UINT		RecordCount()						{ return 1; }
	virtual bool		MoveNext()							{ return false; }
	OBJID	m_id;
};

static CNpc* NewDynaNpc(int nType, int nOwnerType)
{
	CNpc* pNpc = CNpc::CreateNew();
	CNpcTestRecordset res(1);
	CDynaNpcData* pData = CDynaNpcData::CreateNew();
	pData->Create(&res);
	pData->SetInt(NPCDATA_TYPE, nType);
	pData->SetInt(NPCDATA_OWNERTYPE, nOwnerType);
	pNpc->m_pData		= (INpcData*)pData;
	pNpc->m_bDynaNpc	= true;
	return pNpc;
}

static void FreeNpc(CNpc* pNpc)
{
	if(pNpc->m_pData)
	{
		pNpc->m_pData->Release();
		pNpc->m_pData = NULL;
	}
	if(pNpc->m_setIncome)
	{
		pNpc->m_setIncome->Release();
		pNpc->m_setIncome = NULL;
	}
	extern CCastleLandPointMgr* g_pCastleLandPointMgr;
	CCastleLandPointMgr mgrLand;
	CCastleLandPointMgr* pOld = g_pCastleLandPointMgr;
	g_pCastleLandPointMgr = &mgrLand;
	pNpc->ReleaseByOwner();
	g_pCastleLandPointMgr = pOld;
}

static CNpcIncomeData* NewIncomeRecord(OBJID idOwner, int nOwnerType, __int64 i64Money)
{
	CNpcTestRecordset res(7);
	CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
	pData->Create(&res);
	pData->SetInt(NPCINCOMEDATA_OWNERID, idOwner);
	pData->SetInt(NPCINCOMEDATA_OWNERTYPE, nOwnerType);
	pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, i64Money);
	return pData;
}

TEST_CLASS(CoreNpcBoothTests)
{
public:
	TEST_METHOD(OwnerShareIsTheValueAndHalfThePremium)
	{
		CNpc* pNpc = NewDynaNpc(33, OWNER_USER);
		pNpc->m_pData->SetInt(NPCDATA_BUY_RATIO, 12);
		Assert::AreEqual((__int64)1100000, pNpc->GetOwnerShare(1200000));
		Assert::AreEqual((__int64)916666 + (1100000 - 916666) * 50 / 100, pNpc->GetOwnerShare(1100000));
		Assert::AreEqual((__int64)0, pNpc->GetOwnerShare(0));
		Assert::AreEqual((__int64)0, pNpc->GetOwnerShare(-1));
		pNpc->m_pData->SetInt(NPCDATA_BUY_RATIO, 0);
		Assert::AreEqual((__int64)0, pNpc->GetOwnerShare(1200000));
		pNpc->m_pData->SetInt(NPCDATA_BUY_RATIO, 10);
		Assert::AreEqual((__int64)1000000, pNpc->GetOwnerShare(1000000));
		FreeNpc(pNpc);
	}

	TEST_METHOD(LandLookByOwnerAndLevel)
	{
		CNpc* pNpc = NewDynaNpc(47, OWNER_NONE);
		Assert::AreEqual((DWORD)98900, pNpc->GetShowLookFace());
		pNpc->m_pData->SetInt(NPCDATA_TYPE, 48);
		Assert::AreEqual((DWORD)99900, pNpc->GetShowLookFace());
		pNpc->m_pData->SetInt(NPCDATA_OWNERTYPE, OWNER_USER);
		Assert::AreEqual((DWORD)99910, pNpc->GetShowLookFace());
		pNpc->m_pData->SetInt(NPCDATA_TYPE, 47);
		Assert::AreEqual((DWORD)98910, pNpc->GetShowLookFace());
		pNpc->m_pData->SetInt(NPCDATA_DATA0, 1);
		const int setData1[]	= { 0, 1, 2, 5, 10 };
		const DWORD setLook47[]	= { 98000, 98000, 98010, 98040, 98090 };
		const DWORD setLook48[]	= { 99000, 99000, 99010, 99040, 99090 };
		for(int i = 0; i < 5; i++)
		{
			pNpc->m_pData->SetInt(NPCDATA_TYPE, 47);
			pNpc->m_pData->SetInt(NPCDATA_DATA1, setData1[i]);
			Assert::AreEqual(setLook47[i], pNpc->GetShowLookFace());
			pNpc->m_pData->SetInt(NPCDATA_TYPE, 48);
			Assert::AreEqual(setLook48[i], pNpc->GetShowLookFace());
		}
		FreeNpc(pNpc);
	}

	TEST_METHOD(LandLookFallsBackToTheLookFace)
	{
		CNpc* pNpc = NewDynaNpc(47, OWNER_USER);
		pNpc->m_pData->SetInt(NPCDATA_LOOKFACE, 1234);
		pNpc->m_pData->SetInt(NPCDATA_DATA0, 1);
		pNpc->m_pData->SetInt(NPCDATA_DATA1, 11);
		Assert::AreEqual((DWORD)1234, pNpc->GetShowLookFace());
		pNpc->m_pData->SetInt(NPCDATA_TYPE, 33);
		Assert::AreEqual((DWORD)1234, pNpc->GetShowLookFace());
		pNpc->m_pData->SetInt(NPCDATA_OWNERTYPE, OWNER_SYN);
		pNpc->m_pData->SetInt(NPCDATA_TYPE, 47);
		Assert::AreEqual((DWORD)1234, pNpc->GetShowLookFace());
		FreeNpc(pNpc);
	}

	TEST_METHOD(FamilyIncomeIsBoundToZeroAndTheMaximum)
	{
		CNpc* pNpc = NewDynaNpc(111, OWNER_NONE);
		pNpc->m_setIncome = CGameObjSet<CNpcIncomeData>::CreateNew(true);
		pNpc->m_setIncome->AddObj(NewIncomeRecord(5, 3, 100));
		pNpc->AddFamilyIncome(5, 23);
		Assert::AreEqual((__int64)123, pNpc->GetFamilyIncome(5));
		pNpc->AddFamilyIncome(5, -200);
		Assert::AreEqual((__int64)0, pNpc->GetFamilyIncome(5));
		pNpc->AddFamilyIncome(5, 0);
		Assert::AreEqual((__int64)0, pNpc->GetFamilyIncome(5));
		pNpc->AddFamilyIncome(5, _I64_MAX - 10);
		Assert::AreEqual(_I64_MAX - 10, pNpc->GetFamilyIncome(5));
		pNpc->AddFamilyIncome(5, 9);
		Assert::AreEqual(_I64_MAX - 1, pNpc->GetFamilyIncome(5));
		pNpc->AddFamilyIncome(5, 1);
		Assert::AreEqual(_I64_MAX, pNpc->GetFamilyIncome(5));
		pNpc->AddFamilyIncome(5, 1000);
		Assert::AreEqual(_I64_MAX, pNpc->GetFamilyIncome(5));
		Assert::AreEqual((__int64)0, pNpc->GetFamilyIncome(6));
		pNpc->m_pData->SetInt(NPCDATA_TYPE, 33);
		pNpc->AddFamilyIncome(5, -5);
		Assert::AreEqual((__int64)0, pNpc->GetFamilyIncome(5));
		pNpc->m_pData->SetInt(NPCDATA_TYPE, 111);
		Assert::AreEqual(_I64_MAX, pNpc->GetFamilyIncome(5));
		FreeNpc(pNpc);
	}

	TEST_METHOD(SecondsToTheNextSevenOClock)
	{
		CNpc* pNpc = NewDynaNpc(127, OWNER_NONE);
		for(int nTry = 0; nTry < 5; nTry++)
		{
			DWORD dwTime	= ::TimeGet(TIME_DAYTIME);
			DWORD dwSecs	= pNpc->GetSecsToNextReset();
			if(::TimeGet(TIME_DAYTIME) != dwTime)
				continue;
			DWORD dwNow		= (dwTime / 10000) * 3600 + (dwTime % 10000 / 100) * 60 + dwTime % 100;
			Assert::IsTrue(dwSecs >= 1 && dwSecs <= 86400);
			Assert::AreEqual((DWORD)(7 * 3600), (dwNow + dwSecs) % 86400);
			Assert::AreEqual(dwTime >= 70000, dwNow + dwSecs > 86400);
			break;
		}
		FreeNpc(pNpc);
	}
};
