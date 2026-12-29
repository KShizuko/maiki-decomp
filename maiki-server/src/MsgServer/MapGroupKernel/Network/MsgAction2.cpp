#include "AllMsg.h"
#include "MsgAction2.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "Npc.h"
#include "CastleMgr.h"
#include "Castle.h"
#include "TutorDataSet.h"
#include "SuspicionMgr.h"
#include "Magic.h"
#include "MsgName.h"
#include "MsgDataArray.h"
#include "CastleBuild.h"
extern IIntraMsg*	g_pMapGroupMsg;
#include "CastleLandPointMgr.h"
CMsgAction2::CMsgAction2()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgAction2::~CMsgAction2()
{
}

bool CMsgAction2::Create(USHORT usAction, OBJID idUser, USHORT usData0, USHORT usData1, USHORT usData2, DWORD dwData, DWORD dwData2)
{
	CHECKF(usAction != ID_NONE);
	if(idUser == ID_NONE)
		return false;

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION2;
	m_pInfo->dwTimeStamp	= ::TimeGet();
	m_pInfo->idUser		= idUser;
	m_pInfo->usData0	= usData0;
	m_pInfo->usData1	= usData1;
	m_pInfo->usData2	= usData2;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwData2	= dwData2;
	m_pInfo->usAction	= usAction;
	return true;
}
bool CMsgAction2::CreateHead(USHORT usAction, DWORD dwData)
{
	CHECKF(usAction != ID_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION2;
	m_pInfo->dwTimeStamp	= ::TimeGet();
	m_pInfo->idUser		= ID_NONE;
	m_pInfo->usData0	= 0;
	m_pInfo->usData1	= 0;
	m_pInfo->usData2	= 0;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwData2	= 0;
	m_pInfo->usAction	= usAction;
	return true;
}
bool CMsgAction2::CreateHead2(USHORT usAction, OBJID idUser, DWORD dwData)
{
	CHECKF(usAction != ID_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION2;
	m_pInfo->dwTimeStamp	= ::TimeGet();
	m_pInfo->idUser		= idUser;
	m_pInfo->usData0	= 0;
	m_pInfo->usData1	= 0;
	m_pInfo->usData2	= 0;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwData2	= 0;
	m_pInfo->usAction	= usAction;
	return true;
}
BOOL CMsgAction2::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ACTION2 != this->GetType())
		return false;

	return true;
}
void CMsgAction2::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);

	switch(m_pInfo->usAction)
	{
	case action2_QueryCastleBuild:
		if(pUser)
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData);
			if(pCastle)
				pCastle->SendBuildInfo(pUser);
		}
		break;
	case action2_QueryCastleItem:
		if(pUser)
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData);
			if(pCastle)
				pCastle->SendItemList(pUser, m_pInfo->usData0);
		}
		break;
	case action2_PlaceCastleItem:
		if(pUser && pUser->IsAlive())
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData2);
			if(!pCastle)
				break;
			CCastleItem* pItem = pCastle->PlaceItem(pUser, m_pInfo->idUser, m_pInfo->usData0, m_pInfo->usData1, m_pInfo->usData2);
			if(!pItem)
				break;
			m_pInfo->dwTimeStamp	= pItem->GetInt(CASTLEITEMDATA_BUILDTYPE);
			pUser->SendMsg(this);
		}
		break;
	case action2_RemoveCastleItem:
		if(pUser && pUser->IsAlive())
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData2);
			if(pCastle)
				pCastle->RemoveItem(pUser, m_pInfo->idUser);
		}
		break;
	case action2_MoveCastleItem:
		if(pUser && pUser->IsAlive())
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData2);
			if(pCastle)
				pCastle->MoveItem(pUser, m_pInfo->idUser, m_pInfo->usData0, m_pInfo->usData1, m_pInfo->usData2);
		}
		break;
	case action2_TurnCastleItem:
		if(pUser && pUser->IsAlive())
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData2);
			if(pCastle)
				pCastle->TurnItem(pUser, m_pInfo->idUser, m_pInfo->usData2);
		}
		break;
	case action2_QueryLandInfo:
		{
			if(!pUser)
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_OK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				pNpc->SendLandInfo(pUser);
		}
		break;
	case action2_PurchaseLand:
		{
			if(!pUser || !pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			pNpc->PurchaseLandByUser(pUser, m_pInfo->usData1);
		}
		break;
	case action2_DropLand:
		{
			if(!pUser || !pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			pNpc->DropLandByUser(pUser);
		}
		break;
	case action2_FetchLandIncome:
		{
			if(!pUser || !pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			__int64 i64Income = pNpc->GetLandUserIncome(pUser->GetID());
			if(i64Income <= 0)
				break;
			pNpc->AddLandUserIncome(pUser->GetID(), -i64Income);
			pUser->AddAttrib(_USERATTRIB_MONEYSAVED, i64Income, SYNCHRO_TRUE);
			pUser->SendSysMsg("Income withdrawn; your warehouse savings have increased!");
			::DLogSave("land_business", "Fetch income by user. npc_id[%u] user_id[%u] income[%I64u]", pNpc->GetRecordID(), pUser->GetID(), i64Income);
		}
		break;
	case action2_AddLandDeposit:
		{
			if(!pUser || !pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			int nData = m_pInfo->dwData;
			CHECK(nData > 0);
			if(pNpc->GetInt(NPCDATA_OWNERTYPE) != OWNER_USER || pNpc->GetInt(NPCDATA_OWNERID) != pUser->GetID())
				break;

			if(m_pInfo->usData1 == 0)
			{
				if((unsigned __int64)nData > (unsigned __int64)pUser->GetMoneySaved())
				{
					pUser->SendSysMsg("Input error: unable to add to the deposit. Please enter it again!");
					break;
				}
				__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
				pUser->AddAttrib(_USERATTRIB_MONEYSAVED, -nData, SYNCHRO_TRUE);
				pNpc->SetInt64(NPCDATA_DEPOSIT, pNpc->GetInt64(NPCDATA_DEPOSIT) + nData, true);
				pUser->SendSysMsg("Your deposit at %s has increased!", pNpc->GetStr(NPCDATA_NAME));
				::DLogSave("land_business", "Add deposit by user. npc_id[%u] user_id[%u] use_money[%d] old_deposit[%I64u] now_deposit[%I64u]",
							pNpc->GetRecordID(), pUser->GetID(), nData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
			}
			else
			{
				__int64 i64Deposit = (__int64)nData * 73000;
				if(pUser->GetEmoney() < (DWORD)nData)
					break;
				IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -nData, SYNCHRO_TRUE))
				{
					__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
					::EmoneyTraceLog(31, pUser->GetID(), pNpc->GetID(), nData);
					pNpc->SetInt64(NPCDATA_DEPOSIT, pNpc->GetInt64(NPCDATA_DEPOSIT) + i64Deposit, true);
					pUser->SendSysMsg("Your deposit at %s has increased!", pNpc->GetStr(NPCDATA_NAME));
					::DLogSave("land_business", "Add deposit by user use emoney. npc_id[%u] user_id[%u] use_Emoney[%d] old_deposit[%I64u] now_deposit[%I64u]",
								pNpc->GetRecordID(), pUser->GetID(), nData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
				}
				else
					return;
			}
		}
		break;
	case action2_FetchLandDeposit:
		{
			if(!pUser || !pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			if(pNpc->GetInt(NPCDATA_OWNERTYPE) != OWNER_USER || pNpc->GetInt(NPCDATA_OWNERID) != pUser->GetID())
				break;
			if(pNpc->GetInt64(NPCDATA_DEPOSIT) < m_pInfo->dwData)
				break;
			__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
			pNpc->SetInt64(NPCDATA_DEPOSIT, pNpc->GetInt64(NPCDATA_DEPOSIT) - m_pInfo->dwData, true);
			pUser->AddAttrib(_USERATTRIB_MONEYSAVED, m_pInfo->dwData, SYNCHRO_TRUE);
			pUser->SendSysMsg("Your deposit at %s has decreased!", pNpc->GetStr(NPCDATA_NAME));
			::DLogSave("land_business", "Fetch deposit by user. npc_id[%u] user_id[%u] fetch[%u] old_deposit[%I64u] now_deposit[%I64u]",
						pNpc->GetRecordID(), pUser->GetID(), m_pInfo->dwData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
		}
		break;
	case action2_QueryLandIncome:
		{
			if(!pUser || !pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			unsigned __int64	setData[2];
			setData[0]	= pNpc->GetLandUserIncome(pUser->GetID());
			setData[1]	= pNpc->GetInt64(NPCDATA_DEPOSIT);
			CMsgDataArray	msg;
			if(msg.Create(213, 2, setData))
				pUser->SendMsg(&msg);
		}
		break;
	case action2_PointLandToCastle:
		{
			if(!pUser)
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;

			if(pNpc->GetInt(NPCDATA_OWNERID) != pUser->GetID())
				break;
			if(pNpc->GetType() != 47 && pNpc->GetType() != 48)
				break;
			CCastle* pCastle = CastleMgr()->QueryCastleByType(pUser->GetID(), CASTLE_MAIN);
			if(!pCastle)
				break;
			if(pUser->GetMoney() < 100000)
				break;

			OBJID idOldNpc = CastleLandPointMgr()->GetLandNpc(pCastle->GetID());
			if(idOldNpc != ID_NONE)
			{
				if(idOldNpc == m_pInfo->dwData2)
					break;
				CNpc* pOldNpc = NULL;
				IRole* pNpcRole = RoleManager()->QueryRole(idOldNpc);
				IF_OK(pNpcRole != NULL && pNpcRole->QueryObj(OBJ_NPC, IPP_OF(pOldNpc)))
				{
					pOldNpc->SetInt(NPCDATA_DATA0, 0);
					pOldNpc->SendSelfToBlock();
					CastleLandPointMgr()->DelLandNpc(idOldNpc);
				}
			}

			pNpc->SetStr(NPCDATA_DATASTR, pCastle->GetStr(CASTLEDATA_Name), _MAX_NAMESIZE);
			pNpc->SetInt(NPCDATA_DATA0, pCastle->GetID());
			pNpc->SetInt(NPCDATA_DATA1, pCastle->GetInt(CASTLEDATA_Level), true);
			pUser->SpendMoney(100000, SYNCHRO_TRUE);
			pNpc->SendSelfToBlock();
			CastleLandPointMgr()->AddLandNpc(pNpc->GetID(), pCastle->GetID());
			pUser->SendSysMsg("This land now belongs to the castle %s.", pCastle->GetStr(CASTLEDATA_Name));
		}
		break;
	case action2_CastleBuildUpLev:
		if(pUser)
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(pUser->GetID(), m_pInfo->idUser);
			if(pCastle && pCastle->m_pBuild)
				pCastle->m_pBuild->UpLevBuildByUser(pUser, m_pInfo->dwData);
		}
		break;
	case action2_EnterOwnCastle:
		if(pUser)
			CastleMgr()->EnterCastle(pUser, m_pInfo->dwData, 2);
		break;
	case action2_EnterNpcCastle:
		{
			if(!pUser)
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData2);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			CastleMgr()->EnterCastle(pUser, pNpc->GetInt(NPCDATA_DATA0), 3);
		}
		break;
	case action2_QueryMainCastle:
		{
			if(!pUser)
				break;
			CCastle* pCastle = NULL;
			if(m_pInfo->usData0 == 0)
				pCastle = CastleMgr()->QueryCastleByType(pUser->GetID(), 0);
			else
				pCastle = CastleMgr()->QueryCastleByType(pUser->GetID(), 1);
			CMsgName	msg;
			if(pCastle)
			{
				IF_OK(msg.Create(NAMEACT_SELF_MAINCASTLE_NAMEANDID, pCastle->GetStr(CASTLEDATA_Name), pCastle->GetID()))
					pUser->SendMsg(&msg);
			}
			else
			{
				IF_OK(msg.CreateHead(NAMEACT_SELF_MAINCASTLE_NAMEANDID, 0))
					pUser->SendMsg(&msg);
			}
		}
		break;
	case action2_CastleUplev:
		if(pUser)
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(pUser->GetID(), m_pInfo->dwData);
			if(pCastle)
				pCastle->UplevCastle(pUser);
		}
		break;
	case action2_LeaveCastle:
		if(pUser)
			CastleMgr()->LeaveCastle(pUser, m_pInfo->dwData);
		break;
	case action2_QueryCastleAmount:
		if(pUser)
		{
			m_pInfo->dwData	= CastleMgr()->GetCastleAmount(pUser->GetID());
			pUser->SendMsg(this);
		}
		break;
	case action2_QueryWhoInCastle:
		if(pUser)
			CastleMgr()->QueryWhoInCastle(pUser);
		break;
	case action2_TransTo:
		if(pUser)
			CastleMgr()->TransPosInCastle(pUser, m_pInfo->dwData2, LOWORD(m_pInfo->dwData), HIWORD(m_pInfo->dwData), 3);
		break;
	case action2_CastleBuildAction:
		if(pUser)
		{
			CCastle* pCastle = CastleMgr()->QueryCastle(m_pInfo->dwData);
			if(pCastle)
				pCastle->BuildingAction(pUser, m_pInfo->usData0, m_pInfo->dwData2);
		}
		break;
	case action2_ExchangeTutorExpBall:
		if(pUser && pUser->ExchangeTutorExpBall())
			pUser->SendMsg(this);
		break;
	case action2_QueryTutorExp:
		if(pUser)
		{
			int nExp = pUser->TutorExpQuery();
			if(nExp > 0)
			{
				m_pInfo->dwData	= nExp;
				pUser->SendMsg(this);
			}
		}
		break;
	case action2_FetchStudentRebornAward:
		if(pUser)
		{
			DEBUG_TRY
			if(pUser->UplevEudemonByTutorExp(m_pInfo->dwData, m_pInfo->dwData2))
				pUser->SendMsg(this);
			DEBUG_CATCH("FetchStudentRebornAward")
		}
		break;
	case action2_QueryStudentAwardList:
		if(pUser)
			pUser->SendStudentAwardList();
		break;
	case action2_QueryStudentAward:
		if(pUser)
		{
			m_pInfo->dwData	= pUser->SendStudentAward(m_pInfo->idUser);
			pUser->SendMsg(this);
		}
		break;
	case action2_QueryFellowStudent:
		if(pUser)
			pUser->SendFellowStudentList();
		break;
	case action2_TutorUplev:
		if(pUser)
		{
			CTutorTypeData* pType = TutorTypeSet()->GetTutorType(pUser->GetTutorLevel() + 1);
			if(!pType)
				break;
			int nCost = pType->GetInt(TUTORTYPEDATA_EXP_NEED);
			if(nCost <= 0)
				break;
			if(pUser->GetLev() < (DWORD)pType->GetInt(TUTORTYPEDATA_USER_LEV))
				break;
			if(pUser->GetTutorExp() < nCost)
				break;
			pUser->AddAttrib(_USERATTRIB_TUTOR_EXP, -nCost, SYNCHRO_TRUE);
			pUser->AddAttrib(_USERATTRIB_TUTOR_LEVEL, 1, SYNCHRO_TRUE);
			pUser->SendMsg(this);
		}
		break;
	case action2_QueryTutorExpData:
		if(pUser)
			pUser->SendTutorExpData();
		break;
	case action2_QueryUserLev:
		if(pUser)
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idUser);
			if(pTarget)
			{
				m_pInfo->usData0	= pTarget->GetLevTotal(0);
				m_pInfo->usData1	= pTarget->GetLev();
				pUser->SendMsg(this);
			}
		}
		break;
	case action2_BroadcastRoom:
		if(pUser)
		{
			m_pInfo->idUser	= pUser->GetID();
			pUser->BroadcastRoomMsg(this, false);
		}
		break;
	case action2_AbortMagic:
		if(pUser)
		{
			pUser->QueryMagic()->AbortMagic(true);
			pUser->DetachStatus(184);
		}
		break;
	case action2_QueryFee:
		if(pUser)
		{
			g_pMapGroupMsg->QueryFee(pUser->GetAccountID(), 109);
			SuspicionMgr()->AddAction2Suspicion(pUser);
		}
		break;
	case action2_DirectLottery:
		{
			DEBUG_TRY
			if(pUser)
				pUser->DirectLottery(m_pInfo->usData0, m_pInfo->usData1);
			DEBUG_CATCH("directLottery")
		}
		break;
	default:
		LOGERROR("MsgAction2 error action[%u].", m_pInfo->usAction);
		break;
	}
}
