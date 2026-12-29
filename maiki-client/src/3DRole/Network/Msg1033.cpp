#include "AllMsg.h"
#include "CorpsWar.h"
#include "GameDataSet.h"
#include <stdlib.h>

CMsg1033::CMsg1033()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1033::~CMsg1033()
{

}

BOOL CMsg1033::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1033 == this->GetType();
}

BOOL CMsg1033::Create(USHORT usAction)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1033;
	m_pInfo->usAction	=usAction;
	return true;
}

BOOL CMsg1033::Create(USHORT usAction, const MSG_Entry* pEntry)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1033;
	m_pInfo->usAction	=usAction;
	if (pEntry)
		memcpy(&m_pInfo->setEntry[0], pEntry, sizeof(MSG_Entry));
	return true;
}

void CMsg1033::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		if (m_pInfo->usAmount == 0)
			break;
		CorpsWarQuery()->Start();
		CorpsWarQuery()->SetLandId(m_pInfo->setEntry[0].dwData);
		CorpsWarQuery()->SetLandName(m_pInfo->setEntry[0].szName);
		CorpsWarQuery()->SetPoleId(m_pInfo->setEntry[0].dwData);
		CorpsWarQuery()->SetPoleName(m_pInfo->setEntry[0].szName);
		if (-1 == CorpsWarQuery()->GetSide())
			CorpsWarQuery()->SetSide(m_pInfo->setEntry[0].dwData);
		if (0 == m_pInfo->setEntry[0].dwData)
		{
			CorpsWarQuery()->SetLandName(GameDataSetQuery()->GetStr(10840));
			CorpsWarQuery()->SetPoleName(GameDataSetQuery()->GetStr(10840));
		}
		::PostCmd(CMD_NORMAL + 841, 0);
		break;
	case 3:
		::PostCmd(CMD_NORMAL + 876, 0);
		if (1 == atoi(m_pInfo->setEntry[0].szName))
			CorpsWarQuery()->Start();
		CorpsWarQuery()->SetCountDown(m_pInfo->setEntry[0].dwData);
		break;
	case 4:
		CorpsWarQuery()->End();
		break;
	case 5:
		if (m_pInfo->usAmount > 3)
			break;
		CorpsWarQuery()->ClearSynRank();
		for (int i = 0; i < m_pInfo->usAmount; i++)
			CorpsWarQuery()->SetSynRank(i, m_pInfo->setEntry[i].dwData, m_pInfo->setEntry[i].szName);
		CorpsWarQuery()->ShowResult();
		break;
	case 11:
		if (m_pInfo->usAmount == 0)
			break;
		CorpsWarQuery()->SetLandId(m_pInfo->setEntry[0].dwData);
		CorpsWarQuery()->SetLandName(m_pInfo->setEntry[0].szName);
		CorpsWarQuery()->SetPoleId(m_pInfo->setEntry[1].dwData);
		CorpsWarQuery()->SetPoleName(m_pInfo->setEntry[1].szName);
		if (-1 == CorpsWarQuery()->GetSide())
			CorpsWarQuery()->SetSide(m_pInfo->setEntry[0].dwData);
		if (0 == m_pInfo->setEntry[0].dwData)
			CorpsWarQuery()->SetLandName(GameDataSetQuery()->GetStr(10840));
		if (0 == m_pInfo->setEntry[1].dwData)
			CorpsWarQuery()->SetPoleName(GameDataSetQuery()->GetStr(10840));
		::PostCmd(CMD_NORMAL + 882, 0);
		break;
	case 12:
		if (m_pInfo->usAmount > 5)
			break;
		CorpsWarQuery()->ClearPlayerRank();
		for (int i = 0; i < m_pInfo->usAmount; i++)
			CorpsWarQuery()->SetPlayerRank(i, m_pInfo->setEntry[i].dwData, m_pInfo->setEntry[i].szName);
		CorpsWarQuery()->ShowResult();
		break;
	case 13:
		{
			int nData = atoi(m_pInfo->setEntry[0].szName);
			CorpsWarQuery()->SetData170(m_pInfo->setEntry[0].dwData, nData);
		}
		::PostCmd(CMD_NORMAL + 872, 0);
		break;
	case 14:
		CorpsWarQuery()->SetGold16C(m_pInfo->setEntry[0].dwData);
		{
			ICorpsWar* pCorpsWar = CorpsWarQuery();
			pCorpsWar->SetKill(atoi(m_pInfo->setEntry[0].szName));
		}
		::PostCmd(CMD_NORMAL + 872, 0);
		break;
	case 15:
		CorpsWarQuery()->SetData1DC(m_pInfo->setEntry[0].dwData);
		::PostCmd(CMD_NORMAL + 873, 3);
		break;
	case 16:
		CorpsWarQuery()->End();
		::PostCmd(CMD_NORMAL + 870, 0);
		break;
	}
}
