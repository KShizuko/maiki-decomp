#include "AllMsg.h"
#include "FeatureHub.h"
#include "Realm.h"
#include "CastleManager.h"

CMsg2063::CMsg2063()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2063::~CMsg2063()
{

}

BOOL CMsg2063::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE2063 == this->GetType();
}

void CMsg2063::Process(void* pInfo)
{
	CRealmSet* pList = FeatureHubQuery()->GetRealmSet();
	if (!pList)
		return;
	UCHAR ucAction	=m_pInfo->ucAction;
	switch (ucAction)
	{
	case 1:
	case 2:
		{
		BOOL bFlag = (1 == ucAction);
		for (int i = 0; i < m_pInfo->sAmount; i++)
		{
			const RealmRecord* pRecord = MyGameDataImpQuery()->GetMagicField(m_pInfo->setEntry[i].usType);
			if (pRecord)
			{
				if (pRecord->dwData14)
					pList->AddRealmNoCell(m_pInfo->setEntry[i].id, m_pInfo->setEntry[i].dwData20, m_pInfo->setEntry[i].dwData18, m_pInfo->setEntry[i].szName,
						m_pInfo->setEntry[i].dwData14, m_pInfo->setEntry[i].dwData1C, m_pInfo->setEntry[i].dwData24, m_pInfo->setEntry[i].szText, pRecord, bFlag);
				else
					pList->AddRealm(m_pInfo->setEntry[i].id, m_pInfo->setEntry[i].dwData20, m_pInfo->setEntry[i].dwData0C, m_pInfo->setEntry[i].dwData10,
						m_pInfo->setEntry[i].dwData18, m_pInfo->setEntry[i].szName, m_pInfo->setEntry[i].dwData14, m_pInfo->setEntry[i].dwData1C,
						m_pInfo->setEntry[i].dwData24, m_pInfo->setEntry[i].szText, pRecord, bFlag);
			}
		}
		}
		break;
	case 3:
		for (int i = 0; i < m_pInfo->sAmount; i++)
		{
			if (MyGameDataImpQuery()->GetMagicField(m_pInfo->setEntry[i].usType))
				pList->DelRealm(m_pInfo->setEntry[i].id, 0 == m_pInfo->setEntry[i].dwData1C);
		}
		break;
	}
}

CMsg1140::CMsg1140()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1140::~CMsg1140()
{

}

BOOL CMsg1140::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE1140 == this->GetType();
}

void CMsg1140::Process(void* pInfo)
{
	for (int i = 0; i < m_pInfo->ucAmount; i++)
	{
		switch (m_pInfo->setEntry[i].ucType)
		{
		case 1:
			CastleManagerQuery()->SetCastleData(4, m_pInfo->setEntry[i].dwData);
			break;
		case 2:
			CastleManagerQuery()->SetCastleData(9, m_pInfo->setEntry[i].dwData);
			break;
		case 3:
			CastleManagerQuery()->SetCastleData(10, m_pInfo->setEntry[i].dwData);
			break;
		case 4:
			CastleManagerQuery()->SetCastleData(8, m_pInfo->setEntry[i].dwData);
			break;
		case 5:
			CastleManagerQuery()->SetCastleData(13, m_pInfo->setEntry[i].dwData);
			break;
		}
	}

	::PostCmd(CMD_NORMAL + 860, 0);
}
