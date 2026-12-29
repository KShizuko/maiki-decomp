#include "AllMsg.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"

CMsgTeamMember::CMsgTeamMember()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
}

CMsgTeamMember::~CMsgTeamMember()
{

}

BOOL CMsgTeamMember::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	if((unsigned short)dwMsgSize != GetSize(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TEAMMEMBER != GetType(pbufMsg, dwMsgSize))
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}
void CMsgTeamMember::Process(void* pInfo)
{
	if(m_pInfo->ucAction == _MSG_TEAMMEMBER_ACTION3)
	{	g_objHero.QueryTeamSearch()->ClearMember();
		for(int i = 0; i < m_pInfo->ucAmount; i++)
		{
			TeamSearchMemberInfo* pInfo = new (std::nothrow) TeamSearchMemberInfo;
			MYASSERT(pInfo);
			pInfo->dwFace = m_pInfo->setMember[i].dwFace/10000%1000;
			pInfo->dwLook = m_pInfo->setMember[i].dwFace%1000;
			pInfo->id = m_pInfo->setMember[i].id;
			strcpy(pInfo->szName, m_pInfo->setMember[i].szName);
			pInfo->usData20 = m_pInfo->setMember[i].usData1C;
			pInfo->usData22 = m_pInfo->setMember[i].usData1E;
			pInfo->ucNobility = m_pInfo->setMember[i].ucNobility;
			strcpy(pInfo->szData24, m_pInfo->setMember[i].szData20);
			const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(pInfo->ucNobility);
			if(pTitle)
				strncpy(pInfo->szNobility, pTitle->strText[0].c_str(), 15);
			else
				strncpy(pInfo->szNobility, GameDataSetQuery()->GetStr(10550), 15);
			DWORD dwSecond = ::TimeGetSecond();
			pInfo->dwData38 = (dwSecond >= m_pInfo->setMember[i].dwData34) ? m_pInfo->setMember[i].dwData34 : ::TimeGetSecond();
			g_objHero.QueryTeamSearch()->AddMember(pInfo);
		}
		::PostCmd(CMD_NORMAL + 461, 0);
		return;
	}

	if(m_pInfo->ucAction == _MSG_TEAMMEMBER_DROP_ADDMEMBER)
		g_objHero.ClearTeamMember();
	else if(m_pInfo->ucAction == _MSG_TEAMMEMBER_ADDMEMBER)
	{
		OBJID idStr;
		if(strcmp(g_objHero.GetMate(), m_pInfo->setMember[0].szName) == 0)
		{
			if(g_objHero.IsTeamLeader())
				idStr = (g_objHero.GetSex() == 2) ? 0xEF18 : 0xEF19;
			else
				idStr = (g_objHero.GetSex() == 2) ? 0xEF1A : 0xEF1B;
		}
		else if(g_objHero.GetFriend(m_pInfo->setMember[0].id, 0))
			idStr = g_objHero.IsTeamLeader() ? 0xEF1C : 0xEF1D;
		else if(g_objHero.GetEnemy(m_pInfo->setMember[0].id))
			idStr = g_objHero.IsTeamLeader() ? 0xEF1E : 0xEF1F;
		else
			idStr = g_objHero.IsTeamLeader() ? 0xEF20 : 0xEF21;
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idStr), m_pInfo->setMember[0].szName);
		::PostCmd(CMD_NORMAL + 179, 0x1E);
	}
	else if(m_pInfo->ucAction == _MSG_TEAMMEMBER_ACTION2)
	{
		if(g_objHero.m_objTeam.GetMemberInfoAmount() == 0)
		{
			::PostCmd(CMD_NORMAL + 20, 3);
			g_objHero.SetTeamData17C0(m_pInfo->setMember[0].dwData34);
		}
		else if(g_objHero.GetTeamMemberAmount() == 1)
		{
			TeamMemberInfo* pFirst = g_objHero.GetTeamMemberInfo(0);
			if(pFirst)
			{
				OBJID idStr;
				if(strcmp(g_objHero.GetMate(), GameDataSetQuery()->GetStr(100021)) != 0
						&& strcmp(g_objHero.GetMate(), pFirst->szName) == 0)
					idStr = (g_objHero.GetSex() == 2) ? 0xEF22 : 0xEF23;
				else if(g_objHero.GetFriend(pFirst->id, 0))
					idStr = 0xEF24;
				else if(g_objHero.GetEnemy(pFirst->id))
					idStr = 0xEF25;
				else
					idStr = 0xEF26;
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idStr), pFirst->szName);
			}
		}
	}

	for(int i = 0; i < m_pInfo->ucAmount; i++)
	{
		TeamMemberInfo* pInfo = new (std::nothrow) TeamMemberInfo;
		MYASSERT(pInfo);
		pInfo->bActive = true;
		pInfo->dwFace = m_pInfo->setMember[i].dwFace/10000%1000;
		pInfo->dwLook = m_pInfo->setMember[i].dwFace%1000;
		pInfo->dwHp	= m_pInfo->setMember[i].usHp;
		pInfo->dwMaxHp = m_pInfo->setMember[i].usMaxHp;
		pInfo->id = m_pInfo->setMember[i].id;
		strcpy(pInfo->szName, m_pInfo->setMember[i].szName);
		pInfo->bActive = true;
		pInfo->usData30 = m_pInfo->setMember[i].usData1C;
		pInfo->usData32 = m_pInfo->setMember[i].usData1E;
		pInfo->ucNobility = m_pInfo->setMember[i].ucNobility;
		strcpy(pInfo->szData34, m_pInfo->setMember[i].szData20);
		const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(pInfo->ucNobility);
		if(pTitle)
			strncpy(pInfo->szNobility, pTitle->strText[0].c_str(), 15);
		else
			strncpy(pInfo->szNobility, GameDataSetQuery()->GetStr(10550), 15);
		DWORD dwSecond = ::TimeGetSecond();
		pInfo->dwData58 = (dwSecond >= m_pInfo->setMember[i].dwData34) ? m_pInfo->setMember[i].dwData34 : ::TimeGetSecond();
		pInfo->usHeroMana = m_pInfo->setMember[i].usData38;
		pInfo->usHeroData = m_pInfo->setMember[i].usData3A;
		g_objHero.AddTeamMember(pInfo);
	}
	::PostCmd(CMD_FLASHTEAM);
	::PostCmd(CMD_NORMAL + 456, 0);
	::PostCmd(CMD_NORMAL + 457, 0);
}
