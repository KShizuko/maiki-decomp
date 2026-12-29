#include "AllMsg.h"
#include "Hero.h"
#include "Item.h"

CMsg1126::CMsg1126()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1126::~CMsg1126()
{

}

BOOL CMsg1126::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1126 != this->GetType())
		return false;

	return true;
}

void CMsg1126::Process(void* pInfo)
{
	int nSource = (g_objHero.GetID() != m_pInfo->dwData8) ? 1 : 0;
	CItem* pItem = g_objHero.GetItemBySource(m_pInfo->idItem, nSource);
	if (!pItem)
	{
		nSource = 4;
		pItem = g_objHero.GetItemBySource(m_pInfo->idItem, nSource);
		if (!pItem)
		{
			nSource = 5;
			pItem = g_objHero.GetItemBySource(m_pInfo->idItem, nSource);
			if (!pItem)
				return;
		}
	}
	pItem->SetWord0(m_pInfo->ucData[0x1C-0x0C]);
	pItem->SetWord1(m_pInfo->ucData[0x1B-0x0C]);
	pItem->SetWord2(m_pInfo->ucData[0x19-0x0C]);
	pItem->SetWord3(m_pInfo->ucData[0x12-0x0C]);
	pItem->SetWord4(m_pInfo->ucData[0x13-0x0C]);
	pItem->SetWord5(m_pInfo->ucData[0x0C-0x0C]);
	pItem->SetWord6(m_pInfo->ucData[0x14-0x0C]);
	pItem->SetWord7(m_pInfo->ucData[0x0D-0x0C]);
	pItem->SetWord8(m_pInfo->ucData[0x17-0x0C]);
	pItem->SetWord9(m_pInfo->ucData[0x10-0x0C]);
	pItem->SetWord10(m_pInfo->ucData[0x15-0x0C]);
	pItem->SetWord11(m_pInfo->ucData[0x0E-0x0C]);
	pItem->SetWord12(m_pInfo->ucData[0x16-0x0C]);
	pItem->SetWord13(m_pInfo->ucData[0x0F-0x0C]);
	pItem->SetWord14(m_pInfo->ucData[0x18-0x0C]);
	pItem->SetWord15(m_pInfo->ucData[0x11-0x0C]);
	pItem->SetWord16(m_pInfo->ucData[0x1A-0x0C]);
	pItem->SetWord17(m_pInfo->ucData[0x1D-0x0C]);
	::PostCmd(CMD_NORMAL + 222, nSource);
}
