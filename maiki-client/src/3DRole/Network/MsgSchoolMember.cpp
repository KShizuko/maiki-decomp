#include "AllMsg.h"
#include "Hero.h"

CMsgSchoolMember::CMsgSchoolMember()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgSchoolMember::~CMsgSchoolMember()
{

}

BOOL CMsgSchoolMember::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MESSAGESCHOOLMEMBER != this->GetType())
		return false;

	return true;
}

void CMsgSchoolMember::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process CMsgSchoolMember,  Action:%d, Name:%s",
		m_pInfo->ucAction ,
		m_pInfo->setMember[0].szName);
#endif
	switch(m_pInfo->ucAction)
	{
	case MESSAGEBOARD_DELMEMBER:
		{
			int nAmount = m_pInfo->ucAmount;
			for(int i=0;i<nAmount;i++)
			{
				OBJID idSchoolMember = m_pInfo->setMember[i].idMember;
				g_objHero.DelSchoolMember(idSchoolMember);
			}
		}
		break;
	case MESSAGEBOARD_ADDMEMBER:
		{
			int nAmount = m_pInfo->ucAmount;
			if (nAmount<=0)
				return;
			if (m_pInfo->setMember[0].ucRelation == 4)
			{
				for(int k=0;k<nAmount;k++)
				{
					CSchoolMember* pSchoolMember = CSchoolMember::CreateNew(m_pInfo->setMember[k].idMember,
						m_pInfo->setMember[k].ucStatus,m_pInfo->setMember[k].szName,m_pInfo->setMember[k].ucRelation,
						m_pInfo->setMember[k].szMate,m_pInfo->setMember[k].ucLevel,m_pInfo->setMember[k].ucProfession,
						m_pInfo->setMember[k].usPkValue,m_pInfo->setMember[k].ucNobilityRank,m_pInfo->setMember[k].dwSynID_Rank,
						m_pInfo->setMember[k].dwData34, m_pInfo->setMember[k].ucData38,
						m_pInfo->setMember[k].usData2A, m_pInfo->setMember[k].ucData2F, m_pInfo->setMember[k].ucData26,
						m_pInfo->setMember[k].dwData3C, m_pInfo->setMember[k].usData3A);
					if (pSchoolMember)
						g_objHero.AddSchoolMember2(pSchoolMember);
				}
				::PostCmd(CMD_NORMAL + 889);
			}
			else if (m_pInfo->setMember[0].ucRelation == RELATION_STUDENTOFSTUDENT)
			{
				for(int j=0;j<nAmount;j++)
				{
					g_objHero.AddSecSchoolMember(m_pInfo->setMember[j].szName);
				}
				::PostCmd(CMD_NORMAL + 114);
				if (g_objHero.m_bData11C0 && !g_objHero.m_bData11C1)
					::PostCmd(CMD_NORMAL + 310);
				g_objHero.m_bData11C1 = 0;
			}
			else
			{
				for(int i=0;i<nAmount;i++)
				{
					CSchoolMember* pSchoolMember = CSchoolMember::CreateNew(m_pInfo->setMember[i].idMember,
						m_pInfo->setMember[i].ucStatus,m_pInfo->setMember[i].szName,m_pInfo->setMember[i].ucRelation,
						m_pInfo->setMember[i].szMate,m_pInfo->setMember[i].ucLevel,m_pInfo->setMember[i].ucProfession,
						m_pInfo->setMember[i].usPkValue,m_pInfo->setMember[i].ucNobilityRank,m_pInfo->setMember[i].dwSynID_Rank,
						m_pInfo->setMember[i].dwData34, m_pInfo->setMember[i].ucData38,
						m_pInfo->setMember[i].usData2A, m_pInfo->setMember[i].ucData2F, m_pInfo->setMember[i].ucData26,
						m_pInfo->setMember[i].dwData3C, m_pInfo->setMember[i].usData3A);
					if (pSchoolMember)
						g_objHero.AddSchoolMember(pSchoolMember);
				}
				if (g_objHero.m_bData11C0 && !g_objHero.m_bData11C1)
					::PostCmd(CMD_NORMAL + 309);
				g_objHero.m_bData11C1 = 0;
			}
		}
		break;
	case MESSAGEBOARD_UPDATEMEMBER:
		{
			int nAmount = m_pInfo->ucAmount;
			for(int i=0;i<nAmount;i++)
			{
				g_objHero.UpdataSchoolMember(m_pInfo->setMember[i].idMember,
					m_pInfo->setMember[i].ucStatus,m_pInfo->setMember[i].szName,m_pInfo->setMember[i].ucRelation,
					m_pInfo->setMember[i].szMate,m_pInfo->setMember[i].ucLevel,m_pInfo->setMember[i].ucProfession,
					m_pInfo->setMember[i].usPkValue,m_pInfo->setMember[i].ucNobilityRank,m_pInfo->setMember[i].dwSynID_Rank,
					m_pInfo->setMember[i].dwData34, m_pInfo->setMember[i].ucData38,
					m_pInfo->setMember[i].usData2A, m_pInfo->setMember[i].ucData2F, m_pInfo->setMember[i].ucData26,
					m_pInfo->setMember[i].dwData3C, m_pInfo->setMember[i].usData3A);
			}
		}
		break;
	default:
		break;
	}
}
