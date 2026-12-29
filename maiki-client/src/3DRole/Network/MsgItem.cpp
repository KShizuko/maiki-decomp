#include "AllMsg.h"
#include "hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3dgamemap.h"
#include "gameplayerset.h"
#include "Pet.h"
#include "3DMapEffect.h"
#include "3DRoleDataEx.h"
#include "RecordMap.h"
#include "MyGameDataImp.h"

CMsgItem::CMsgItem()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgItem::~CMsgItem()
{

}

BOOL CMsgItem::Create(OBJID id, DWORD dwData, int nAction)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;

	m_pInfo->id			=id;
	if (nAction == 0x29 || nAction == 0x32 || nAction == 0x3E || nAction == 0x3B)
		m_pInfo->dwData2	=dwData;
	else
		m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=nAction;

	return true;
}

BOOL CMsgItem::Create(OBJID id, int nAction)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;

	m_pInfo->id			=id;
	m_pInfo->usAction	=nAction;

	return true;
}

BOOL CMsgItem::CreateEx(OBJID id, DWORD dwData, USHORT usAction, DWORD dwData2)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;

	m_pInfo->id			=id;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData2	=dwData2;

	return true;
}

BOOL CMsgItem::Create(OBJID id, USHORT usPosX, USHORT usPosY, int nAction)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;

	m_pInfo->id			=id;
	m_pInfo->usPosX		=usPosX;
	m_pInfo->usPosY		=usPosY;
	m_pInfo->usAction	=nAction;

	return true;
}

BOOL CMsgItem::Create(OBJID id, DWORD data, USHORT usAction, USHORT usData10, UCHAR ucData12)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;
	m_pInfo->id			=id;
	m_pInfo->dwData		=data;
	m_pInfo->usAction	=usAction;
	m_pInfo->usData10	=usData10;
	m_pInfo->ucData12	=ucData12;
	m_pInfo->ucData13	=2;
	return true;
}

BOOL CMsgItem::Create(OBJID id, DWORD data, USHORT usAction, USHORT usData10, UCHAR ucData12, UCHAR ucData13)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;
	m_pInfo->id			=id;
	m_pInfo->dwData		=data;
	m_pInfo->usAction	=usAction;
	m_pInfo->usData10	=usData10;
	m_pInfo->ucData12	=ucData12;
	m_pInfo->ucData13	=ucData13;
	return true;
}

BOOL CMsgItem::CreatePos(OBJID id, DWORD dwData2, USHORT usPosX, USHORT usPosY, USHORT usAction)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ITEM;
	m_pInfo->id			=id;
	m_pInfo->dwData2	=dwData2;
	m_pInfo->usPosX		=usPosX;
	m_pInfo->usPosY		=usPosY;
	m_pInfo->usAction	=usAction;
	return true;
}

BOOL CMsgItem::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_ITEM != this->GetType())
		return false;

	return true;
}

void CMsgItem::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process MsgItem, ItemID:%d, ItemAction:%d",
								m_pInfo->id,
								m_pInfo->nAction);
