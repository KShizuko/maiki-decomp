#include <afx.h>
#include "CppUnitTest.h"
#include "define.h"
#include "protocol.h"
#include "I_Shell.h"
#include "I_Role.h"
#include "GameObj.h"
#include "T_SingleMap2.h"
#include "NetMsg.h"
#include "NpcWorld.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

long	s_nDatabaseTimeSum	= 0;

TEST_CLASS(NpcKernelHeaderTests)
{
public:
	TEST_METHOD(NpcPacketsRoundTrip)
	{
		char buf[1024];
		const char body[] = "abcd";
		Assert::AreEqual(12, UniteNpcPacket(buf, sizeof(buf), 1010, body, 4, 400123));
		Assert::AreEqual(12, (int)*(unsigned short*)buf);
		Assert::AreEqual(1010, (int)*(unsigned short*)(buf + 2));
		Assert::AreEqual(400123ul, *(unsigned long*)(buf + 4));
		OBJID idPacket = 0, idNpc = 0;
		char* pMsg = NULL;
		int nSize = 0;
		Assert::AreEqual(12, SplitNpcPacket(buf, sizeof(buf), &idPacket, &pMsg, &nSize, &idNpc));
		Assert::AreEqual(1010ul, idPacket);
		Assert::AreEqual(4, nSize);
		Assert::AreEqual(400123ul, idNpc);
		Assert::AreEqual(0, memcmp(pMsg, body, 4));
		*(unsigned short*)buf = 0x401;
		Assert::AreEqual(0, SplitNpcPacket(buf, 0x500, &idPacket, &pMsg, &nSize, &idNpc));
		Assert::AreEqual(0, UniteNpcPacket(buf, 11, 1010, body, 4, 1));
	}

	TEST_METHOD(ObjectTypes)
	{
		Assert::AreEqual(0x100001, (int)OBJ_USER);
		Assert::AreEqual(0x100004, (int)OBJ_ITEM);
		Assert::AreEqual(0x100008, (int)OBJ_MAP);
		Assert::AreEqual(0x100040, (int)OBJ_NPC);
		Assert::AreEqual(0x100040, (int)GUID_OF(CNpc));
		Assert::AreEqual(0x1800000, (int)OBJ_NPCGEN);
		Assert::AreEqual(0x1810000, (int)OBJ_NPCTYPE);
		Assert::AreEqual(0x1820000, (int)OBJ_AGENT);
		Assert::AreEqual(0x1820000, (int)GUID_OF(CAgent));
	}

	TEST_METHOD(GameObjType)
	{
		struct CTestObj : public CGameObj {} obj;
		obj.SetObjType(OBJ_MAP);
		Assert::AreEqual((int)OBJ_MAP, obj.GetObjType());
	}
};

#include "NpcType.h"

struct CFakeTypeRecord : public IRecord
{
	virtual void	Release()						{ delete this; }
	virtual UINT	LoadUInt	(LPCTSTR szField)	{ return strcmp(szField, "id") == 0 ? 5 : 0; }
};
struct CFakeTypeRecordset : public IRecordset
{
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)			{ return new CFakeTypeRecord; }
	virtual void		Release()								{}
};

TEST_CLASS(NpcTypeTests)
{
public:
	TEST_METHOD(ATypeFromItsRow)
	{
		CNpcType* pType = new CNpcType;
		Assert::AreEqual(0x1810000, pType->GetObjType());
		CFakeTypeRecordset set;
		Assert::IsTrue(pType->Create(&set));
		Assert::AreEqual((OBJID)5, pType->GetID());
		delete pType;
	}
};

#include "ItemType.h"

