#include "AllMsg.h"
#include "Hero.h"
#include "Item.h"
#include <new>

CMsgEudPackage::CMsgEudPackage()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgEudPackage::~CMsgEudPackage()
{

}

BOOL CMsgEudPackage::Create(UCHAR ucAction, UCHAR ucType, OBJID id, DWORD dwData, DWORD dwData0A)
{
	this->Init();
	m_pInfo->unMsgSize	=0x70;
	m_pInfo->unMsgType	=_MSG_EUDPACKAGE;
	m_pInfo->id			=id;
	m_pInfo->ucAction	=ucAction;
	m_pInfo->dwData		=dwData;
	m_pInfo->ucType		=ucType;
	m_pInfo->dwData0A	=dwData0A;
	return true;
}

BOOL CMsgEudPackage::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_EUDPACKAGE != this->GetType())
		return false;

	return true;
}

void CMsgEudPackage::Process(void* pInfo)
{
	switch (m_pInfo->ucAction)
	{
	case 0:
		if (m_pInfo->ucType == 0x46)
			g_objHero.ResetPackage2();
		else
			g_objHero.ResetPackage();
		for (int i = 0; i < (int)m_pInfo->usAmount; i++)
			this->AddItem(i);
		if (m_pInfo->ucType == 0x32 || m_pInfo->ucType == 0x6E)
			g_objHero.m_dwData62E8 = m_pInfo->dwData0A;
		::PostCmd(CMD_NORMAL + 15);
		break;
	case 1:
		if (m_pInfo->usAmount == 0)
			break;
		this->AddItem(0);
		if (m_pInfo->ucType == 0x32 || m_pInfo->ucType == 0x6E)
			g_objHero.m_dwData62E8 = m_pInfo->dwData0A;
		::PostCmd(CMD_NORMAL + 15);
		break;
	case 2:
		if (m_pInfo->ucType == 0x46)
			g_objHero.DelPackage2Item(m_pInfo->dwData);
		else
			g_objHero.DelPackageItem(m_pInfo->dwData);
		if (m_pInfo->ucType == 0x32 || m_pInfo->ucType == 0x6E)
			g_objHero.m_dwData62E8 = m_pInfo->dwData0A;
		::PostCmd(CMD_NORMAL + 15);
		break;
	case 3:
		for (int i = 0; i < (int)m_pInfo->usAmount; i++)
			this->AddItem(i);
		if (m_pInfo->ucType == 0x32 || m_pInfo->ucType == 0x6E)
			g_objHero.m_dwData62E8 = m_pInfo->dwData0A;
		::PostCmd(CMD_NORMAL + 15);
		break;
	case 5:
		if (m_pInfo->ucType == 0x78)
			::PostCmd(CMD_NORMAL + 417, m_pInfo->dwData0A);
		else if (m_pInfo->ucType == 0x5A)
		{
			this->SetHeroData62A0();
			::PostCmd(CMD_NORMAL + 803);
		}
		break;
	case 6:
		::PostCmd(CMD_NORMAL + 417, m_pInfo->dwData0A);
		break;
	case 7:
		if (m_pInfo->ucType == 0x32 || m_pInfo->ucType == 0x6E)
		{
			g_objHero.m_dwData62E8 = m_pInfo->dwData0A;
			::PostCmd(CMD_NORMAL + 15);
		}
		break;
	case 8:
		if (m_pInfo->ucType == 0x78)
			g_objHero.SetData5E10(m_pInfo->dwData0A);
		break;
	case 9:
		::PostCmd(CMD_NORMAL + 437, m_pInfo->dwData0A);
		break;
	case 13:
		this->SetHeroItem6714();
		break;
	default:
		break;
	}
}

