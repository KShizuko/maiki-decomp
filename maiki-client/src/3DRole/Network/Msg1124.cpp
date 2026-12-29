#include "AllMsg.h"
#include "Hero.h"

CMsg1124::CMsg1124()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1124::~CMsg1124()
{

}

BOOL CMsg1124::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1124 != this->GetType())
		return false;

	return true;
}

void CMsg1124::Process(void* pInfo)
{
	switch(m_pInfo->usAction)
	{
	case 0:
		{
			if (!g_objHero.SetTeamLastApply(m_pInfo->idPlayer, m_pInfo->szName))
				return;
			if (g_objHero.m_bAutoInvite)
			{
				g_objHero.TeamAcceptInvite();
				return;
			}
			if (g_objHero.SetTeamInvite(m_pInfo->idPlayer, m_pInfo->ucData15, m_pInfo->ucData16, m_pInfo->dwData0C,
										m_pInfo->dwData10, (UCHAR)(m_pInfo->ucData14 + 1), m_pInfo->szName))
				::PostCmd(CMD_NORMAL + 21, m_pInfo->sData18 / 100);
		}
		break;
	case 1:
		{
			g_objHero.ClearTeamMember();
			char szSyndicate[_MAX_NAMESIZE];
			sprintf(szSyndicate, "%s", g_objHero.GetSyndicate());
			char* pszName = (char*)g_objHero.GetName();
			UCHAR ucNobility = (UCHAR)g_objHero.GetNobilityRank();
			DWORD dwMaxLife = g_objHero.GetMaxLife();
			DWORD dwLife = g_objHero.GetData(1);
			TeamMemberInfo* pInfo = CTeam::CreateNewMemberInfo(pszName, g_objHero.GetID(), g_objHero.GetHead(), dwLife, dwMaxLife,
								g_objHero.GetLook(), (USHORT)g_objHero.GetProfession(), (USHORT)g_objHero.GetLev(), m_pInfo->dwData0C,
								szSyndicate, ucNobility);
			g_objHero.AddTeamMember(pInfo);
			g_objHero.SetTeamData17C0(m_pInfo->dwData0C);
			CMagic* pMagic = g_objHero.GetTeamSkillByIndex(0);
			if (pMagic)
				g_objHero.SetTeamDataE4(pMagic->GetIDType(), (UCHAR)(pMagic->GetLevel() + 1));
			::PostCmd(CMD_NORMAL + 20, 1);
		}
		break;
	case 2:
		g_objHero.QueryTeamSearch()->SetInviterName(m_pInfo->szName);
		::PostCmd(CMD_NORMAL + 462, m_pInfo->idPlayer);
		break;
	case 3:
		g_objHero.QueryTeamSearch()->SetApplicantName(m_pInfo->szName);
		::PostCmd(CMD_NORMAL + 463, m_pInfo->idPlayer);
		break;
	}
}
