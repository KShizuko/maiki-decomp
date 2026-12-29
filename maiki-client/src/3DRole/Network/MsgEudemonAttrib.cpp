#include "MsgEudemonAttrib.h"
#include "Hero.h"
#include "Pet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
#include "Counsellor.h"
#include "FeatureHub.h"
CMsgEudemonAttrib::CMsgEudemonAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgEudemonAttrib::~CMsgEudemonAttrib()
{

}

BOOL CMsgEudemonAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_EUDEMONATTRIB != this->GetType())
		return false;

	return true;
}

void CMsgEudemonAttrib::Process(void *pInfo)
{
	CItem*	pTheItem	= NULL;
	CPet*	pThePet		= NULL;
	switch (m_pInfo->dwAction)
	{
	case 1:
	case 7:
	case 12:
		pTheItem	= g_objHero.GetItem(m_pInfo->idItem, true);
		pThePet		= g_objHero.GetPetByItemID(m_pInfo->idItem);
		if (m_pInfo->dwAction == 12 && !pTheItem)
		{
			pTheItem = g_objHero.GetItem1C00();
			if (!pTheItem)
				return;
			if (pTheItem->GetID() != m_pInfo->idItem)
				return;
		}
		if (!pTheItem)
			return;
		break;
	case 2:
		pTheItem	= g_objHero.GetItem4628(m_pInfo->idItem);
		pThePet		= g_objHero.GetPetKeptByItemID(m_pInfo->idItem);
		if (!pTheItem)
			return;
		break;
	case 3:
		pTheItem = g_objHero.m_objBooth.GetItem(m_pInfo->idItem);
		if (!pTheItem)
			return;
		break;
	case 14:
		pTheItem = g_objHero.m_objBooth2.GetItem(m_pInfo->idItem);
		if (!pTheItem)
			return;
		break;
	case 4:
		pTheItem = g_objHero.GetPlayerTradeItem(m_pInfo->idItem);
		if (!pTheItem)
			return;
		break;
	case 5:
		pTheItem = g_objHero.GetAuctionItem();
		if (!pTheItem)
			return;
		break;
	case 6:
	case 13:
	case 15:
		if (g_objHero.GetPackageType() != 60 && g_objHero.GetPackageType() != 120 && g_objHero.GetPackageType() != 130)
			return;
		pTheItem = g_objHero.GetPackageItem(m_pInfo->idItem);
		if (!pTheItem)
			return;
		break;
	case 11:
		pTheItem = g_objHero.GetItem1C00();
		if (!pTheItem)
			return;
		break;
	case 10:
		if (g_objHero.GetPackageType() != 90)
			return;
		pTheItem = g_objHero.GetPackageItem(m_pInfo->idItem);
		if (!pTheItem)
			return;
		break;
	default:
		return;
	}

	unsigned __int64 u64Data30 = 0;
	for (DWORD i = 0; i < m_pInfo->dwAttributeNum; i++)
	{
		DWORD dwData = m_pInfo->setEudemonAttrib[i].dwAttributeData;
		switch (m_pInfo->setEudemonAttrib[i].dwAttributeType)
		{
		case 0:		pTheItem->m_infoType.usMaxAttack		= (unsigned short)dwData;	break;
		case 1:		pTheItem->m_infoType.usMinAttack		= (unsigned short)dwData;	break;
		case 2:		pTheItem->m_infoType.usMagicAttack		= (unsigned short)dwData;	break;
		case 3:		pTheItem->m_nMagicAttackModify			= (int)dwData;				break;
		case 4:		pTheItem->m_infoType.usDefense			= (short)dwData;			break;
		case 5:		pTheItem->m_infoType.usMagicDefence		= (unsigned short)dwData;	break;
		case 6:
			pTheItem->m_dwWarGhostExp = dwData;
			if (pThePet)
				pThePet->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->setEudemonAttrib[i].dwAttributeData);
			if (m_pInfo->setEudemonAttrib[i].dwAttributeData == 0)
				pTheItem->SetMonsterDie(true);
			else
				pTheItem->SetMonsterDie(false);
			break;
		case 7:
			pTheItem->m_usOriginalAmountLimit = (unsigned short)dwData;
			if (pThePet)
				pThePet->SetMaxLife(m_pInfo->setEudemonAttrib[i].dwAttributeData);
			break;
		case 8:		pTheItem->m_infoType.usAmount			= (unsigned short)dwData;	break;
		case 9:		u64Data30 = dwData;	break;
		case 10:
			{
				int nOldLevel = pTheItem->m_infoType.usAmountLimit;
				pTheItem->m_infoType.usAmountLimit = (unsigned short)dwData;
				COUNSELLOR_INFO* pCounsellor = CounsellorQuery()->GetActive(m_pInfo->idItem);
				if (pCounsellor)
					pCounsellor->ucLevel	=(unsigned char)m_pInfo->setEudemonAttrib[i].dwAttributeData;
				pCounsellor = CounsellorQuery()->GetInfo(m_pInfo->idItem);
				if (pCounsellor)
					pCounsellor->ucLevel	=(unsigned char)m_pInfo->setEudemonAttrib[i].dwAttributeData;
				if (FeatureHubQuery()->GetData30C())
				{
					if (g_objHero.GetLev() >= 50 && g_objHero.GetLev() <= 52 && nOldLevel < 50
							&& pTheItem->m_infoType.usAmountLimit == 50 && (int)pTheItem->GetData274() <= 0)
						::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x20), 0);
				}
				if (m_pInfo->dwAction == g_objHero.GetID())
				{
					char szMsg[256] = "";
					DWORD dwLevel = pTheItem->m_infoType.usAmountLimit;
					if (dwLevel == 20 && pTheItem->GetTypeID() % 10 == 0)
					{
						sprintf(szMsg, GameDataSetQuery()->GetStr(100179), pTheItem->GetMonsterName());
						g_objGameMsg.AddMsg(szMsg);
						::PostCmd(CMD_NORMAL + 178, pTheItem->GetID());
					}
					else if (dwLevel == 40 && pTheItem->GetTypeID() % 10 == 1)
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(140901));
					}
					else if (dwLevel == 50)
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(140902));
					}
					if (pTheItem)
					{
						if (g_objHero.GetLev() <= 55 && dwLevel == 50)
							::PostCmd(CMD_NORMAL + 241, pTheItem->GetID());
						if (g_objHero.GetLev() <= 5 && (int)(dwLevel - g_objHero.GetLev()) >= 3)
							::PostCmd(CMD_NORMAL + 242, pTheItem->GetID());
					}
				}
			}
			break;
		case 11:	pTheItem->m_dwGrow						= dwData;					break;
		case 12:	pTheItem->m_infoType.ucGem1				= (unsigned char)dwData;	break;
		case 13:	pTheItem->m_infoType.uLuck				= (int)dwData;				break;
		case 14:	pTheItem->m_infoType.ucMagic1			= (unsigned char)dwData;	break;
		case 15:	pTheItem->m_infoType.ucMagic2			= (unsigned char)dwData;	break;
		case 16:	pTheItem->m_infoType.ucMagic3			= (unsigned char)dwData;	break;
		case 17:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_ucData2B4	= (unsigned char)dwData;	break;
		case 18:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_ucData2B5	= (unsigned char)dwData;	break;
		case 19:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData270	= (unsigned short)dwData;	break;
		case 20:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData274	= dwData;					break;
		case 21:	pTheItem->m_dwData2A8					= dwData;					break;
		case 22:
			if (pTheItem->m_pEudemonInfo)
				pTheItem->m_pEudemonInfo->m_dwData2AC = dwData;
			if (m_pInfo->dwAction == 11)
				RoleDataQueryEx()->SaveBatch(m_pInfo->setEudemonAttrib[i].dwAttributeData);
			break;
		case 23:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData31C	= dwData;	break;
		case 24:
			{
				DWORD dwOldStar = pTheItem->GetData2B0();
				if (pTheItem->m_pEudemonInfo)
					pTheItem->m_pEudemonInfo->m_dwData2B0 = dwData;
				CPet* pStarPet = g_objHero.GetPetByItemID(pTheItem->GetID());
				if (pStarPet)
				{
					pStarPet->m_dwStar = ((int)pTheItem->GetData2B0() / 100 < 0) ? 0 : (int)pTheItem->GetData2B0() / 100;
					if ((int)pTheItem->GetData2B0() / 100 > (int)dwOldStar / 100)
					{
						if (g_objHero.GetPetByItemID(pTheItem->GetID()))
						{
							if (!pStarPet->m_objEffect.TestEffect("eudstartup"))
								pStarPet->m_objEffect.Add("eudstartup", 0, 0, pStarPet->GetLook(), 0);
						}
					}
				}
				COUNSELLOR_INFO* pCounsellor = CounsellorQuery()->GetActive(m_pInfo->idItem);
				if (pCounsellor)
					pCounsellor->nStar	=m_pInfo->setEudemonAttrib[i].dwAttributeData;
				pCounsellor = CounsellorQuery()->GetInfo(m_pInfo->idItem);
				if (pCounsellor)
					pCounsellor->nStar	=m_pInfo->setEudemonAttrib[i].dwAttributeData;
				if (m_pInfo->dwAction == 1 && dwOldStar == 0)
					g_objHero.ShowLunarHintItem(pTheItem->GetID());
			}
			break;
		case 25:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData2B8[0]	= dwData;	break;
		case 26:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData2B8[1]	= dwData;	break;
		case 27:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData2B8[2]	= dwData;	break;
		case 28:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData2B8[3]	= dwData;	break;
		case 29:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[0]	= (unsigned short)dwData;	break;
		case 30:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[1]	= (unsigned short)dwData;	break;
		case 31:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[2]	= (unsigned short)dwData;	break;
		case 32:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[3]	= (unsigned short)dwData;	break;
		case 33:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[4]	= (unsigned short)dwData;	break;
		case 34:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[5]	= (unsigned short)dwData;	break;
		case 35:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2C8[6]	= (unsigned short)dwData;	break;
		case 36:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[4]	= (unsigned short)dwData;	break;
		case 37:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[0]	= (unsigned short)dwData;	break;
		case 38:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[1]	= (unsigned short)dwData;	break;
		case 39:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[2]	= (unsigned short)dwData;	break;
		case 40:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[3]	= (unsigned short)dwData;	break;
		case 41:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[5]	= (unsigned short)dwData;	break;
		case 42:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2D6[6]	= (unsigned short)dwData;	break;
		case 43:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[0]	= (unsigned short)dwData;	break;
		case 44:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[1]	= (unsigned short)dwData;	break;
		case 45:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[2]	= (unsigned short)dwData;	break;
		case 46:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[3]	= (unsigned short)dwData;	break;
		case 47:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[4]	= (unsigned short)dwData;	break;
		case 48:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[5]	= (unsigned short)dwData;	break;
		case 49:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_usData2E4[6]	= (unsigned short)dwData;	break;
		case 50:
			if (pTheItem->m_pEudemonInfo)
				pTheItem->m_pEudemonInfo->m_usData2E4[7] = (unsigned short)dwData;
			pTheItem->m_dwData390 = m_pInfo->setEudemonAttrib[i].dwAttributeData & 0xFF000000;
			break;
		case 51:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData80	= dwData;	break;
		case 52:	pTheItem->SetData28(dwData);	break;
		case 53:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData2C	= dwData;	break;
		case 54:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData14	= dwData;	break;
		case 55:
			u64Data30 |= (unsigned __int64)dwData << 32;
			if (pTheItem->m_pEudemonInfo)
			{
				pTheItem->m_pEudemonInfo->m_dwData30 = (DWORD)u64Data30;
				pTheItem->m_pEudemonInfo->m_dwData34 = (DWORD)(u64Data30 >> 32);
			}
			break;
		case 56:	if (pTheItem->m_pEudemonInfo) pTheItem->m_pEudemonInfo->m_dwData18	= dwData;	break;
		case 57:
			pTheItem->SetData0B4(dwData);
			if (pThePet)
				pThePet->m_dwData1500 = m_pInfo->setEudemonAttrib[i].dwAttributeData;
			break;
		case 58:
			g_objHero.ShowLunarHintPlace(m_pInfo->idItem, dwData);
			break;
		default:
			break;
		}
	}

	if (m_pInfo->dwAction == 7)
		::PostCmd(CMD_NORMAL + 412, 0);
	else if (m_pInfo->dwAction == 11)
		::PostCmd(CMD_NORMAL + 438, pTheItem->GetID());
	else if (m_pInfo->dwAction == 12 || m_pInfo->dwAction == 13)
	{
		pTheItem->SetData0AC(1);
		CItem* pItem3 = g_objHero.m_objPackage3.GetItem(pTheItem->GetID());
		if (pItem3)
		{
			pItem3->SetData0AC(pTheItem->GetData0AC());
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_dwData2B8[3] = pTheItem->GetData2C4();
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_dwData2B8[0] = pTheItem->GetData2B8() / 100 % 100 * 100 + pTheItem->GetData2B8() % 100;
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_dwData2B8[1] = pTheItem->GetData2BC() / 100 % 100 * 100 + pTheItem->GetData2BC() % 100;
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_dwData2B8[2] = pTheItem->GetData2C0() / 100 % 100 * 100 + pTheItem->GetData2C0() % 100;
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[4] = pTheItem->GetData2D6(4);
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[0] = pTheItem->GetData2D6(0);
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[1] = pTheItem->GetData2D6(1);
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[2] = pTheItem->GetData2D6(2);
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[3] = pTheItem->GetData2D6(3);
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[5] = pTheItem->GetData2D6(5);
			if (pItem3->m_pEudemonInfo)
				pItem3->m_pEudemonInfo->m_usData2D6[6] = pTheItem->GetData2D6(6);
			pItem3->m_infoType.uLuck = pTheItem->m_infoType.uLuck;
		}
		::PostCmd(CMD_FLASHPACKAGEITEM, 0);
	}
	else
		::PostCmd(CMD_NORMAL + 130, 0);
}