struct CFakeItemTypeRecord : public IRecord
{
	CFakeItemTypeRecord(OBJID id, int nRange) : m_id(id), m_nRange(nRange)	{}
	virtual void	Release()								{ delete this; }
	virtual int		GetInt(int nIdx)						{ return nIdx == ITEMTYPEDATA_ID_ ? (int)m_id : (nIdx == ITEMTYPEDATA_ATKRANGE ? m_nRange : 0); }
	OBJID	m_id;
	int		m_nRange;
};
struct CFakeItemTypeRecordset : public IRecordset
{
	CFakeItemTypeRecordset() : m_nRow(0), m_nReleased(0), m_idAsked(0)	{}
	virtual IRecord*	CreateNewConstRecord(DWORD idNewKey)	{ m_idAsked = idNewKey; return m_nRow == 0 ? new CFakeItemTypeRecord(3, 2) : new CFakeItemTypeRecord(7, 9); }
	virtual UINT		RecordCount()							{ return 2; }
	virtual bool		MoveNext()								{ m_nRow++; return m_nRow < 2; }
	virtual void		Release()								{ m_nReleased++; }
	int		m_nRow;
	int		m_nReleased;
	DWORD	m_idAsked;
};
struct CFakeItemTypeDb : public IDatabase
{
	CFakeItemTypeDb() : m_bNoEmpty(true)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return &m_set; }
	char					m_szSQL[1024];
	bool					m_bNoEmpty;
	CFakeItemTypeRecordset	m_set;
};

