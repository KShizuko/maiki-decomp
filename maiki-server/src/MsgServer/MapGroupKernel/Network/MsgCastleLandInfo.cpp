#include "AllMsg.h"
#include "MsgCastleLandInfo.h"
#include "MapGroup.h"
#include "GameMap.h"
#include "Npc.h"
#include "CastleMgr.h"
#include "Castle.h"
CMsgCastleLandInfo::CMsgCastleLandInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, 0x3DE);
}
CMsgCastleLandInfo::~CMsgCastleLandInfo()
{
}
BOOL CMsgCastleLandInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CASTLELANDINFO != this->GetType())
		return false;

	return true;
}
bool CMsgCastleLandInfo::Create(CNpc* pNpc)
{
	CHECKF(pNpc);

	m_pInfo->idOwner		= pNpc->GetInt(NPCDATA_OWNERID);
	m_pInfo->usOwnerType	= pNpc->GetInt(NPCDATA_OWNERTYPE);
	m_pInfo->dwInitialPrice	= pNpc->GetInt(NPCDATA_INITIAL_PRICE);
	__int64 i64Deposit		= pNpc->GetInt64(NPCDATA_DEPOSIT);
	m_pInfo->dwDepositLow	= (DWORD)i64Deposit;
	m_pInfo->dwDepositHigh	= (DWORD)(i64Deposit >> 32);
	__int64 i64Value		= pNpc->GetLandValue();
	m_pInfo->dwValueLow		= (DWORD)i64Value;
	m_pInfo->dwValueHigh	= (DWORD)(i64Value >> 32);
	__int64 i64Price		= pNpc->GetLandPrice();
	m_pInfo->dwPriceLow		= (DWORD)i64Price;
	m_pInfo->dwPriceHigh	= (DWORD)(i64Price >> 32);

	OBJID idCastle			= pNpc->GetInt(NPCDATA_DATA0);
	CCastle* pCastle		= CastleMgr()->QueryCastle(idCastle);
	LPCTSTR pszCastleName	= NULL;
	if(pCastle)
		pszCastleName		= pCastle->GetStr(CASTLEDATA_Name);

	m_StrPacker.AddString(pNpc->GetInt(NPCDATA_OWNERTYPE) ? pNpc->GetStr(NPCDATA_OWNER_NAME) : pNpc->GetStr(NPCDATA_DEFAULT_OWNER_NAME));
	if(pszCastleName)
	{
		char szCastleID[32];
		sprintf(szCastleID, "%u", idCastle);
		m_StrPacker.AddString(szCastleID);
		m_StrPacker.AddString(pszCastleName);
	}
	m_unMsgType	=_MSG_CASTLELANDINFO;
	m_unMsgSize	=0x22 + m_StrPacker.GetSize();
	return true;
}
void CMsgCastleLandInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgCastleLandInfo::Process");
}
