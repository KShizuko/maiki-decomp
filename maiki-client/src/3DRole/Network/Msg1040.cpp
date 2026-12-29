#include "AllMsg.h"
#include "Hero.h"
#include "Item.h"
#include "Counsellor.h"
#include <new>

CMsg1040::CMsg1040()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1040::~CMsg1040()
{

}

BOOL CMsg1040::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1040 == this->GetType();
}

bool CMsg1040::Create(USHORT usAction, const MSG_Entry* pEntry)
{
	if (!pEntry)
		return false;

	m_pInfo->usAction	=usAction;
	m_pInfo->usAmount	=1;
	m_pInfo->setEntry[0].id			=pEntry->id;
	m_pInfo->setEntry[0].dwData8	=pEntry->dwData8;
	m_pInfo->setEntry[0].dwData4	=pEntry->dwData4;
	m_pInfo->setEntry[0].dwData0C	=pEntry->dwData0C;
	m_pInfo->setEntry[0].ucData18	=pEntry->ucData18;
	m_pInfo->setEntry[0].ucData19	=pEntry->ucData19;
	m_pInfo->setEntry[0].nData14	=pEntry->nData14;
	m_pInfo->setEntry[0].dwData10	=pEntry->dwData10;
	strcpy(m_pInfo->setEntry[0].szName, pEntry->szName);

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_TYPE1040;

	return true;
}

static void Msg1040FillInfo(COUNSELLOR_INFO* pRecord, const CMsg1040::MSG_Entry& entry)
{
	pRecord->idEudemon	=entry.id;
	pRecord->dwData8	=entry.dwData4;
	pRecord->dwData0C	=entry.dwData8;
	pRecord->nType		=entry.dwData0C;
	pRecord->ucData10	=entry.ucData19;
	pRecord->nStar		=entry.dwData10;
	pRecord->ucLevel	=entry.ucData18;
	pRecord->strName	=entry.szName;
	pRecord->dwTime		=entry.nData14 > 0 ? entry.nData14 + 360000 : 0;
}

void CMsg1040::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		{
			int nAmount = m_pInfo->usAmount;
			if (nAmount <= 0)
			{
				::PostCmd(CMD_NORMAL + 468, -1);
				return;
			}
			CounsellorQuery()->ClearInfo();
			for (int i = 0; i < nAmount; i++)
			{
				COUNSELLOR_INFO* pRecord = new (std::nothrow) COUNSELLOR_INFO;
				if (pRecord)
				{
					Msg1040FillInfo(pRecord, m_pInfo->setEntry[i]);
					CounsellorQuery()->AddInfo(pRecord);
				}
			}
			::PostCmd(CMD_NORMAL + 468, m_pInfo->nData);
		}
		break;
	case 2:
		{
			COUNSELLOR_INFO* pRecord = new (std::nothrow) COUNSELLOR_INFO;
			if (pRecord)
			{
				COUNSELLOR_INFO* pFound = CounsellorQuery()->GetInfo(m_pInfo->setEntry[0].id);
				if (pFound)
				{
					pRecord->nType		=m_pInfo->nData;
					pFound->nType		=m_pInfo->nData;
					pRecord->idEudemon	=pFound->idEudemon;
					pRecord->dwData8	=pFound->dwData8;
					pRecord->dwData0C	=pFound->dwData0C;
					pRecord->ucData10	=pFound->ucData10;
					pRecord->nStar		=pFound->nStar;
					pRecord->ucLevel	=pFound->ucLevel;
					pRecord->strName	=pFound->strName;
					pRecord->dwTime		=m_pInfo->setEntry[0].nData14 > 0 ? m_pInfo->setEntry[0].nData14 + 360000 : 0;
					pFound->dwTime		=pRecord->dwTime;
					CounsellorQuery()->SetActive(pRecord);
				}
			}
			::PostCmd(CMD_NORMAL + 469, m_pInfo->nData / 10);
		}
		break;
	case 3:
		{
			CounsellorQuery()->DelActive(m_pInfo->setEntry[0].id);
			COUNSELLOR_INFO* pFound = CounsellorQuery()->GetInfo(m_pInfo->setEntry[0].id);
			if (pFound)
				pFound->nType	=0;
			CItem* pItem = g_objHero.GetItemBySource(m_pInfo->setEntry[0].id, 0);
			if (pItem)
				pItem->SetData7EBit(m_pInfo->nData, false);
			::PostCmd(CMD_NORMAL + 470, m_pInfo->nData);
		}
		break;
	case 4:
		{
			CounsellorQuery()->ClearActive();
			int nAmount = m_pInfo->usAmount;
			for (int i = 0; i < nAmount; i++)
			{
				COUNSELLOR_INFO* pRecord = new (std::nothrow) COUNSELLOR_INFO;
				if (pRecord)
				{
					Msg1040FillInfo(pRecord, m_pInfo->setEntry[i]);
					CounsellorQuery()->AddActive(pRecord);
				}
			}
		}
		break;
	case 5:
		CounsellorQuery()->DelInfo(m_pInfo->setEntry[0].id);
		break;
	case 6:
		{
			CounsellorQuery()->DelActive(m_pInfo->setEntry[0].id);
			COUNSELLOR_INFO* pFound = CounsellorQuery()->GetInfo(m_pInfo->setEntry[0].id);
			if (pFound)
				pFound->nType	=0;
			::PostCmd(CMD_NORMAL + 467, 1);
		}
		break;
	case 7:
		{
			COUNSELLOR_INFO* pFound = CounsellorQuery()->GetInfo(m_pInfo->setEntry[0].id);
			if (pFound)
			{
				pFound->dwData0C	=m_pInfo->setEntry[0].dwData8;
				::PostCmd(CMD_NORMAL + 468, -2);
			}
			COUNSELLOR_INFO* pFoundB = CounsellorQuery()->GetActive(m_pInfo->setEntry[0].id);
			if (!pFoundB)
				break;
			pFoundB->dwData0C	=m_pInfo->setEntry[0].dwData8;
			::PostCmd(CMD_NORMAL + 467, 1);
		}
		break;
	case 8:
		CounsellorQuery()->DelActive(m_pInfo->setEntry[0].id);
		if (CounsellorQuery()->GetInfo(m_pInfo->setEntry[0].id))
			CounsellorQuery()->DelInfo(m_pInfo->setEntry[0].id);
		::PostCmd(CMD_NORMAL + 467, -1);
		break;
	}
}