TEST_CLASS(ItemTypeTests)
{
public:
	TEST_METHOD(TheTypesByTheirKeys)
	{
		CFakeItemTypeDb db;
		CItemType* pType = CItemType::CreateNew();
		Assert::IsTrue(pType->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_itemtype", db.m_szSQL);
		Assert::IsFalse(db.m_bNoEmpty);
		Assert::AreEqual((DWORD)NEWKEY_NONE, db.m_set.m_idAsked);
		Assert::AreEqual(1, db.m_set.m_nReleased);
		CItemTypeData* p = pType->QueryItemType(7);
		Assert::IsNotNull(p);
		Assert::AreEqual((OBJID)7, p->GetID());
		Assert::AreEqual(9, p->GetInt(ITEMTYPEDATA_ATKRANGE));
		Assert::AreEqual((OBJID)3, pType->QueryItemType(3)->GetKey());
		Assert::IsNull(pType->QueryItemType(5));
		pType->Release();
	}
};

static CItem* TestItem(int nType, OBJID id = 7, int nPosition = 50)
{
	ItemInfoStruct info;
	memset(&info, 0, sizeof(info));
	info[ITEMDATA_ID_]		= id;
	info[ITEMDATA_TYPE]		= nType;
	info[ITEMDATA_POSITION]	= nPosition;
	CItem* pItem = CItem::CreateNew();
	Assert::IsTrue(pItem->Create(&info));
	return pItem;
}

TEST_CLASS(ItemTests)
{
public:
	TEST_METHOD(ARecordCopied)
	{
		CItem* pItem = TestItem(410123, 42);
		Assert::AreEqual((OBJID)42, pItem->GetID());
		Assert::AreEqual(410123, pItem->GetInt(ITEMDATA_TYPE));
		pItem->ReleaseByOwner();
	}

	TEST_METHOD(SortByTheTypesDigits)
	{
		int set[][2] = { {1000000, ITEMSORT_EXPEND}, {111000, ITEMSORT_HELMET}, {120000, ITEMSORT_NECKLACE}, {130000, ITEMSORT_ARMOR},
						 {150000, ITEMSORT_RING}, {160000, ITEMSORT_SHOES}, {140000, ITEMSORT_INVALID}, {410000, ITEMSORT_WEAPON1},
						 {500000, ITEMSORT_WEAPON2}, {700000, ITEMSORT_OTHER}, {900000, ITEMSORT_SHIELD}, {300000, ITEMSORT_INVALID} };
		for(int i = 0; i < sizeof(set)/sizeof(set[0]); i++)
		{
			CItem* pItem = TestItem(set[i][0]);
			Assert::AreEqual(set[i][1], pItem->GetItemSort());
			pItem->ReleaseByOwner();
		}
	}

	TEST_METHOD(MedicineIsSortAndTypeZero)
	{
		CItem* pItem = TestItem(1000000);
		Assert::IsTrue(pItem->IsMedicine());
		pItem->ReleaseByOwner();
		pItem = TestItem(1010000);
		Assert::IsFalse(pItem->IsMedicine());
		pItem->ReleaseByOwner();
		pItem = TestItem(1009999);
		Assert::IsTrue(pItem->IsMedicine());
		pItem->ReleaseByOwner();
		pItem = TestItem(410000);
		Assert::IsFalse(pItem->IsMedicine());
		pItem->ReleaseByOwner();
	}

	TEST_METHOD(UpdateKeepsIdAndPosition)
	{
		CItem* pItem = TestItem(410123, 7, 4);
		ItemInfoStruct info;
		memset(&info, 0, sizeof(info));
		info[ITEMDATA_ID_]		= 7;
		info[ITEMDATA_TYPE]		= 410124;
		info[ITEMDATA_POSITION]	= 4;
		Assert::IsTrue(pItem->UpdateInfo(&info));
		Assert::AreEqual(410124, pItem->GetInt(ITEMDATA_TYPE));
		pItem->ReleaseByOwner();
	}
};

#include "ItemPack.h"

TEST_CLASS(ItemPackTests)
{
public:
	TEST_METHOD(AnEmptyPack)
	{
		CItemPack* pPack = CItemPack::CreateNew();
		for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPBEGIN + MAX_EQUIPSIZE; i++)
			Assert::IsNull(pPack->GetEquipItem(i));
		Assert::IsFalse(pPack->IsItemFull());
		Assert::AreEqual(1, pPack->GetWeaponRange());
		pPack->Release();
	}

	TEST_METHOD(ItemsMoveBetweenPackAndSlots)
	{
		CItemPack* pPack = CItemPack::CreateNew();
		CItem* pItem = TestItem(410123, 7, ITEMPOSITION_BACKPACK);
		Assert::IsTrue(pPack->AddItem(pItem));
		Assert::IsTrue(pItem == pPack->FindItem(7));

		pPack->EquipItem(7, ITEMPOSITION_WEAPONR);
		Assert::IsTrue(pItem == pPack->GetEquipItem(ITEMPOSITION_WEAPONR));
		Assert::AreEqual(ITEMPOSITION_WEAPONR, pItem->GetInt(ITEMDATA_POSITION));
		Assert::IsNull(pPack->FindItem(7));

		pPack->UnequipItem(7, ITEMPOSITION_WEAPONR);
		Assert::IsNull(pPack->GetEquipItem(ITEMPOSITION_WEAPONR));
		Assert::AreEqual(ITEMPOSITION_BACKPACK, pItem->GetInt(ITEMDATA_POSITION));
		Assert::IsTrue(pItem == pPack->FindItem(7));

		pPack->SetItemAmount(7, 3);
		Assert::AreEqual(3, pItem->GetInt(ITEMDATA_AMOUNT));

		pPack->DropItem(7);
		Assert::IsNull(pPack->FindItem(7));
		pPack->Release();
	}

	TEST_METHOD(EquipAndMedicine)
	{
		CItemPack* pPack = CItemPack::CreateNew();
		CItem* pSword = TestItem(410123, 8, ITEMPOSITION_WEAPONR);
		Assert::IsTrue(pPack->AddEquip(pSword));
		Assert::IsTrue(pSword == pPack->GetEquipItem(ITEMPOSITION_WEAPONR));
		Assert::IsNull(pPack->FindItemByType(0));
		CItem* pPotion = TestItem(1000000, 9, ITEMPOSITION_BACKPACK);
		Assert::IsTrue(pPack->AddItem(pPotion));
		Assert::IsTrue(pPotion == pPack->FindItemByType(12345));
		pPack->Release();
	}
};

#include "DynaNpcGen.h"

