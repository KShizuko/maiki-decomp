#include "AllMsg.h"
#include "Hero.h"
#include "ImgNumCounter.h"

CMsg1127::CMsg1127()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1127::~CMsg1127()
{

}

BOOL CMsg1127::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1127 != this->GetType())
		return false;

	return true;
}

void CMsg1127::Process(void* pInfo)
{
	if (g_objHero.GetID() != m_pInfo->idUser)
		return;
	DWORD dwEnd = ::TimeGet() + m_pInfo->dwSeconds * 1000;
	__int64 i64Key = ((__int64)m_pInfo->dwKeyHigh << 32) | (__int64)(int)m_pInfo->dwKeyLow;
	CRoleStatus statusKey(i64Key);
	statusKey.i64Low = ((__int64)m_pInfo->dwKey2High << 32) | (__int64)(int)m_pInfo->dwKey2Low;
	if ((i64Key & USERSTATUS_FRENZY2) == USERSTATUS_FRENZY2)
	{
		g_objHero.SetData63EC(m_pInfo->dwSeconds * 1000);
	}
	g_objHero.SetMap1238(statusKey, CHero::HeroMapValue(dwEnd, m_pInfo->dwData0C));
	if ((i64Key & USERSTATUS_PK_PROTECT) != 0)
	{
		if (!g_objHero.IsDead() && !g_objHero.TestStatus(USERSTATUS_GHOST))
		{
			int nSecs = (int)m_pInfo->dwSeconds - (int)::ServerSecond();
			if (nSecs > 0)
			{
				g_objImgNumCounter.Start(nSecs, -1, 1000, -1);
				::PostCmd(CMD_NORMAL + 609, 0);
			}
		}
	}
}
