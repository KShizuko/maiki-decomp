#include "Eudemon.h"
#include "AllMsg.h"
#include "mapgroup.h"
#include "MsgDataArray.h"
#include "User.h"
#include "UserManager.h"
#include "GameMap.h"
#include "Npc.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "DonationDynaSortMgr.h"
#include "DynaSort.h"
#include "BegTradeMgr.h"
#include "LostItemMgr.h"
CMsgDataArray::CMsgDataArray()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgDataArray::~CMsgDataArray()
{

}

BOOL CMsgDataArray::Create(int nAction, int nAmount, char setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(char) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(char)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(char));

	return true;
}

BOOL CMsgDataArray::Create(int nAction, int nAmount, unsigned short setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(short) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(short)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(short));

	return true;
}

BOOL CMsgDataArray::Create(int nAction, int nAmount, long setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(long) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(long)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(long));

	return true;
}

BOOL CMsgDataArray::Create(int nAction, int nAmount, unsigned __int64 setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(long) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(unsigned __int64)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(unsigned __int64));

	return true;
}

BOOL CMsgDataArray::CreateHead(int nAction)
{
	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long);

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= 0;

	return true;
}

bool CMsgDataArray::AppendData(int nAmount, long setData[])
{
	bool bFlag = (m_pInfo->ucAction == _DATAARRAY_QUERY_FRIEND_SHARE_EXP || m_pInfo->ucAction == _DATAARRAY_QUERY_OTHER_TEAM_INFO || m_pInfo->ucAction == _DATAARRAY_EQUIPMENT_UNLOCK_END);
	CHECKF(bFlag);

	CHECKF(nAmount);
	CHECKF((m_pInfo->ucAmount+nAmount) * sizeof(long) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	memcpy(&m_pInfo->nLong[m_pInfo->ucAmount], setData, nAmount * sizeof(long));
	m_pInfo->ucAmount	+= nAmount;
	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(long)*m_pInfo->ucAmount;

	return true;
}

BOOL CMsgDataArray::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_DATAARRAY != this->GetType())
		return false;

	return true;
}