struct CTestGenerator : public IGenerator
{
	virtual int		GetWidth()		{ return 10; }
	virtual int		GetHeight()		{ return 6; }
	virtual int		GetPosX()		{ return 100; }
	virtual int		GetPosY()		{ return 200; }
};

TEST_CLASS(DynaNpcGenTests)
{
public:
	TEST_METHOD(ARegionAroundThePoint)
	{
		CTestGenerator gen;
		CDynaNpcGen* pGen = CDynaNpcGen::CreateNew(&gen, 1000, 8, 2);
		IGenerator* pI = pGen;
		Assert::AreEqual(3, pI->GetPosX());
		Assert::AreEqual(2, pI->GetPosY());
		Assert::AreEqual(10, pI->GetWidth());
		Assert::AreEqual(6, pI->GetHeight());
		Assert::AreEqual((OBJID)1234567890, pI->GetID());
		POINT pos = pI->GetCenter();
		Assert::AreEqual(8, (int)pos.x);
		Assert::AreEqual(5, (int)pos.y);
		Assert::IsTrue(pI->IsInRegion(3, 2));
		Assert::IsFalse(pI->IsInRegion(13, 2));
		pI->Release();
	}
};

TEST_CLASS(GameBlockTests)
{
public:
	TEST_METHOD(TwoSetsMadeOnce)
	{
		CGameBlock* pBlock = CGameBlock::CreateNew();
		Assert::IsNull(pBlock->QueryUserSet());
		Assert::IsNull(pBlock->QueryNpcSet());
		Assert::IsTrue(pBlock->IsDormancy());
		Assert::IsTrue(pBlock->Create());
		IUserSet* pUsers = pBlock->QueryUserSet();
		Assert::IsNotNull(pUsers);
		Assert::IsNotNull(pBlock->QueryNpcSet());
		Assert::IsTrue(pBlock->Create());
		Assert::IsTrue(pUsers == pBlock->QueryUserSet());
		Assert::AreEqual(0, pUsers->GetAmount());
		pBlock->Release();
	}
};

#include "MagicType.h"
#include "Global.h"
extern IMagicTrackSet*	g_setMagicTrack;

struct CFakeRowRecord : public IRecord
{
	CFakeRowRecord(const int* pRow, int nCols) : m_nCols(nCols)	{ memcpy(m_row, pRow, nCols * sizeof(int)); }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return nIdx < m_nCols ? m_row[nIdx] : 0; }
	int		m_row[48];
	int		m_nCols;
};
struct CFakeRowSet : public IRecordset
{
	CFakeRowSet(const int (*pRows)[48], int nRows, int nCols) : m_pRows(pRows), m_nRows(nRows), m_nCols(nCols), m_nRow(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return new CFakeRowRecord(m_pRows[m_nRow], m_nCols); }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	virtual void		Release()							{}
	const int (*m_pRows)[48];
	int		m_nRows, m_nCols, m_nRow;
};
struct CFakeRowDb : public IDatabase
{
	CFakeRowDb(CFakeRowSet* pSet) : m_pSet(pSet)	{}
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ return m_pSet; }
	CFakeRowSet*	m_pSet;
};

