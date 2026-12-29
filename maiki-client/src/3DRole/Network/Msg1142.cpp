#include "AllMsg.h"
#include "Item.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include <new>

CMsg1142::CMsg1142()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1142::~CMsg1142()
{

}

BOOL CMsg1142::Create(USHORT usAction, DWORD dwData0C)
{
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1142;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData0C	=dwData0C;
	return true;
}

BOOL CMsg1142::Create(USHORT usAction, DWORD dwData10, DWORD dwData0C)
{
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1142;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData10	=dwData10;
	m_pInfo->dwData0C	=dwData0C;
	return true;
}

BOOL CMsg1142::CreateQuery(BOOL bData0, BOOL bData1)
{
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1142;
	m_pInfo->usAction	=5;
	m_pInfo->dwData0C	=Msg1142Question(bData0, bData1);
	return true;
}

BOOL CMsg1142::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1142 == this->GetType();
}

void CMsg1142::Process(void* pInfo)
{
	if (m_pInfo->usAction == 5)
	{
		FeatureHubQuery()->SetData5B8(m_pInfo->dwData4);
		FeatureHubQuery()->SetData5BC(m_pInfo->dwData0C);

		BOOL bNone	=false;
		switch (m_pInfo->dwData10)
		{
		case 0:
		case 1:
			if (m_pInfo->dwData4 == 0 && m_pInfo->dwData0C == 0)
				return;
			break;
		case 2:
			bNone	=(m_pInfo->dwData4 == 0);
			break;
		case 3:
			bNone	=(m_pInfo->dwData0C == 0);
			break;
		}
		if (bNone)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(220007), _TXTATR_SYSTEM, 0xff0000, 0, 0, 0);
			return;
		}
		::PostCmd(CMD_NORMAL + 2207, 0);
		return;
	}

	if (m_pInfo->usAction == 6)
	{
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x400000), 0);
		::PostCmd(CMD_NORMAL + 2208, 0);
		return;
	}

	if (m_pInfo->usAction == 7)
	{
		if (m_pInfo->dwData4 == 0)
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x800000), 0);
		else if (m_pInfo->dwData4 == 1)
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x1000000), 0);
		::PostCmd(CMD_NORMAL + 2209, 0);
		return;
	}

	for (int i = 0; i < m_pInfo->usAmount; i++)
	{
		const MSG_Entry& entry	=m_pInfo->setEntry[i];

		CItem* pItem	=new (std::nothrow) CItem;
		if (!pItem)
			continue;
		if (!pItem->Create(entry.idItem, entry.idType))
		{
			delete pItem;
			continue;
		}

		strcpy(pItem->m_szMonsterName, entry.szData42);
		pItem->SetAmount(entry.usAmount);
		pItem->SetAmountLimit(entry.usAmountLimit);
		pItem->SetGem1(entry.ucGem1);
		pItem->SetGem2(entry.ucGem2);
		pItem->SetMagic1(entry.ucMagic1);
		pItem->SetMagic2(entry.ucMagic2);
		pItem->SetMagic3(entry.ucMagic3);
		pItem->SetGemAtkType(entry.dwGemAtkType);
		pItem->SetWarGhostExp(entry.dwWarGhostExp);
		pItem->SetAvailabeTime(entry.dwAvailabeTime);
		pItem->SetMonsterGrow(entry.dwGrow);
		pItem->m_dwData340	=entry.dwData1C;
		for (int j = 0; j < 5; j++)
			pItem->RefData280(j)	=entry.ucData2C[j];
		pItem->m_dwData390	=entry.ucData31;
		strcpy(pItem->m_szData294, entry.szData32);

		FEATUREHUB_SEIZED info;
		memset(&info, 0, sizeof(info));
		info.pItem		=pItem;
		info.dwData10	=entry.dwData54;
		strncpy(info.szName, entry.szName, 15);
		info.dwDataC	=entry.dwData68;
		info.dwData8	=entry.dwData6C;
		info.dwData24	=entry.nData70;
		info.dwData2C	=entry.dwData0;
		info.nData28	=(entry.nData70 == -10);

		switch (m_pInfo->usAction)
		{
		case 1:
			FeatureHubQuery()->AddSeized(1, &info);
			pItem->SetShopList(1);
			break;
		case 2:
			FeatureHubQuery()->AddSeized(2, &info);
			pItem->SetShopList(2);
			break;
		case 3:
			FeatureHubQuery()->AddSeized(3, &info);
			pItem->SetShopList(3);
			break;
		case 4:
			FeatureHubQuery()->AddSeized(4, &info);
			pItem->SetShopList(4);
			break;
		}
	}

	switch (m_pInfo->usAction)
	{
	case 1:
		::PostCmd(CMD_NORMAL + 2206, 0);
		break;
	case 2:
		::PostCmd(CMD_NORMAL + 2205, 0);
		break;
	case 3:
		::PostCmd(CMD_NORMAL + 2207, 1);
		break;
	case 4:
		::PostCmd(CMD_NORMAL + 2207, 0);
		break;
	}
}
