#include "MsgPackage.h"
#include "Hero.h"
#include <new>

CMsgPackage::CMsgPackage()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgPackage::~CMsgPackage()
{

}

BOOL CMsgPackage::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_PACKAGE != this->GetType())
		return false;
	return true;
}

BOOL CMsgPackage::Create(int nAction, int nType, OBJID id, OBJID idItem)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_PACKAGE;
	m_pInfo->id = id;
	m_pInfo->ucAction =	(unsigned char)nAction;
	m_pInfo->idItem	=	idItem;
	m_pInfo->ucType	= (unsigned char)nType;
	return true;
}

void CMsgPackage::Process(void* pInfo)
{
	switch(m_pInfo->ucAction)
	{
	case 0:
		{
			g_objHero.ResetPackage();
			for(int i = 0; i < m_pInfo->usItemAmount; i ++)
			{
				CItem* pItem = new (std::nothrow) CItem;
				MYASSERT(pItem);
				MsgPackageItemInfo& info = m_pInfo->setItemInfo[i];
				pItem->Create(info.idItem, info.idItemType);
				pItem->SetStatus(info.ucStatus);
				pItem->SetGem1(info.ucGem1);
				pItem->SetGem2(info.ucGem2);
				pItem->SetMagic1(info.ucMagic1);
				pItem->SetMagic2(info.ucMagic2);
				pItem->SetMagic3(info.ucMagic3);
				pItem->SetAmount(info.usAmount);
				pItem->SetAmountLimit(info.usAmountLimit);
				pItem->SetGemAtkType(info.dwGemAtkType);
				pItem->SetWarGhostExp(info.dwWarGhostExp);
				pItem->SetAvailabeTime(info.dwAvailabeTime);
				pItem->SetMonsterGrow(info.nData);
				for(int j = 0; j < 5; j ++)
					pItem->RefData280(j) = info.ucData24[j];
				strcpy(pItem->m_szData294, info.szName);
				pItem->m_dwData318 = info.nData;
				pItem->m_dwData340 = info.dwData18;
				pItem->m_dwData390 = info.ucData2D;
				g_objHero.AddPackageItem(pItem);
			}
			::PostCmd(CMD_FLASHPACKAGEITEM);
		}
		break;
	case 3:







		{
			for(int i = 0; i < m_pInfo->usItemAmount; i ++)
			{
				CItem* pItem = new (std::nothrow) CItem;
				MYASSERT(pItem);
				MsgPackageItemInfo& info = m_pInfo->setItemInfo[i];
				pItem->Create(info.idItem, info.idItemType);
				pItem->SetStatus(info.ucStatus);
				pItem->SetGem1(info.ucGem1);
				pItem->SetGem2(info.ucGem2);
				pItem->SetMagic1(info.ucMagic1);
				pItem->SetMagic2(info.ucMagic2);
				pItem->SetMagic3(info.ucMagic3);
				pItem->SetAmount(info.usAmount);
				pItem->SetAmountLimit(info.usAmountLimit);
				pItem->SetGemAtkType(info.dwGemAtkType);
				pItem->SetWarGhostExp(info.dwWarGhostExp);
				pItem->SetAvailabeTime(info.dwAvailabeTime);
				pItem->SetMonsterGrow(info.nData);
				for(int j = 0; j < 5; j ++)
					pItem->RefData280(j) = info.ucData24[j];
				strcpy(pItem->m_szData294, info.szName);
				pItem->m_dwData318 = info.nData;
				pItem->m_dwData340 = info.dwData18;
				pItem->m_dwData390 = info.ucData2D;
				g_objHero.AddPackageItem(pItem);
			}
			::PostCmd(CMD_FLASHPACKAGEITEM);
		}
		break;
	case 1:






		{
			if(m_pInfo->ucType != g_objHero.GetPackageType())
				return;
			if(m_pInfo->usItemAmount == 0)
				return;
			CItem* pItem = new (std::nothrow) CItem;
			MYASSERT(pItem);
			MsgPackageItemInfo& info = m_pInfo->setItemInfo[0];
			pItem->Create(info.idItem, info.idItemType);
			pItem->SetStatus(info.ucStatus);
			pItem->SetGem1(info.ucGem1);
			pItem->SetGem2(info.ucGem2);
			pItem->SetMagic1(info.ucMagic1);
			pItem->SetMagic2(info.ucMagic2);
			pItem->SetMagic3(info.ucMagic3);
			pItem->SetAmount(info.usAmount);
			pItem->SetAmountLimit(info.usAmountLimit);
			pItem->SetGemAtkType(info.dwGemAtkType);
			pItem->SetWarGhostExp(info.dwWarGhostExp);
			pItem->SetAvailabeTime(info.dwAvailabeTime);
			pItem->SetMonsterGrow(info.nData);
			for(int j = 0; j < 5; j ++)
				pItem->RefData280(j) = info.ucData24[j];
			strcpy(pItem->m_szData294, info.szName);
			pItem->m_dwData318 = info.nData;
			pItem->m_dwData340 = info.dwData18;
			pItem->m_dwData390 = info.ucData2D;
			g_objHero.AddPackageItem(pItem);
			if(pItem->IsEquipment() && pItem->TestData340(4))
			{
				::WriteTimeLog("EquipBind.log", "RecvMsg Check In Equipment, ItemId: %d", pItem->GetID());
				::WriteTimeLog("EquipBind.log", "===============================================");
			}
			::PostCmd(CMD_FLASHPACKAGEITEM);
		}
		break;
	case 2:
		{
			g_objHero.DelPackageItem(m_pInfo->idItem);
			::PostCmd(CMD_FLASHPACKAGEITEM);
		}
		break;
	default:
		break;
	}
}
