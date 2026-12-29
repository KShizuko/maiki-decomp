#include "AllMsg.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "CorpsWar.h"
#include "FeatureHub.h"

CMsg1035::CMsg1035()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1035::~CMsg1035()
{

}

BOOL CMsg1035::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1035 == this->GetType();
}

bool CMsg1035::Create(USHORT usAction)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1035;
	m_pInfo->usAmount	=1;
	m_pInfo->usAction	=usAction;
	return true;
}

bool CMsg1035::Create(USHORT usAction, OBJID id, DWORD dwData4)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1035;
	m_pInfo->usAmount	=1;
	m_pInfo->usAction	=usAction;
	m_pInfo->setEntry[0].id			=id;
	m_pInfo->setEntry[0].dwData4	=dwData4;
	return true;
}

void CMsg1035::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		{
			CorpsWarQuery()->ClearMember();
			int nAmount	=0;
			for (int i = 0; i < m_pInfo->usAmount; i++)
			{
				if (nAmount >= 5)
					break;
				if (m_pInfo->setEntry[i].id == g_objHero.GetID())
					continue;
				if (g_objHero.GetSydicateID() != 0
						&& g_objHero.GetSydicateID() == m_pInfo->setEntry[i].dwData4)
					continue;
				CORPSWAR_MEMBER info;
				info.id		=m_pInfo->setEntry[i].id;
				info.dwData	=m_pInfo->setEntry[i].dwData8;
				CorpsWarQuery()->AddMember(&info);
				nAmount++;
			}
		}
		break;
	case 2:
		if (g_objHero.GetID() == m_pInfo->setEntry[0].id)
			::PostCmd(CMD_NORMAL + 475, m_pInfo->setEntry[0].dwData8);
		break;
	case 3:
		if (g_objHero.GetID() == m_pInfo->setEntry[0].id)
			::PostCmd(CMD_NORMAL + 474, m_pInfo->setEntry[0].dwData8);
		break;
	case 4:
		::PostCmd(CMD_NORMAL + 472, 0);
		break;
	case 5:
	case 6:
		if (g_objHero.GetID() == m_pInfo->setEntry[0].id)
			::PostCmd(CMD_NORMAL + 474, m_pInfo->setEntry[0].dwData8 + 1000);
		break;
	case 7:
		if (g_objHero.GetID() == m_pInfo->setEntry[0].id)
		{
			FeatureHubQuery()->SetData1A4(m_pInfo->setEntry[0].dwData4);
			FeatureHubQuery()->SetData1A0(m_pInfo->setEntry[0].dwData8);
			::PostCmd(CMD_NORMAL + 473, 0);
		}
		break;
	case 8:
		if (g_objHero.GetID() == m_pInfo->setEntry[0].id)
		{
			if (m_pInfo->setEntry[0].dwData4 == 1)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127583));
				::PostCmd(CMD_NORMAL + 473, -1);
			}
			else if (m_pInfo->setEntry[0].dwData4 == 0)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127584));
			}
		}
		break;
	}
}

CMsg1041::CMsg1041()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsg1041::~CMsg1041()
{

}

bool CMsg1041::Create(UCHAR ucAction, USHORT usData, const char* pszFirst, DWORD dwData, const char* pszSecond)
{
	m_pInfo->ucAction	=ucAction;
	m_pInfo->usData		=usData;
	m_pInfo->dwData		=dwData;

	if (pszFirst)
		m_StrPacker.AddString(pszFirst);
	if (pszSecond)
		m_StrPacker.AddString(pszSecond);

	m_unMsgType	=_MSG_TYPE1041;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsg1041::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1041 == this->GetType();
}

void CMsg1041::Process(void* pInfo)
{
}