#endif
	switch(m_pInfo->usAction)
	{
	case ITEMACT_DROP:
		{
			g_objHero.DelItem(m_pInfo->id, true);
			::PostCmd(CMD_FLASHITEM);
		}
		break;
	case ITEMACT_QUERYMONEYSAVED:
		{
			g_objHero.SetSavedMoney(((__int64)m_pInfo->dwData2 << 32) + m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 626);
		}
	case ITEMACT_EQUIP:
		{
			CItem* pNewEquipment = g_objHero.GetItem(m_pInfo->id);
			if (pNewEquipment)
			{
				g_objHero.DelItem(pNewEquipment->GetID(), _DEL_PT);

				int nPosition = m_pInfo->dwData;
				CItem* pItem = g_objHero.GetEquipment(nPosition);
				if (pItem)
					g_objHero.AddItem(pItem, false);
				g_objHero.SetEquipment(nPosition, pNewEquipment);
				if ( nPosition == ITEMPOSITION_SPRITE )
				{
					g_objHero.SetSpriteEffect( pNewEquipment->GetLevelRequired() * 5 + pNewEquipment->GetProfessionRequired() ) ;
				}

				::PostCmd(CMD_FLASHITEM);
				::PostCmd(CMD_FLASHEQUIPMENT);
			}
		}
		break;
	case ITEMACT_UNEQUIP:
		{
			CItem* pItem = g_objHero.GetEquipment(m_pInfo->dwData);
			if (pItem)
			{
				int nPosition = m_pInfo->dwData;
				g_objHero.SetEquipment(nPosition, NULL);
				g_objHero.AddItem(pItem, false);

				if ( nPosition == ITEMPOSITION_SPRITE )
				{
					g_objHero.SetSpriteEffect( 255 ) ;
				}
				::PostCmd(CMD_FLASHITEM);
				::PostCmd(CMD_FLASHEQUIPMENT);
			}
		}
		break;
	case ITEMACT_DURABILITY:
		{
			int nPosition = m_pInfo->id;
			CItem* pItem = g_objHero.GetEquipment(nPosition);
			if (pItem)
			{
				pItem->SetAmount(m_pInfo->dwData);
				if ((int)m_pInfo->dwData / 100 <= 10)
				{
					::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x800), 0);
				}
				::PostCmd(CMD_FLASHEQUIPMENT);
			}
		}
		break;
	case ITEMACT_DROPEQUIPMENT:
		{
			int nPosition = m_pInfo->dwData;
			CItem* pItem = g_objHero.GetEquipment(nPosition);
			if (pItem)
			{
				MYASSERT (pItem->GetID() == m_pInfo->id);
				g_objHero.SetEquipment(nPosition, NULL);

				SAFE_DELETE (pItem);

				::PostCmd(CMD_FLASHEQUIPMENT);
			}
		}
		break;
	case ITEMACT_BOOTH_ADD:
		{
			g_objHero.m_objBoothManager.AddItem(m_pInfo->id, m_pInfo->dwData, false, false);
		}
		break;
	case ITEMACT_BOOTH_DEL:
		{
			if(m_pInfo->dwData == g_objHero.m_objBooth.GetID())
			{
				g_objHero.m_objBooth.DelItem(m_pInfo->id);
			}
			if(m_pInfo->dwData == g_objHero.m_objBoothManager.GetID())
			{
				g_objHero.m_objBoothManager.DelItem(m_pInfo->id, m_pInfo->ucData12);
			}
			g_objHero.m_objBooth2.DelItem(m_pInfo->id);
		}
		break;
	case ITEMACT_117:
		{
			if(m_pInfo->dwData == g_objHero.m_wData5FD0)
				g_objHero.m_objBooth2.DelItem(m_pInfo->id);
			g_objHero.m_objBooth.DelItem(m_pInfo->id);
			if(m_pInfo->dwData == g_objHero.m_objBoothManager.GetData04())
				g_objHero.m_objBoothManager.DelItem(m_pInfo->id, m_pInfo->ucData12);
		}
		break;
	case ITEMACT_BOOTH_BUY:
		{
			if(m_pInfo->dwData == g_objHero.m_objBooth.GetID())
			{
				g_objHero.m_objBooth.DelItem(m_pInfo->id);
			}
		}
		break;
	case ITEMACT_116:
		{
			if(m_pInfo->dwData == g_objHero.m_objBooth2.GetID())
				g_objHero.m_objBooth2.DelItem(m_pInfo->id);
		}
		break;
	case ITEMACT_SYNCHRO_AMOUNT:
		{
			CItem* pItem = g_objHero.GetItem(m_pInfo->id, false);
			if(pItem)
				pItem->SetAmount(m_pInfo->dwData);
			::PostCmd(CMD_FLASHITEM);
			::PostCmd(CMD_FLASHEQUIPMENT);
		}
		break;
	case ITEMACT_EUDEMON_EVOLVE:
	case ITEMACT_EUDEMON_EVOLVE2:
		::PostCmd(CMD_EVOMONSTER_SUC);
		break;
	case ITEMACT_ATTACH_EUDEMON:
		{
			CItem* pItem = g_objHero.GetItem(m_pInfo->id);
			if (pItem && pItem->GetPackageType () == 1)
			{
				g_objHero.AddPetItem(m_pInfo->id);
				g_objHero.AttachPetMagic(m_pInfo->id);
				::PostCmd(CMD_FLASH_MAGIC);
				char szMsg[256]="";
				sprintf(szMsg, GameDataSetQuery()->GetStr(100172),pItem->GetMonsterName ());
				g_objGameMsg.AddMsg (szMsg, 0x7D5, 0xFF0000, 0, 0);
			}
			::PostCmd(CMD_FLASH_PETSTATUS);
		}
		break;
	case ITEMACT_DETACH_EUDEMON:
		{
			CItem* pItem = g_objHero.GetItem (m_pInfo->id);
			if(pItem && pItem->GetPackageType () == 1 && g_objHero.HasPetItem(m_pInfo->id))
			{
				g_objHero.DelPetItem(m_pInfo->id);
				g_objHero.ResetPetMagic(m_pInfo->id);
				::PostCmd(CMD_FLASH_MAGIC);
				char szMsg[256]="";
				sprintf(szMsg, GameDataSetQuery()->GetStr(100173),pItem->GetMonsterName ());
				g_objGameMsg.AddMsg (szMsg, 0x7D5, 0xFF0000, 0, 0);
			}
			::PostCmd(CMD_FLASH_PETSTATUS, 3);
		}
		break;
	case ITEMACT_CALL_EUDEMON:
		{
			if (m_pInfo->dwData < CALLPETID_FIRST || m_pInfo->dwData > CALLPETID_LAST)
				break;
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->dwData);
			if (!pPlayer)
				break;
			PetRankInfo* pRank = ((CPet*)pPlayer)->GetRankInfo();
			if (pRank && pRank->usShow != 0)
			{
				DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo((pRank->usType+300)*1000+pRank->usLevel, 2);
				if (pInfo && pInfo->setStr.size() >= 3)
				{
					pPlayer->m_objEffect.Add(pInfo->setStr[2].c_str(), false, 0, pPlayer->GetLook());
					((CPet*)pPlayer)->SetRankEffectTime(::TimeGet());
				}
			}
			if (((CPet*)pPlayer)->m_dwData14FC == 5 && !pPlayer->m_objEffect.TestEffect("thundergoout"))
				pPlayer->m_objEffect.Add("thundergoout", false, 0, pPlayer->GetLook());
		}
		break;
	case ITEMACT_KILL_EUDEMON:
		{
			if (m_pInfo->dwData < CALLPETID_FIRST || m_pInfo->dwData > CALLPETID_LAST)
				break;
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->dwData);
			if(pPlayer)
			{
				CStateFlag* pFlag = g_objHero.QueryStateFlag();
				if (!(pFlag && pFlag->CheckState()) || pPlayer->IsMyPet())
				{
					CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
					if (!pLayer)
						return;
					CMyPos posWorld;
					pPlayer->GetWorldPos(posWorld);
					pPlayer->m_objEffect.Add("CallbackPet", false, 0, pPlayer->GetLook());
					C3DMapEffect* pObj = C3DMapEffect::CreateNew(posWorld, "CallbackPet");
					if(pObj)
						pLayer->AddMapObj(pObj);
				}

				if (pPlayer->IsMyPet())
				{
					char szMsg[256]="";
					sprintf(szMsg, GameDataSetQuery()->GetStr(100175),pPlayer->GetName ());
					g_objGameMsg.AddMsg (szMsg, 0x7D5, 0xFF0000, 0, 0);
				}
			}
		}
		break;
	case ITEMACT_MOTION_QUERY:
		{
			g_objHero.SetData52A8(m_pInfo->dwData);
		}
		break;
	case ITEMACT_POST_493:
		::PostCmd(CMD_NORMAL + 171);
		break;
	case ITEMACT_POST_494:
		::PostCmd(CMD_NORMAL + 172);
		break;
	case ITEMACT_EUDEMON_DELMAGIC:
		{
			CPet* pPet = g_objHero.GetPetByItemID(m_pInfo->id);
			if (pPet)
				pPet->DelMagic(m_pInfo->dwData2);
			pPet = g_objHero.GetPetByItem(m_pInfo->id, 0);
			if (pPet)
				pPet->DelMagic(m_pInfo->dwData2);
			::PostCmd(CMD_FLASH_PETSTATUS);
		}
		break;
	case ITEMACT_POST_4A0:
		::PostCmd(CMD_NORMAL + 184, m_pInfo->id);
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x80), 0);
		break;
	case ITEMACT_EUDEMON_EFFECT:
		{
			CPet* pPet = g_objHero.GetPetByItemID(m_pInfo->id);
			if (!pPet)
				break;
			pPet->m_objEffect.Add("other125", false, 0, pPet->GetLook());
			if (pPet->IsMyPet())
				::PostCmd(CMD_NORMAL + 195, pPet->GetID());
		}
		break;
	case ITEMACT_TALENT_GAIN:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->id);
			if (!pPlayer)
				break;
			pPlayer->m_objEffect.Add("talentgain");
			TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo(m_pInfo->dwData2);
			if (m_pInfo->dwData == g_objHero.GetID())
			{
				if (!pInfo)
					break;
				char szMsg[256]="";
				const char* pszTalent = pInfo->strName.c_str();
				sprintf(szMsg, GameDataSetQuery()->GetStr(110029), pPlayer->GetName(), pszTalent);
				g_objGameMsg.AddMsg (szMsg, 0x7D5, 0xFF0000, 0, 0);
			}
			else
			{
				CPlayer* pOwner = g_objPlayerSet.GetPlayer(m_pInfo->dwData);
				if (!pOwner || !pInfo)
					break;
				char szMsg[256]="";
				const char* pszTalent = pInfo->strName.c_str();
				const char* pszOwner = pOwner->GetName();
				const char* pszRole = pPlayer->GetName();
				sprintf(szMsg, GameDataSetQuery()->GetStr(110042), pszOwner, pszRole, pszTalent);
				g_objGameMsg.AddMsg (szMsg, 0x7D5, 0xFF0000, 0, 0);
			}
		}
		break;
	case ITEMACT_DATA_50:
		{
			g_objHero.m_wData523C = (WORD)((m_pInfo->dwData >> 4) & 0xFF);
			g_objHero.m_dwData5240 = m_pInfo->dwData >> 12;
			::PostCmd(CMD_NORMAL + 203, 0);
		}
		break;
	case ITEMACT_DATA_51:
		{
			g_objHero.m_wData523C = (WORD)((m_pInfo->dwData >> 4) & 0xFF);
			g_objHero.m_dwData5240 = m_pInfo->dwData >> 12;
			::PostCmd(CMD_NORMAL + 203, 1);
			::PostCmd(CMD_NORMAL + 819);
			g_objHero.m_dwData6230 = m_pInfo->dwData2;
			CPet* pPet = g_objHero.GetPet(m_pInfo->dwData2, 0);
			CItem* pItem = pPet ? g_objHero.GetItem(pPet->GetItemID(), true) : NULL;
			if (pItem && pItem->m_pEudemonInfo)
				pItem->m_pEudemonInfo->m_dwData24 = m_pInfo->dwData & 0x0F;
		}
		break;
	case ITEMACT_BOOTH_ADD_EMONEY:
		{
			g_objHero.m_objBoothManager.AddItem(m_pInfo->id, m_pInfo->dwData, false, true);
		}
		break;
	case ITEMACT_DATA_54:
		{
			g_objHero.m_dwData5250 = m_pInfo->dwData & 0x0F;
			g_objHero.m_wData523C = (WORD)((m_pInfo->dwData >> 4) & 0xFF);
			::PostCmd(CMD_NORMAL + 206, 2);
			::PostCmd(CMD_NORMAL + 819);
		}
		break;
	case ITEMACT_POST_4B6:
		{
			CPet* pPet = g_objHero.GetPet(m_pInfo->id, 0);
			CItem* pItem = pPet ? g_objHero.GetItem(pPet->GetItemID(), true) : NULL;
			if (pItem && pItem->m_pEudemonInfo)
				pItem->m_pEudemonInfo->m_dwData24++;
			::PostCmd(CMD_NORMAL + 206, 3);
			::PostCmd(CMD_NORMAL + 819);
		}
		break;
	case ITEMACT_DATA1268:
		{
			g_objHero.SetData1268((BYTE)m_pInfo->dwData);
			if (m_pInfo->dwData < 2 && g_hGameWnd)
				::SendMessage(g_hGameWnd, WM_MY_MESSAGE, CMD_NORMAL + 212, 0);
			if (m_pInfo->dwData >= 2)
				g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr(110027), 0x7D5, 0xFF0000, 0, 0);
		}
		break;
	case ITEMACT_SUPERBALL:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->id, true);
			if (!pPlayer)
				break;
			if (m_pInfo->dwData == 0)
				pPlayer->m_objEffect.Add("superball01");
			else
				pPlayer->m_objEffect.Add("superball02");
		}
		break;
	case ITEMACT_DATA_62:
		{
			g_objHero.m_wData5244 = (WORD)(m_pInfo->dwData & 0x0F);
			::PostCmd(CMD_NORMAL + 203, 2);
			CPet* pPet = g_objHero.GetPet(m_pInfo->dwData2, 0);
			CItem* pItem = pPet ? g_objHero.GetItem(pPet->GetItemID(), true) : NULL;
			if (pItem && pItem->m_pEudemonInfo)
				pItem->m_pEudemonInfo->m_dwData24 = m_pInfo->dwData & 0x0F;
		}
		break;
	case ITEMACT_104:
		{
			CPet* pPet = g_objHero.GetPet(m_pInfo->dwData2, 0);
			if (!pPet)
				break;
			CItem* pItem = g_objHero.GetItem(pPet->GetItemID(), true);
			if (!pItem)
				break;
			if (pItem->m_pEudemonInfo)
				pItem->m_pEudemonInfo->m_dwData24 = m_pInfo->dwData & 0x0F;
			if (m_pInfo->id == 1)
				::PostCmd(CMD_NORMAL + 206, 3);
			else if (m_pInfo->id == 2 || m_pInfo->id == 3)
				::PostCmd(CMD_NORMAL + 203, 1);
			if (m_pInfo->dwData & 0x0FF0)
			{
				char szMsg[255]="";
				sprintf(szMsg, GameDataSetQuery()->GetStr(100178), pItem->GetMonsterName());
				g_objGameMsg.AddMsg (szMsg, 0x7D5, 0xFF0000, 0, 0);
			}
			::PostCmd(CMD_NORMAL + 819);
		}
		break;
	case ITEMACT_107:
		{
			DWORD dwStar = m_pInfo->dwData / 100;
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->id);
			if (pPlayer && (int)dwStar >= 20
					&& pPlayer->GetID() >= CALLPETID_FIRST && pPlayer->GetID() <= CALLPETID_LAST
					&& !pPlayer->m_objEffect.TestEffect("eudstartup"))
				pPlayer->m_objEffect.Add("eudstartup", false, 0, pPlayer->GetLook());
			CPlayer* pRole = g_objPlayerSet.GetPlayer(m_pInfo->dwData2, true);
			if (pRole)
			{
				const StarUpInfo* pInfo = RoleDataQueryEx()->GetStarUpInfo(dwStar);
				if (pInfo && pInfo->nDigit[2] > 0)
				{
					char szEffect[4][20] = {"FF15", "FF13", "FF12", "FF17"};
					pRole->m_objEffect.Add(szEffect[pInfo->nDigit[2]-1], false, 0, pRole->GetLook());
				}
			}
			if (m_pInfo->dwData2 == g_objHero.GetID())
			{
				g_objHero.ShowRiseStar(dwStar);
			}
		}
		break;
	case ITEMACT_111:
		{
			CPlayer* pRole = NULL;
			if (m_pInfo->id == g_objHero.GetID())
			{
				g_objHero.m_dwData6314 = m_pInfo->dwData;
				g_objHero.SetData6318(m_pInfo->dwData2);
				::PostCmd(CMD_FLASH_PETSTATUS);
				pRole = &g_objHero;
			}
			else
				pRole = g_objPlayerSet.GetPlayer(m_pInfo->id);
			if (pRole)
			{
				if (pRole->IsFlying())
					pRole->SetFlyOffset(g_nFlyOffset);
				pRole->m_objEffect.Add("ridedown", false, 0, pRole->GetLook());
				pRole->SetMount(0);
				pRole->m_Info.dwData84 = 0;
				pRole->m_Info.dwData8C = 0;
				pRole->m_Info.dwData88 = 0;
				pRole->m_Info.dwData90 = 0;
				pRole->m_Info.dwDataD4 = 0;
				pRole->SetZoomPercent(100);
			}
			RoleDataQuery()->PlaySound("10348", 0, 0, 0, 0, 100);
		}
		break;
	case ITEMACT_112:
		{
			if (m_pInfo->dwData == 1)
				::PostCmd(CMD_NORMAL + 824);
			else if (m_pInfo->dwData == 2)
				g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr(160535), 0x7D5, 0xFF0000, 0, 0);
		}
		break;
	case ITEMACT_113:
		{
			g_objHero.m_dwData63A0 = m_pInfo->dwData;
			g_objHero.m_dData6398 = (__int64)m_pInfo->dwData2 * 0.001;
			::PostCmd(CMD_NORMAL + 825);
		}
		break;
	}
}
