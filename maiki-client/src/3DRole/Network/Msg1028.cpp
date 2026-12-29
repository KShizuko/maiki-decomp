#include "AllMsg.h"
#include "Hero.h"
#include "MonsterFace.h"

CMsg1028::CMsg1028()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1028::~CMsg1028()
{

}

BOOL CMsg1028::Create(DWORD idUser, DWORD idEntry, DWORD dwData, UCHAR ucAction, USHORT usData)
{
	this->Init();
	m_pInfo->unMsgSize	=0x1B;
	m_pInfo->unMsgType	=_MSG_TYPE1028;
	m_pInfo->idUser		=idUser;
	m_pInfo->setEntry[0].idEntry	=idEntry;
	m_pInfo->setEntry[0].dwData		=dwData;
	m_pInfo->usData		=usData;
	m_pInfo->ucAction	=ucAction;
	return true;
}

BOOL CMsg1028::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1028 == this->GetType();
}

void CMsg1028::Process(void* pInfo)
{
	switch (m_pInfo->ucAction)
	{
	case 0:
		{
			DWORD idEntry	=m_pInfo->setEntry[0].idEntry;
			if (idEntry < 1000000000 || idEntry >= 2000000000)
				break;
			idEntry	-=1000000000;
			g_objHero.QueryMonsterFace()->SetCount(idEntry, m_pInfo->setEntry[0].dwData);
			g_objHero.QueryMonsterFace()->AddFace(idEntry, m_pInfo->setEntry[0].dwData, 0);
		}
		break;

	case 1:
		if (m_pInfo->usData == 1 && m_pInfo->ucAmount == 0)
		{
			g_objHero.QueryMonsterFace()->SetCount(999999, 0);
		}
		for (int i = 0; i < m_pInfo->ucAmount; i++)
		{
			if (m_pInfo->setEntry[i].idEntry == 1000000000)
				m_pInfo->setEntry[i].idEntry	+=999999;
			g_objHero.QueryMonsterFace()->SetCount(m_pInfo->setEntry[i].idEntry - 1000000000, m_pInfo->setEntry[i].dwData);
		}
		::PostCmd(CMD_NORMAL + 209, (int)((DWORD)m_pInfo->usData << 16));
		break;

	case 4:
		{
			USHORT setCount[5];
			setCount[3]	=0;
			setCount[4]	=0;
			setCount[1]	=0;
			setCount[0]	=0;
			setCount[2]	=0;
			for (int i = 0; i < m_pInfo->ucAmount; i++)
			{
				DWORD idEntry	=m_pInfo->setEntry[i].idEntry;
				if (idEntry == 2200000000)
					setCount[0]	=(USHORT)m_pInfo->setEntry[i].dwData;
				else if (idEntry == 2000000000)
					setCount[1]	=(USHORT)m_pInfo->setEntry[i].dwData;
				else if (idEntry == 2100000000)
					setCount[2]	=(USHORT)m_pInfo->setEntry[i].dwData;
				else if (idEntry == 2000000002)
					setCount[3]	=(USHORT)m_pInfo->setEntry[i].dwData;
				else if (idEntry == 2000000001)
					setCount[4]	=(USHORT)m_pInfo->setEntry[i].dwData;
			}
			g_objHero.QueryMonsterFace()->SetSpecialCount(setCount, m_pInfo->usData);
		}
		break;

	case 7:
		g_objHero.QueryMonsterFace()->ClearKill();
		for (int i = 0; i < m_pInfo->ucAmount; i++)
		{
			int nData = g_objHero.QueryMonsterFace()->GetCount(m_pInfo->setEntry[i].idEntry - 1000000000, 0);
			if (nData != -1)
			{
				g_objHero.QueryMonsterFace()->SetCount(m_pInfo->setEntry[i].idEntry - 1000000000, m_pInfo->setEntry[i].dwData + nData);
				int nTotal = g_objHero.QueryMonsterFace()->GetCount(999999, 0);
				g_objHero.QueryMonsterFace()->SetCount(999999, nTotal + m_pInfo->setEntry[i].dwData);
				if (g_objHero.QueryMonsterFace()->IsFaceExist(m_pInfo->setEntry[i].idEntry - 1000000000))
					g_objHero.QueryMonsterFace()->AddFace(m_pInfo->setEntry[i].idEntry - 1000000000, m_pInfo->setEntry[i].dwData, 1);
			}
			g_objHero.QueryMonsterFace()->AddKill(m_pInfo->setEntry[i].idEntry - 1000000000, m_pInfo->setEntry[i].dwData);
		}
		g_objHero.QueryMonsterFace()->SetKillTime(::TimeGet());
		break;

	default:
		break;
	}
}