void CMsgEudPackage::SetHeroData62A0()
{
	memset(&g_objHero.m_info62A0, 0, sizeof(g_objHero.m_info62A0));
	g_objHero.m_info62A0.idItem			=m_pInfo->setItem[0].idItem;
	g_objHero.m_info62A0.dwData04		=m_pInfo->setItem[0].dwData2B0;
	g_objHero.m_info62A0.dwData08		=m_pInfo->setItem[0].dwData30;
	g_objHero.m_info62A0.dwType			=m_pInfo->setItem[0].dwType;
	g_objHero.m_info62A0.usData10		=m_pInfo->setItem[0].usWarGhostExp;
	DWORD dwAvailabeTime = m_pInfo->setItem[0].dwAvailabeTime;
	g_objHero.m_info62A0.dwData14		=dwAvailabeTime;
	g_objHero.m_dwData62BC				=::TimeGet();
	g_objHero.m_dwData62C0				=dwAvailabeTime;
	g_objHero.m_info62A0.dwData18		=m_pInfo->setItem[0].dwData2AC;
}

void CMsgEudPackage::AddItem(int nIndex)
{
	CItem* pItem = new (std::nothrow) CItem;
	MYASSERT(pItem);
	EudItemInfo* pInfo = &m_pInfo->setItem[nIndex];
	if (!pItem->Create(pInfo->idItem, pInfo->dwType))
		return;
	pItem->m_infoType.usMaxAttack		=pInfo->usMaxAttack;
	pItem->m_infoType.usMinAttack		=pInfo->usMinAttack;
	pItem->m_infoType.usMagicAttack		=pInfo->usMagicAttack;
	pItem->m_nMagicAttackModify			=pInfo->usMagicAttackModify;
	pItem->m_infoType.usDefense			=pInfo->usDefense;
	pItem->m_infoType.usMagicDefence	=pInfo->usMagicDefence;
	pItem->m_dwWarGhostExp				=pInfo->usWarGhostExp;
	pItem->m_usOriginalAmountLimit		=pInfo->usOriginalAmountLimit;
	pItem->m_infoType.usAmount			=pInfo->usAmount;
	if (pItem->m_pEudemonInfo)
	{
		pItem->m_pEudemonInfo->m_dwData30	=pInfo->dwData30;
		pItem->m_pEudemonInfo->m_dwData34	=pInfo->dwData34;
	}
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData31C	=pInfo->ucData31C;
	pItem->m_infoType.usAmountLimit		=pInfo->ucAmountLimit;
	pItem->m_infoType.uLuck				=pInfo->usLuck;
	pItem->m_infoType.ucGem1			=pInfo->ucGem1;
	pItem->m_infoType.ucMagic1			=pInfo->ucMagic1;
	pItem->m_infoType.ucMagic2			=pInfo->ucMagic2;
	pItem->m_infoType.ucMagic3			=pInfo->ucMagic3;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_ucData2B4	=pInfo->ucData2B4;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_ucData2B5	=pInfo->ucData2B5;
	DWORD dwAvailabeTime = pInfo->dwAvailabeTime;
	pItem->m_dwData2A4					=::TimeGet();
	pItem->m_dwAvailabeTime				=dwAvailabeTime;
	pItem->m_dwData324					=0;
	if (dwAvailabeTime == 0)
		pItem->m_dwData324				=1;
	pItem->SetStatus(pInfo->ucStatus);
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData2B8[3]	=pInfo->usData2C4;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData2B8[0]	=pInfo->usData2B8;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData2B8[2]	=pInfo->usData2C0;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData2B8[1]	=pInfo->usData2BC;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData2B0		=pInfo->dwData2B0;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData2AC		=pInfo->dwData2AC;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData274		=pInfo->usData274;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_ucData04		=pInfo->ucData04;
	if (pItem->m_pEudemonInfo) pItem->m_pEudemonInfo->m_dwData14		=pInfo->usData14;
	pItem->SetData0B4(pInfo->usData0B4);
	pItem->m_dwData390					=pInfo->dwData390 & 0xFF000000;
	if (m_pInfo->ucType == 0x83)
	{
		if (pItem->m_pEudemonInfo)
			pItem->m_pEudemonInfo->m_dwData00	=m_pInfo->id;
		CItem* pTwin = g_objHero.GetItem(pInfo->idItem, true);
		if (pTwin && pTwin->m_pEudemonInfo)
			pTwin->m_pEudemonInfo->m_ucData04	=pInfo->ucData04;
	}
	if (pItem->GetPackageType() == 1 && strlen(pInfo->szName) != 0)
		strcpy(pItem->m_szMonsterName, pInfo->szName);
	if (m_pInfo->ucType == 0x46)
		g_objHero.AddPackage2Item(pItem);
	else
		g_objHero.AddPackageItem(pItem);
	if (m_pInfo->ucType == 0x78 && !g_objHero.GetPetByItem(pInfo->idItem, 1))
	{
		g_objHero.AddPetRole(CPet::CreateNewPet(pInfo->idItem, 0, pInfo->idItem), 1);
		g_objHero.m_objPackage3.AddItem(new (std::nothrow) CItem(*pItem));
	}
}

