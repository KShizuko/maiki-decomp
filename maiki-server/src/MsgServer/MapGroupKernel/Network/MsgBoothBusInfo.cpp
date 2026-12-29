#include "AllMsg.h"
#include "MapGroup.h"
#include "GameMap.h"
#include "Npc.h"
#include "MsgBoothBusInfo.h"
CMsgBoothBusInfo::CMsgBoothBusInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, 0x3E0);
}

CMsgBoothBusInfo::~CMsgBoothBusInfo()		{}
BOOL CMsgBoothBusInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	ASSERT(!"CMsgBoothBusInfo::Create");
	return false;
}

bool CMsgBoothBusInfo::Create(CNpc* pNpc)
{
	m_pInfo->idOwner		= pNpc->GetInt(NPCDATA_OWNERID);
	m_pInfo->usOwnerType	= pNpc->GetInt(NPCDATA_OWNERTYPE);
	m_pInfo->dwIncome		= pNpc->GetInt(NPCDATA_INCOME_VALUE);
	m_pInfo->dwInitialPrice	= pNpc->GetInt(NPCDATA_INITIAL_PRICE);
	m_pInfo->i64Value		= pNpc->GetBusValue();
	m_pInfo->i64Price		= pNpc->GetBusPrice();
	m_pInfo->usData0		= pNpc->GetInt(NPCDATA_DATA0);
	m_StrPacker.AddString(pNpc->GetInt(NPCDATA_OWNERTYPE) ? pNpc->GetStr(NPCDATA_OWNER_NAME) : pNpc->GetStr(NPCDATA_DEFAULT_OWNER_NAME));

	m_unMsgType	=_MSG_BOOTHBUSINFO;
	m_unMsgSize	=0x20 + m_StrPacker.GetSize();
	return true;
}

void CMsgBoothBusInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgBoothBusInfo::Process");
}
