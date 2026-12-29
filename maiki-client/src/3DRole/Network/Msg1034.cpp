#include "AllMsg.h"
#include "Hero.h"
#include "CorpsWar.h"

CMsg1034::CMsg1034()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1034::~CMsg1034()
{

}

BOOL CMsg1034::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1034 == this->GetType();
}

void CMsg1034::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		for (int i = 0; i < m_pInfo->usAmount; i++)
		{
			DWORD dwPosX = m_pInfo->setEntry[i].usPosX;
			DWORD dwPosY = m_pInfo->setEntry[i].usPosY;
			CorpsWarQuery()->SetMemberPos(m_pInfo->setEntry[i].id, dwPosX, dwPosY);
		}
		break;
	case 2:
		{
			for (int i = 0; i < g_objHero.GetSchoolMemberAmount(); i++)
			{
				CSchoolMember* pMember = g_objHero.GetSchoolMemberByIndex(i);
				if (pMember)
				{
					g_objHero.SetSchoolMemberData4C(pMember->GetID(), 0, 0, 0);
				}
			}

			for (int i = 0; i < m_pInfo->usAmount; i++)
			{
				if (g_objHero.GetSchoolMember(m_pInfo->setEntry[i].id))
				{
					g_objHero.SetSchoolMemberData4C(m_pInfo->setEntry[i].id, m_pInfo->setEntry[i].usPosX, m_pInfo->setEntry[i].usPosY, 1);
				}
			}
		}
		break;
	}
}