void CMsgEudPackage::SetHeroItem6714()
{
	CItem* pItem = new (std::nothrow) CItem;
	MYASSERT(pItem);
	EudItemInfo* pInfo = &m_pInfo->setItem[0];
	if (!pItem->Create(pInfo->idItem, pInfo->dwType))
		return;
	pItem->m_infoType.usMaxAttack		=pInfo->usMaxAttack;
	pItem->m_infoType.usMinAttack		=pInfo->usMinAttack;
	pItem->m_infoType.usMagicAttack		=pInfo->usMagicAttack;
	pItem->m_nMagicAttackModify			=pInfo->usMagicAttackModify;
	pItem->m_infoType.usDefense			=pInfo->usDefense;
	pItem->m_infoType.usMagicDefence	=pInfo->usMagicDefence;
	pItem->m_dwWarGhostExp				=pInfo->usWarGhostExp;
	pItem->m_usOriginalAmountLimit		=pInfo->usOriginalAmountLimit;
	pItem->m_infoType.usAmount			=pInfo->usAmount;
	if (pItem->m_pEudemonInfo)
	{
		pItem->m_pEudemonInfo->m_dwData30	=pInfo->dwData30;
		pItem->m_pEudemonInfo->m_dwData34	=pInfo->dwData34;
	}
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData31C	=pInfo->ucData31C;
	pItem->m_infoType.usAmountLimit		=pInfo->ucAmountLimit;
	pItem->m_infoType.uLuck				=pInfo->usLuck;
	pItem->m_infoType.ucGem1			=pInfo->ucGem1;
	pItem->m_infoType.ucMagic1			=pInfo->ucMagic1;
	pItem->m_infoType.ucMagic2			=pInfo->ucMagic2;
	pItem->m_infoType.ucMagic3			=pInfo->ucMagic3;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_ucData2B4	=pInfo->ucData2B4;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_ucData2B5	=pInfo->ucData2B5;
	DWORD dwAvailabeTime = pInfo->dwAvailabeTime;
	pItem->m_dwData2A4					=::TimeGet();
	pItem->m_dwAvailabeTime				=dwAvailabeTime;
	pItem->m_dwData324					=0;
	if (dwAvailabeTime == 0)
		pItem->m_dwData324				=1;
	pItem->SetStatus(pInfo->ucStatus);
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData2B8[3]	=pInfo->usData2C4;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData2B8[0]	=pInfo->usData2B8;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData2B8[2]	=pInfo->usData2C0;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData2B8[1]	=pInfo->usData2BC;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData2B0		=pInfo->dwData2B0;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData2AC		=pInfo->dwData2AC;
	if (pItem->m_pEudemonInfo)
		pItem->m_pEudemonInfo->m_dwData274		=pInfo->usData274;
	pItem->SetData0B4(pInfo->usData0B4);
	if (pItem->GetPackageType() == 1 && strlen(pInfo->szName) != 0)
		strcpy(pItem->m_szMonsterName, pInfo->szName);
	g_objHero.SetItem6714(pItem);
	::PostCmd(CMD_NORMAL + 480, 1);
}
