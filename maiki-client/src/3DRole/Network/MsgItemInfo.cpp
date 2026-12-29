#include "AllMsg.h"
#include "Item.h"
#include "Hero.h"
#include "FeatureHub.h"
#include <new>

CMsgItemInfo::CMsgItemInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgItemInfo::~CMsgItemInfo()
{

}

BOOL CMsgItemInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ITEMINFO != this->GetType())
		return false;

	return true;
}

void CMsgItemInfo::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process CMsgItemInfo, ItemID:%u, ItemType:%u, Action:%u",
						m_pInfo->id,
						m_pInfo->dwType,
						m_pInfo->ucAction);

#endif

	if (m_pInfo->ucStatus & 0x20)
		::PostCmd(CMD_NORMAL + 211, 3);

	switch(m_pInfo->ucAction)
	{
	case ITEMINFO_OTHERPLAYER_EQUIPMENT:
		{
			if(m_pInfo->ucPosition == ITEMPOSITION_BACKPACK)
				return;
			CItem* pItem	=new (std::nothrow) CItem;
			if (!pItem)
				return;
			if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
			{
				SAFE_DELETE(pItem);
				return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
				pItem->m_dwData318 = m_pInfo->nData;
				pItem->m_dwData340 = m_pInfo->dwData20;
			}
			if (pItem->GetPackageType() == 0
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				strcpy(pItem->m_szData294, szName);
			}
			pItem->m_dwData390 = m_pInfo->ucData35;

			if(!g_objHero.m_objPlayerDummy.SetEquipment(m_pInfo->ucPosition, pItem))
				SAFE_DELETE(pItem);
			::PostCmd(CMD_FLASH_OTHERPLAYER_EQUIPMENT);
		}
		break;
	case ITEMINFO_ADDITEM:
		{
			CItem* pItem	=new (std::nothrow) CItem;
			if (!pItem)
				return;
			if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
			{
				SAFE_DELETE(pItem);
				return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[16];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetPosition(m_pInfo->ucPosition);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				pItem->m_dwData340 = m_pInfo->dwData20;
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
			}
			pItem->m_dwData390 = m_pInfo->ucData35;
			if (pItem->GetPackageType() == 0)
			{
				if (m_StrPacker.GetStrAmount()>0)
				{
					char szName[_MAX_NAMESIZE];
					m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
					strcpy(pItem->m_szData294, szName);
				}
				pItem->m_dwData318 = m_pInfo->nData;
			}

			switch(m_pInfo->ucPosition)
			{
			case ITEMPOSITION_BACKPACK:
			case ITEMPOSITION_GHOSTGEM_PACK:
			case ITEMPOSITION_EUDEMONEGG_PACK:
			case ITEMPOSITION_EUDEMON_PACK:
				{
					if(g_objHero.GetItem(m_pInfo->id))
						g_objHero.DelItem(m_pInfo->id);
					if (m_pInfo->ucData36 == 4)
					{
						::PostCmd(CMD_NORMAL + 950, pItem->GetTypeID());
						FeatureHubQuery()->KeepItem(pItem);
					}
					else
					{
						BOOL bAdded;
						if (m_pInfo->ucData36 == 3)
							bAdded = g_objHero.AddItem(pItem, false);
						else
							bAdded = g_objHero.AddItem(pItem, true);
						if(!bAdded)
						{
							SAFE_DELETE(pItem);
						}
						else
						{
							::PostCmd(CMD_FLASHITEM);
						}
					}
					if (m_pInfo->ucData36 != 4)
					{
						if (m_pInfo->ucPosition == ITEMPOSITION_BACKPACK || m_pInfo->ucPosition == ITEMPOSITION_GHOSTGEM_PACK)
						{
							g_objHero.m_dwGainAmount		= 0;
							g_objHero.m_idGainItemType	= m_pInfo->dwType;
							g_objHero.m_dwGainItemTime	= ::TimeGet();
						}
						else
						{
							g_objHero.m_idGainEudemonType	= m_pInfo->dwType;
							g_objHero.m_dwGainEudemonTime	= ::TimeGet();
						}
					}
				}
				break;
			default:
				g_objHero.SetEquipment(m_pInfo->ucPosition, pItem);
				break;
			}

			if (g_objHero.m_bCanSetHelpTips)
				g_objHero.SetHelpTip(pItem->GetTypeID());
			if (pItem->GetPackageType() == 2)
				::PostCmd(CMD_NORMAL + 240);
		}
		break;

	case ITEMINFO_TRADE:
		{
			CItem* pItem	=new (std::nothrow) CItem;
			if (!pItem)
				return;
			if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
			{
				SAFE_DELETE(pItem);
				return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
				pItem->m_dwData318 = m_pInfo->nData;
				pItem->m_dwData340 = m_pInfo->dwData20;
			}
			pItem->m_dwData390 = m_pInfo->ucData35;
			if (pItem->GetPackageType() == 0
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				strcpy(pItem->m_szData294, szName);
			}

			g_objHero.AddPlayerTradeItem(pItem);
		}
		break;

	case ITEMINFO_UPDATE:
	case ITEMINFO_UPDATE2:
		{
			CItem* pItem = g_objHero.GetItem(m_pInfo->id, false);
			if (!pItem)
			{
				pItem = g_objHero.SearchEquipment(m_pInfo->id);

				if (!pItem)
				{
					pItem = FeatureHubQuery()->GetItem2C4ById(m_pInfo->id);
					if (!pItem)
						return;
				}
			}

			if (pItem->GetTypeID() != m_pInfo->dwType)
			{
				if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
					return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				pItem->m_dwData340 = m_pInfo->dwData20;
				if (pItem->TestData340(2) || pItem->TestData340(1))
					FeatureHubQuery()->DelItem2C4(pItem->GetID());
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
			}
			pItem->m_dwData390 = m_pInfo->ucData35;
			if (pItem->GetPackageType() == 0)
			{
				if (m_StrPacker.GetStrAmount()>0)
				{
					char szName[_MAX_NAMESIZE];
					m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
					strcpy(pItem->m_szData294, szName);
				}
				pItem->m_dwData318 = m_pInfo->nData;
				if ((pItem->IsExpball() || pItem->IsExpcrystal())
						&& m_pInfo->nData >= 1000000)
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(140306));
			}

			if (g_objHero.GetItem(m_pInfo->id))
			{
				if (pItem->GetTypeID() % 10000000 / 10000 == 107)
					::PostCmd(CMD_FLASHITEM, 1);
				else
					::PostCmd(CMD_FLASHITEM);
			}
			else
			{
				g_objHero.SetEquipment(m_pInfo->ucPosition, pItem);
				::PostCmd(CMD_FLASHEQUIPMENT);
			}
			if (FeatureHubQuery()->GetData30C())
				FeatureHubQuery()->UpdateEntry2F8(pItem);
		}
		break;
	case ITEMINFO_AUCTION:
		{
			CItem* pItem = g_objHero.GetAuctionItem();
			if(!pItem)
			{
				pItem = new (std::nothrow) CItem;
				if (!pItem)
					return;
				if(!pItem->Create(m_pInfo->id,m_pInfo->dwType))
				{
					SAFE_DELETE(pItem);
					return;
				}
			}

			if (pItem->GetTypeID() != m_pInfo->dwType)
			{
				if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
					return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
				pItem->m_dwData318 = m_pInfo->nData;
				pItem->m_dwData340 = m_pInfo->dwData20;
			}
			pItem->m_dwData390 = m_pInfo->ucData35;
			if (pItem->GetPackageType() == 0
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				strcpy(pItem->m_szData294, szName);
			}

			g_objHero.SetAuctionItem(pItem);
			::PostCmd(CMD_ACTION_FLASHAUCTION);
		}
		break;
	case ITEMINFO_PLAYERDUMMY_PET:
		{
			if (m_pInfo->idOwner != g_objHero.m_objPlayerDummy.GetDummyTemplate())
				break;
			CItem* pItem	=new (std::nothrow) CItem;
			if (!pItem)
				return;
			if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
			{
				SAFE_DELETE(pItem);
				return;
			}
			if (pItem->GetPackageType() != 1)
				return;
			if (m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
			}
			g_objHero.AddItem4628(pItem);
		}
		break;
	case ITEMINFO_HERO1C00:
		{
			CItem* pItem = g_objHero.GetItem1C00();
			if (!pItem)
			{
				pItem = new (std::nothrow) CItem;
				if (!pItem)
					return;
				if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
				{
					SAFE_DELETE(pItem);
					return;
				}
			}

			if (pItem->GetTypeID() != m_pInfo->dwType || pItem->GetID() != m_pInfo->id)
			{
				if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
					return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetData0AC(0);
			}
			g_objHero.SetItem1C00(pItem);
		}
		break;
	case ITEMINFO_HERO6714:
		{
			CItem* pItem	=new (std::nothrow) CItem;
			if (!pItem)
				return;
			if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
			{
				SAFE_DELETE(pItem);
				return;
			}

			if (pItem->GetTypeID() != m_pInfo->dwType)
			{
				if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
					return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
				pItem->m_dwData318 = m_pInfo->nData;
				pItem->m_dwData340 = m_pInfo->dwData20;
			}
			pItem->m_dwData390 = m_pInfo->ucData35;
			if (pItem->GetPackageType() == 0
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				strcpy(pItem->m_szData294, szName);
			}

			g_objHero.SetItem6714(pItem);
			::PostCmd(CMD_NORMAL + 480);
		}
		break;
	case ITEMINFO_ADDITEM2:
		{
			CItem* pItem	=new (std::nothrow) CItem;
			if (!pItem)
				return;
			if (!pItem->Create(m_pInfo->id, m_pInfo->dwType))
			{
				SAFE_DELETE(pItem);
				return;
			}

			if (pItem->GetPackageType() == 1
				&& m_StrPacker.GetStrAmount()>0)
			{
				char szName[_MAX_NAMESIZE];
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
				pItem->SetMonsterName(szName);
				pItem->SetStatus(m_pInfo->ucStatus);
			}
			if (pItem->GetPackageType() != 1)
			{
				pItem->SetAmount(m_pInfo->usAmount);
				pItem->SetPosition(m_pInfo->ucPosition);
				pItem->SetAmountLimit(m_pInfo->usAmountLimit);
				pItem->SetStatus(m_pInfo->ucStatus);
				pItem->SetGem1(m_pInfo->ucGem1);
				pItem->SetGem2(m_pInfo->ucGem2);
				pItem->SetMagic1(m_pInfo->ucMagic1);
				pItem->SetMagic2(m_pInfo->ucMagic2);
				pItem->SetMagic3(m_pInfo->ucMagic3);
				pItem->SetGemAtkType(m_pInfo->dwGemAtkType);
				pItem->SetWarGhostExp(m_pInfo->dwWarGhostExp);
				pItem->SetAvailabeTime(m_pInfo->dwAvailabeTime);
				pItem->SetMonsterGrow(m_pInfo->nData);
				pItem->m_dwData340 = m_pInfo->dwData20;
				for (int i = 0; i < 5; i++)
					pItem->RefData280(i) = m_pInfo->ucData2C[i];
			}
			pItem->m_dwData390 = m_pInfo->ucData35;
			if (pItem->GetPackageType() == 0)
			{
				if (m_StrPacker.GetStrAmount()>0)
				{
					char szName[_MAX_NAMESIZE];
					m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
					strcpy(pItem->m_szData294, szName);
				}
				pItem->m_dwData318 = m_pInfo->nData;
			}

			switch(m_pInfo->ucPosition)
			{
			case ITEMPOSITION_BACKPACK:
			case ITEMPOSITION_GHOSTGEM_PACK:
			case ITEMPOSITION_EUDEMONEGG_PACK:
			case ITEMPOSITION_EUDEMON_PACK:
				{
					if(g_objHero.GetItem(m_pInfo->id))
						g_objHero.DelItem(m_pInfo->id);
					if(!g_objHero.AddItem(pItem, true))
					{
						SAFE_DELETE(pItem);
					}
					else
					{
						::PostCmd(CMD_FLASHITEM);
					}
					if (m_pInfo->ucPosition == ITEMPOSITION_BACKPACK || m_pInfo->ucPosition == ITEMPOSITION_GHOSTGEM_PACK)
					{
						g_objHero.m_dwGainAmount		= 0;
						g_objHero.m_idGainItemType	= m_pInfo->dwType;
						g_objHero.m_dwGainItemTime	= ::TimeGet();
					}
					else
					{
						g_objHero.m_idGainEudemonType	= m_pInfo->dwType;
						g_objHero.m_dwGainEudemonTime	= ::TimeGet();
					}
				}
				break;
			default:
				g_objHero.SetEquipment(m_pInfo->ucPosition, pItem);
				break;
			}
			FeatureHubQuery()->AddItem294(pItem);
		}
		break;
	default:
		break;
	}
}
