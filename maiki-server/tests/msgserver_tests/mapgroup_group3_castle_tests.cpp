#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "CastleItem.h"
#include "GameMap.h"
#include "BetOutside.h"
#include "MsgBetOutside.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
struct CCastleItemLayout : CCastleItem { using CCastleItem::m_pData; };
struct CBetLayout : CBet { using CBet::m_idUser; using CBet::m_idType; using CBet::m_nMoney; };
struct CNpcBetLayout : CNpcBet { using CNpcBet::m_nState; using CNpcBet::m_setPlayer; using CNpcBet::m_setBet; using CNpcBet::m_nCountDown;
		using CNpcBet::m_aDice; using CNpcBet::m_idProcess; using CNpcBet::m_pOwner; typedef CNpcBet::PLAYER_SET PLAYERS; };
struct CMsgBODiceLayout : CMsgBODice { typedef CMsgBODice::MSG_Info INFO; using CMsgBODice::m_pInfo; };
static_assert(sizeof(CCastleItem) == 4 && offsetof(CCastleItemLayout, m_pData) == 0 && sizeof(CGameCastleItemData) == 0x0C, "");
static_assert(sizeof(CBet) == 0x0C && offsetof(CBetLayout, m_idUser) == 0 && offsetof(CBetLayout, m_idType) == 4 && offsetof(CBetLayout, m_nMoney) == 8, "");
static_assert(offsetof(CNpcBetLayout, m_nState) == 0 && offsetof(CNpcBetLayout, m_setPlayer) == 4 && sizeof(CNpcBetLayout::PLAYERS) == 0x14, "");
static_assert(offsetof(CNpcBetLayout, m_setBet) == 0x18 && offsetof(CNpcBetLayout, m_nCountDown) == 0x1C && offsetof(CNpcBetLayout, m_aDice) == 0x20
		&& offsetof(CNpcBetLayout, m_idProcess) == 0x24 && offsetof(CNpcBetLayout, m_pOwner) == 0x28 && sizeof(CNpcBet) == 0x40, "");
static_assert(offsetof(CMsgBODiceLayout::INFO, ucAction) == 0 && offsetof(CMsgBODiceLayout::INFO, ucAmount) == 1
		&& offsetof(CMsgBODiceLayout::INFO, idDiceNpc) == 4 && offsetof(CMsgBODiceLayout::INFO, Data) == 8
		&& sizeof(CMsgBODiceLayout::INFO) == 0x10 && sizeof(((CMsgBODiceLayout::INFO*)0)->Data) == 8
		&& offsetof(CMsgBODiceLayout, m_pInfo) == 0x41C, "");
#endif

struct CCastleFakeRecord : public IRecord
{
	CCastleFakeRecord(const int* pRow)						{ memcpy(m_row, pRow, sizeof(m_row)); s_nLive++; }
	virtual ~CCastleFakeRecord()							{ s_nLive--; }
	virtual void	Release()								{ s_nReleased++; delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	virtual bool	UpdateRecord(bool bFlag)				{ s_nUpdated++; return true; }
	int		m_row[7];
	static int		s_nLive;
	static int		s_nReleased;
	static int		s_nUpdated;
};
int		CCastleFakeRecord::s_nLive		= 0;
int		CCastleFakeRecord::s_nReleased	= 0;
int		CCastleFakeRecord::s_nUpdated	= 0;

struct CCastleFakeRecordset : public IRecordset
{
	CCastleFakeRecordset(const int* pRow) : m_pRow(pRow), m_nCreated(0)		{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ m_nCreated++; return new CCastleFakeRecord(m_pRow); }
	virtual void		Release()							{}
	const int*	m_pRow;
	int			m_nCreated;
};

TEST_CLASS(MapGroupGroup3CastleTests)
{
public:
	TEST_METHOD(CastleItemLoadsItsRowAndReadsIt)
	{
		static const int row[7] = { 41, 1002, 30007, 120, 130, 5, 1 };
		CCastleFakeRecordset res(row);
		CCastleItem* pItem = new CCastleItem;
		Assert::IsTrue(pItem->CreateByRes(&res));
		Assert::AreEqual(1, res.m_nCreated);
		Assert::AreEqual((OBJID)41, pItem->GetID());
		Assert::AreEqual(1002, pItem->GetInt(CASTLEITEMDATA_MAPID));
		Assert::AreEqual(130, pItem->GetInt(CASTLEITEMDATA_POSY));
		Assert::AreEqual(3u, pItem->GetBuildKind());
		pItem->Release();

		static const int rowNeg[7] = { 42, 1002, -1 };
		CCastleFakeRecordset resNeg(rowNeg);
		pItem = new CCastleItem;
		Assert::IsTrue(pItem->CreateByRes(&resNeg));
		Assert::AreEqual(0xFFFFFFFFu / 10000u, pItem->GetBuildKind());
		pItem->Release();
	}

	TEST_METHOD(CastleItemUpdatesAndReleasesItsRecordOnDestruction)
	{
		static const int row[7] = { 43, 1002, 10001 };
		CCastleFakeRecordset res(row);
		int nLive = CCastleFakeRecord::s_nLive, nReleased = CCastleFakeRecord::s_nReleased, nUpdated = CCastleFakeRecord::s_nUpdated;
		CCastleItem* pItem = new CCastleItem;
		Assert::IsTrue(pItem->CreateByRes(&res));
		Assert::AreEqual(nLive + 1, CCastleFakeRecord::s_nLive);
		pItem->Release();
		Assert::AreEqual(nUpdated + 1, CCastleFakeRecord::s_nUpdated);
		Assert::AreEqual(nReleased + 1, CCastleFakeRecord::s_nReleased);
		Assert::AreEqual(nLive, CCastleFakeRecord::s_nLive);

		pItem = new CCastleItem;
		pItem->Release();
		Assert::AreEqual(nUpdated + 1, CCastleFakeRecord::s_nUpdated);
		Assert::AreEqual(nReleased + 1, CCastleFakeRecord::s_nReleased);
	}

	TEST_METHOD(BetTypesSpanTwentyTwo)
	{
		Assert::AreEqual(22, (int)CBet::DICE_VALUE_ALL);
		Assert::AreEqual(22, (int)CBet::DICE_VALUE_END);
		Assert::AreEqual(8, (int)CBet::DICE_VALUE_4);
		Assert::AreEqual(1800, BOSTAT_SECS);
	}
};