TEST_CLASS(MagicTypeTests)
{
public:
	TEST_METHOD(TheChainsFollowed)
	{
		static const int setTrack[2][48] = { { 11, 12, 3, 2, 1, 100, 50, 300 }, { 12, 0, 4, 1, 0, 101, 60, 400 } };
		CFakeRowSet resTrack(setTrack, 2, 8);
		CFakeRowDb dbTrack(&resTrack);
		g_setMagicTrack = CMagicTrackSet::CreateNew(true);
		Assert::IsTrue(g_setMagicTrack->Create("SELECT * FROM cq_track", &dbTrack));

		static int setMagic[1][48];
		setMagic[0][MAGICTYPEDATA_ID_] = 5;
		setMagic[0][MAGICTYPEDATA_TRACK_ID] = 11;
		CFakeRowSet resMagic(setMagic, 1, 48);
		CMagicTypeData* pType = CMagicTypeData::CreateNew();
		Assert::IsTrue(pType->Create(&resMagic));
		Assert::AreEqual((OBJID)5, pType->GetID());
		Assert::AreEqual(2, pType->GetSTrackAmount());
		Assert::AreEqual(0, pType->GetTTrackAmount());
		const ST_TRACK& t0 = pType->GetSTrackByIndex(0);
		Assert::AreEqual(3, (int)t0.ucDir);
		Assert::AreEqual(2, (int)t0.ucStep);
		Assert::AreEqual(1, (int)t0.ucAlt);
		Assert::AreEqual((OBJID)100, t0.idAction);
		Assert::AreEqual(50, t0.nPower);
		Assert::AreEqual(300, t0.nApplyMS);
		Assert::AreEqual(4, (int)pType->GetSTrackByIndex(1).ucDir);
		pType->ReleaseByOwner();

		CGlobal global;
		global.Release();
		Assert::IsNull(g_setMagicTrack);
	}
};

TEST_CLASS(GameLogicFuncTests)
{
public:
	TEST_METHOD(EffectNIsBitNMinusOne)
	{
		EFFECT_SET set;
		memset(&set, 0, sizeof(set));
		set.setBit[0] = 0x00000002;
		set.setBit[1] = 0x80000000;
		set.setBit[2] = 0x00000020;
		Assert::IsTrue(TestEffect(set, KEEPEFFECT_DIE));
		Assert::IsFalse(TestEffect(set, 1));
		Assert::IsFalse(TestEffect(set, 3));
		Assert::IsTrue(TestEffect(set, 64));
		Assert::IsTrue(TestEffect(set, KEEPEFFECT_EFFECT70));
		Assert::IsFalse(TestEffect(set, 127));
	}

	TEST_METHOD(StatusesToEffects)
	{
		int set[][2] = { {1, 2}, {2, 5}, {3, 9}, {4, 1}, {9, 4}, {13, 21}, {19, 21}, {109, 21}, {24, 14}, {26, 14}, {27, 11},
						 {60, 3}, {101, 47}, {106, 52}, {110, 52}, {120, 58}, {158, 61}, {175, 65}, {0, 0}, {5, 0}, {176, 0}, {-1, 0} };
		for(int i = 0; i < sizeof(set)/sizeof(set[0]); i++)
			Assert::AreEqual(set[i][1], GetEffectByStatus(set[i][0]));
	}
};

#include "SynManager.h"

struct CFakeSynRow : public IRecordset
{
	virtual int		GetInt(int nIdx)
	{
		switch(nIdx)
		{
		case SYNDATA_ID:			return 7;
		case SYNDATA_FEALTY:		return 3;
		case SYNDATA_ALLY0:			return 21;
		case SYNDATA_ALLY0 + 2:		return 22;
		case SYNDATA_ENEMY0 + 1:	return 31;
		}
		return 0;
	}
};

TEST_CLASS(SynManagerTests)
{
public:
	TEST_METHOD(ASyndicateFromItsRow)
	{
		CFakeSynRow row;
		CSyndicate* pSyn = CSyndicate::CreateNew();
		Assert::IsTrue(pSyn->Create(&row));
		Assert::AreEqual((OBJID)7, pSyn->GetID());
		Assert::AreEqual(2, (int)pSyn->QueryAllySet()->size());
		Assert::AreEqual((OBJID)22, (*pSyn->QueryAllySet())[1]);
		Assert::AreEqual(1, (int)pSyn->QueryEnemySet()->size());
		Assert::AreEqual((OBJID)31, (*pSyn->QueryEnemySet())[0]);
		pSyn->ReleaseByOwner();
	}
};

#include "Team.h"

struct CTeamAccess : public CTeam { static int (CTeam::*Amount())() { return &CTeamAccess::GetMemberAmount; } };