void CMsgDataArray::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this) ;
	CHECK(pUser) ;

	if(m_pInfo->ucAction == _DATAARRAY_QUERY_FRIEND_SHARE_EXP)
	{
		pUser->SendFriendShareExp();
		return ;
	}

	IF_NOT( pUser->IsAlive() )
	{
		pUser->SendSysMsg(STR_DIE) ;
		return ;
	}

	switch( m_pInfo->ucAction )
	{
	case _DATAARRAY_EUDEMON_TALENT:
		{
			CHECK(m_pInfo->ucAmount == 6);
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(m_pInfo->dwLong[0]);
			if(pEudemon)
			{
				pEudemon->GetItemID();
				if(pEudemon->QueryTalent()->UseTalent(m_pInfo->dwLong[2], m_pInfo->dwLong[3], m_pInfo->dwLong[4], m_pInfo->dwLong[5]))
					return ;
			}
			long setLong[4] = { (long)m_pInfo->dwLong[0], (long)m_pInfo->dwLong[1], (long)m_pInfo->dwLong[2], 0 };
			IF_OK(this->Create(_DATAARRAY_EUDEMON_TALENT, 4, setLong))
				pUser->SendMsg(this);
		}
		break;
	case 225:
		{

			CHECK(m_pInfo->ucAmount == 5);
			GIVEBACK_INFO info;
			memset(&info, 0, sizeof(info));
			info.idCN		= m_pInfo->dwLong[0];
			info.usType		= (USHORT)m_pInfo->dwLong[1];
			info.nData		= m_pInfo->dwLong[2];
			info.idFrom		= m_pInfo->dwLong[3];
			info.idTarget	= m_pInfo->dwLong[4];
			char szSQL[1024];
			sprintf(szSQL, "SELECT name FROM %s WHERE id=%u LIMIT 1", "cq_user", info.idTarget);
			CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
			if(pRes)
			{
				SafeCopy(info.szTargetName, pRes->GetStr(0), _MAX_NAMESIZE);
				LostItemMgr()->GiveBack(pUser, &info);
				break;
			}

			CMsgName	msg;
			IF_OK(msg.CreateHead(NAMEACT_GIVE_BACK_OPERATE_FAIL, info.idCN))	pUser->SendMsg(&msg);	pUser->SendSysMsg("The owner (ID: %u) no longer exists!", info.idTarget);	}	break;
	case _DATAARRAY_QUERY_OTHER_TEAM_INFO:
		{
			pUser->SelectSearchTeam(m_pInfo->dwLong[0]);
		}
		break;
	case _DATAARRAY_SUPERIOR_SORT:
		{
			DynaSortMgr()->SetSuperior(pUser);
		}
		break;
	case _DATAARRAY_QUERY_SUPERIOR_SORT:
		{
			DynaSortMgr()->SendSuperiorSort(pUser);
		}
		break;
	case _DATAARRAY_SYN_POST_LOWEST:
		{
			CSyndicate* pSyn = SynManager()->QuerySyndicate(m_pInfo->dwLong[0]);
			if(pSyn)
				pSyn->SendPostLowest(pUser);
		}
		break;
	case _DATAARRAY_ACTION_UPGRADE_QUALITY:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem			= m_pInfo->dwLong[1];
			CHECK(ucAmount==2);
			DEBUG_TRY
			pUser->UpEquipQuality(idEquipment, idGem, false);
			DEBUG_CATCH("UpEquipQuality")
		}
		break;

	case _DATAARRAY_ACTION_UPGRADE_SUPERADDITION:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem			= m_pInfo->dwLong[1];
			CHECK(ucAmount==2);
			DEBUG_TRY
			pUser->UpEquipSuperAddition(idEquipment, idGem, false);
			DEBUG_CATCH("UpEquipSuperAddition")
		}
		break;
	case _DATAARRAY_ACTION_UPGRADE_ADVANCEDADDITION:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem			= m_pInfo->dwLong[1];
			CHECK(ucAmount==2);
			DEBUG_TRY
			pUser->UpEquipAdvancedAddition(idEquipment, idGem);
			DEBUG_CATCH("UpEquipAdvancedAddition")
		}
		break;
	case _DATAARRAY_ACTION_UPGRADE_EQUIPLEVEL:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem			= m_pInfo->dwLong[1];
			CHECK(ucAmount==2);
			DEBUG_TRY
			pUser->UpEquipLevel(idEquipment, idGem, false);
			DEBUG_CATCH("UpEquipLevel")
		}
		break;
	case _DATAARRAY_ACTION_EMBEDGEM:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem			= m_pInfo->dwLong[1];
			CHECK(ucAmount==2);
			DEBUG_TRY
			pUser->EmbedGemToEquip1(idEquipment, idGem);
			DEBUG_CATCH("EmbedGemToEquip1")
		}
		break;
	case _DATAARRAY_ACTION_SETSYN_DRESS:
		{
			DEBUG_TRY
			this->SetSynDress(pUser);
			DEBUG_CATCH("SetSynDress")
		}
		break;
	case _DATAARRAY_ACTION_EMBEDGEM2:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			CHECK(ucAmount==3);
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem1		= m_pInfo->dwLong[1];
			OBJID idGem2		= m_pInfo->dwLong[2];
			DEBUG_TRY
			pUser->EmbedGemToEquip2(idEquipment, idGem1, idGem2);
			DEBUG_CATCH("EmbedGemToEquip2")
		}
		break;
	case _DATAARRAY_ACTION_BACKOUTGEM:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			CHECK(ucAmount==3);
			OBJID idEquipment	= m_pInfo->dwLong[0];
			OBJID idGem1		= m_pInfo->dwLong[1];
			OBJID idGem2		= m_pInfo->dwLong[2];
			DEBUG_TRY
			pUser->BackOutGemFromEquip(idEquipment, idGem1, idGem2);
			DEBUG_CATCH("BackOutGemFromEquip")
		}
		break;
	case _DATAARRAY_BEGTRADE_POST:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			CHECK(ucAmount==6);
			pUser->BegTrade(m_pInfo->nLong[0], m_pInfo->nLong[2], m_pInfo->dwLong[3], m_pInfo->dwLong[1], m_pInfo->nLong[4], m_pInfo->nLong[5]);
		}
		break;
	case _DATAARRAY_BEGTRADE_SELL:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			CHECK(ucAmount==4);
			pUser->SellToBegTrade(m_pInfo->dwLong[0], m_pInfo->nLong[1], m_pInfo->dwLong[2], m_pInfo->dwLong[3], false);
		}
		break;
	case _DATAARRAY_BEGTRADE_QUERY:
		{
			if(pUser->CheckSecondPassword())
			{
				UCHAR ucAmount		= m_pInfo->ucAmount;
				CHECK(ucAmount==2);
				pUser->OfferBegTrade(m_pInfo->dwLong[0], m_pInfo->dwLong[1]);
			}
		}
		break;
	case _DATAARRAY_BEGTRADE_SELL_EMONEY:
		{
			UCHAR ucAmount		= m_pInfo->ucAmount;
			CHECK(ucAmount==4);
			pUser->SellToBegTrade(m_pInfo->dwLong[0], m_pInfo->nLong[1], m_pInfo->dwLong[2], m_pInfo->dwLong[3], true);
		}
		break;
	case _DATAARRAY_BEGTRADE_MGR_A:
		{
			CHECK(m_pInfo->ucAmount == 4);
			BEGTRADEINFO info;	memset(&info, 0, sizeof(info));
			info.idTrade	= m_pInfo->dwLong[0];
			info.nType		= m_pInfo->nLong[1];
			info.idSort		= m_pInfo->dwLong[2];
			info.nNeedData	= m_pInfo->nLong[3];
			BegTradeMgr()->ModifyBegTrade(pUser, &info);
		}
		break;
	case _DATAARRAY_BEGTRADE_MGR_B:
		{
			CHECK(m_pInfo->ucAmount == 3);
			BEGTRADEINFO info;	memset(&info, 0, sizeof(info));
			info.idTrade	= m_pInfo->dwLong[0];
			info.nType		= m_pInfo->nLong[1];
			info.idSort		= m_pInfo->dwLong[2];
			BegTradeMgr()->CancelBegTrade(pUser, &info);
		}
		break;
	case _DATAARRAY_TOTEM_REG_EUDEMON:
		{
			pUser->RegisterTotemEudemon(m_pInfo->dwLong[0]);
		}
		break;
	case _DATAARRAY_TOTEM_UNREG_EUDEMON:
		{
			pUser->UnregisterTotemEudemon(m_pInfo->dwLong[0]);
		}
		break;
	case _DATAARRAY_NOBILITY_RANK_DONATION:
		{
			DEBUG_TRY
			MapGroup(PID)->GetDonationSortMgr()->DonateMoney(pUser, m_pInfo->dwLong[0]);
			DEBUG_CATCH("DonationSortMgr::DonateMoney()")
		}
		break;
	case _DATAARRAY_NOBILITY_DONATE_EMONEY:
		{
			DEBUG_TRY
			MapGroup(PID)->GetDonationSortMgr()->DonateEmoney(pUser, m_pInfo->dwLong[0]);
			DEBUG_CATCH("DonationSortMgr::DonateEmoney()")
		}
		break;
	case _DATAARRAY_EUDEMON_SKILL:
		{
			int nAmount = m_pInfo->ucAmount;
			CHECK(nAmount >= 2 && nAmount <= 7);
			CEudemon* pTarget = pUser->QueryEudemonByID(m_pInfo->dwLong[0]);
			if(!pTarget)
				return ;
			if(pTarget->AddCinnabar((OBJID*)&m_pInfo->dwLong[1], nAmount - 1))
				return ;
			long setLong[2] = { (long)m_pInfo->dwLong[0], 0 };
			CMsgDataArray msg;	if(msg.Create(_DATAARRAY_EUDEMON_SKILL, 2, setLong))
				pUser->SendMsg(&msg);
		}
		break;
	case _DATAARRAY_QUERY_SUB_USER:
		{
			UCHAR nAmount		= m_pInfo->ucAmount;
			CHECK(nAmount == 1);
		}
		break;
	default:
		break;
	}
}

bool CMsgDataArray::Create(int nAction, int nAmount, unsigned long setULong[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(long) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(unsigned long)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->dwLong, setULong, nAmount * sizeof(unsigned long));

	return true;
}

void CMsgDataArray::SetSynDress(CUser* pUser)
{
	IF_NOT(m_pInfo->ucAmount==4)
		return ;
	OBJID idNpc = m_pInfo->dwLong[0] ;
	CNpc* pNpc;
	if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
		return ;
	if(!pNpc->IsTaskNpc())
		return;

	int nLevel1 = m_pInfo->dwLong[1]+1 ;
	int nLevel2 = m_pInfo->dwLong[2]+1 ;
	int nLevel3 = m_pInfo->dwLong[3]+1 ;
	int nLevel4 = m_pInfo->dwLong[4]+1 ;

	int nLevel	= nLevel1*1000 + nLevel2*100 + nLevel3*10 + nLevel4;

	pNpc->SetData(SYNDRESS_SETTING,nLevel,true);

	pUser->SendSysMsg(STR_SYN_SETDRESS_SUCC);

}