TEST_CLASS(TeamTests)
{
public:
	static TeamMemberInfo Member(OBJID id)
	{
		TeamMemberInfo info;
		memset(&info, 0, sizeof(info));
		info.id	= id;
		return info;
	}

	TEST_METHOD(MembersAddedAndRemoved)
	{
		CTeam* pTeam = CTeam::CreateNew();
		Assert::IsTrue(pTeam->Create(NULL) != FALSE);
		Assert::AreEqual(0, (pTeam->*CTeamAccess::Amount())());

		TeamMemberInfo set[3] = { Member(1001), Member(1002), Member(1003) };
		Assert::IsTrue(pTeam->AddMember(3, set));
		Assert::AreEqual(3, (pTeam->*CTeamAccess::Amount())());
		Assert::AreEqual((OBJID)1001, pTeam->GetLeaderID());

		Assert::IsTrue(pTeam->DelMember(1001) != FALSE);
		Assert::IsTrue(pTeam->DelMember(1001) == FALSE);
		Assert::AreEqual(2, (pTeam->*CTeamAccess::Amount())());
		Assert::AreEqual((OBJID)1002, pTeam->GetLeaderID());

		Assert::IsTrue(pTeam->Create(NULL) != FALSE);
		Assert::AreEqual(0, (pTeam->*CTeamAccess::Amount())());
		pTeam->Release();
	}
};

#include "BeautyManager.h"
#include "RoleInfoManager.h"

TEST_CLASS(BeautyCircleTests)
{
public:
	TEST_METHOD(PointsOnTheCircle)
	{
		POINT posCenter = { 100, 100 };
		POINT pos = { 0, 0 };
		Assert::IsTrue(GetCirclePos(posCenter, 5, 0, 4, &pos));
		Assert::AreEqual(5L, pos.x);	Assert::AreEqual(0L, pos.y);
		Assert::IsTrue(GetCirclePos(posCenter, 5, 1, 4, &pos));
		Assert::AreEqual(0L, pos.x);	Assert::AreEqual(4L, pos.y);
		Assert::IsTrue(GetCirclePos(posCenter, 10, 3, 6, &pos));
		Assert::AreEqual(-9L, pos.x);	Assert::AreEqual(0L, pos.y);
	}
};

TEST_CLASS(RoleInfoManagerTests)
{
public:
	TEST_METHOD(AskedIdsKeptUntilErased)
	{
		CRoleInfoManager* pMgr = new CRoleInfoManager;
		Assert::IsFalse(pMgr->Find(1000001));
		pMgr->Insert(1000001);
		pMgr->Insert(1000001);
		Assert::IsTrue(pMgr->Find(1000001));
		Assert::IsFalse(pMgr->Find(1000002));
		pMgr->Erase(1000001);
		Assert::IsFalse(pMgr->Find(1000001));
		pMgr->Release();
	}
};

#include "MsgTalk.h"
#include "..\shared\talk_answer_ok.h"

TEST_CLASS(MsgTalkTests)
{
public:
	TEST_METHOD(AnswerOkAsTheWorldBuildsIt)
	{
		CMsgTalk msg;
		Assert::IsTrue(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, REPLAY_OK_STR, NULL, 0x00FFFFFF, _TXTATR_ENTRANCE) != FALSE);
		Assert::AreEqual((OBJID)_MSG_TALK, msg.GetType());
		Assert::AreEqual(TALK_ANSWER_OK_SIZE, msg.GetSize());
		const unsigned char* pBody = (const unsigned char*)msg.GetBuf();
		for(int i = 0; i < TALK_ANSWER_OK_SIZE; i++)
		{
			if(i >= TALK_ANSWER_OK_TIME_AT && i < TALK_ANSWER_OK_TIME_AT + 4)
				continue;
			if(i >= TALK_ANSWER_OK_ITEM_AT && i < TALK_ANSWER_OK_ITEM_AT + 4)
			{
				Assert::AreEqual(0, (int)pBody[i]);
				continue;
			}
			Assert::AreEqual((int)TALK_ANSWER_OK_BODY[i], (int)pBody[i]);
		}
	}
};
