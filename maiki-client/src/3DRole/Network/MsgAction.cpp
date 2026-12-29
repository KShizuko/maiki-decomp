#include "AllMsg.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "Pet.h"
#include "NDsound.h"
#include "3DRoleData.h"
#include "ExeSum.h"
#include "Item.h"
#include "Instruct.h"
#include "CastleManager.h"
#include "AutoRun.h"
#include "SynPrompt.h"
#include "SynTotem.h"
#include "3DRoleDataEx.h"
#include "Counsellor.h"
#include "FeatureHub.h"
#include "../Chat/IChatInfoManager.h"

CMsgAction::CMsgAction()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgAction::~CMsgAction()
{
}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	if (idPlayer == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;

	m_pInfo->dwTimeStamp	=::TimeGet();
	if (usAction == actionStampParity)
	{
		if (dwData > 0)
			m_pInfo->dwTimeStamp &= ~1;
		else
			m_pInfo->dwTimeStamp |= 1;
	}
	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=this->EncodeData(usAction, dwData);
	m_pInfo->usAction	=usAction;

	return true;
}

BOOL CMsgAction::Create(DWORD dwFirst, OBJID idUser, DWORD dwData, USHORT usAction)
{
	if (dwFirst == 0 || idUser == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;

	m_pInfo->dwTimeStamp	=dwFirst;
	m_pInfo->idUser		=idUser;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;

	return true;
}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY, DWORD dwTimeStamp)
{
	if (idPlayer == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;

	if (0 == dwTimeStamp)
		m_pInfo->dwTimeStamp	=::TimeGet();
	else
		m_pInfo->dwTimeStamp	=dwTimeStamp;
	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->usAction	=usAction;
	m_pInfo->usTargetPosX	=usTargetPosX;
	m_pInfo->usTargetPosY	=usTargetPosY;

	return true;
}

BOOL CMsgAction::Create(OBJID idUser, USHORT usAction)
{
	if (idUser == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idUser		=idUser;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=this->EncodeData(usAction, 0);

	return true;
}

BOOL CMsgAction::Create(DWORD dwFirst, OBJID idUser, USHORT usAction)
{
	if (dwFirst == 0 || idUser == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=dwFirst;
	m_pInfo->idUser		=idUser;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=this->EncodeData(usAction, 0);

	return true;
}

BOOL CMsgAction::CreatePos(DWORD dwFirst, OBJID idUser, int nPosX, int nPosY, USHORT usAction)
{
	if (dwFirst == 0 || idUser == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=dwFirst;
	m_pInfo->idUser		=idUser;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=this->EncodeData(usAction, 0);
	if (nPosX == 0)
	{
		m_pInfo->unPosX	=0;
		return true;
	}
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;

	return true;
}

BOOL CMsgAction::CreateDir(OBJID idUser, DWORD dwFirst, DWORD dwData, USHORT usDir, USHORT usAction)
{
	if (dwFirst == 0 || idUser == ID_NONE || dwData == 0)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=dwFirst;
	m_pInfo->idUser		=idUser;
	m_pInfo->usAction	=usAction;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=this->EncodeData(usAction, dwData);

	return true;
}

BOOL CMsgAction::CreateStamp(DWORD dwFirst, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	if (dwFirst == 0)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=dwFirst;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;

	return true;
}

BOOL CMsgAction::CreateData(DWORD dwFirst, OBJID idUser, DWORD dwData, USHORT usAction)
{
	if (idUser == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=dwFirst;
	m_pInfo->idUser		=idUser;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=this->EncodeData(usAction, dwData);

	return true;
}

DWORD CMsgAction::EncodeData(USHORT usAction, DWORD dwData)
{
	DWORD dwIndex;
	switch(usAction)
	{
	case actionEnterMap:			dwIndex = 0;	break;
	case actionGetItemSet:			dwIndex = 1;	break;
	case actionGetGoodFriend:		dwIndex = 2;	break;
	case actionGetWeaponSkillSet:	dwIndex = 3;	break;
	case actionGetMagicSet:			dwIndex = 4;	break;
	case actionGetSynAttr:			dwIndex = 5;	break;
	case actionQuerySchoolMember:	dwIndex = 6;	break;
	case actionCheckCarryStatus:	dwIndex = 7;	break;
	case actionQuerySkillSet:		dwIndex = 8;	break;
	case actionGetFamilyAttr:		dwIndex = 9;	break;
	case actionQueryPwdState:		dwIndex = 0xA;	break;
	case actionQueryCard:			dwIndex = 0xB;	break;
	default:
		return dwData;
	}
	OBJID idHero = g_objHero.GetID();
	return (idHero % 12 == dwIndex) ? idHero : 0;
}

BOOL CMsgAction::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_ACTION != this->GetType())
		return false;

	return true;
}

void CMsgAction::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgAction, idUser:%u, data:%u",
					m_pInfo->idUser,
					m_pInfo->dwData);
#endif
	if (m_pInfo->usAction == action2609)
	{
		CPet* pPet = CPet::CreateNewPet(m_pInfo->idUser, 0, m_pInfo->dwData);
		g_objHero.AddPetRole(pPet, 0);
		if (pPet)
			g_objHero.SendItemAction(pPet->GetID(), 1, 2, false);
	}
	else if (m_pInfo->usAction == actionDropMagic)
	{
		if (m_pInfo->idUser >= 2000000000 && m_pInfo->idUser <= 3999999999u)
		{
			CPet* pPet = (CPet*)g_objHero.GetPetRole(m_pInfo->idUser);
			if (pPet)
				pPet->DelMagic(m_pInfo->dwData);
			pPet = g_objHero.GetPet(m_pInfo->idUser, 0);
			if (pPet)
				pPet->DelMagic(m_pInfo->dwData);
			::PostCmd(0x46B, 0);
			return;
		}
		else if (m_pInfo->idUser == g_objHero.GetID())
		{
			g_objHero.DelMagic(m_pInfo->dwData);
			::PostCmd(0x406, 0);
			return;
		}
		return;
	}
	else if (m_pInfo->usAction == actionDisappear)
	{
		if (g_objHero.m_objCombatRegion.Remove(m_pInfo->idUser))
			return;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
		if (pPlayer && !pPlayer->IsMyPet())
		{
			g_objGameMap.DelInteractiveObj(pPlayer);
			g_objPlayerSet.DelPlayer(pPlayer->GetID());
		}
		g_objGameMap.EndMapMagicItem(m_pInfo->idUser);
		if (!pPlayer)
			g_objGameMap.DelMapItem(m_pInfo->idUser);
		return;
	}
	else if (m_pInfo->usAction == actionChangeFace)
	{
		g_objHero.SetTeamMemberFace(m_pInfo->idUser, m_pInfo->dwData);
	}
	else if (m_pInfo->usAction == actionTeamMemeberPos)
	{
		if (!g_objHero.IsTeamLeader())
		{
			CMyPos pos = { m_pInfo->unPosX, m_pInfo->unPosY };
			g_objHero.SetTeamLeaderPos(pos);
		}
	}
	else if(m_pInfo->usAction == actionQueryTeamMember)
	{
		CMyPos posTeamMember;
		posTeamMember.x = m_pInfo->unPosX;
		posTeamMember.y = m_pInfo->unPosY;
		g_objGameMap.SetFriendPos(posTeamMember);
	}
	else if(m_pInfo->usAction == actionEnterMap)
	{
		m_pInfo->idUser = g_objHero.GetID();
	}
	else if(m_pInfo->usAction == action2663)
	{
		g_objHero.m_dwData537C = 0;
		g_objHero.m_dwData5380 = 0;
		if (m_pInfo->unDir == 2)
			g_objHero.m_dwData537C = m_pInfo->dwData;
		if (m_pInfo->unDir == 0)
			g_objHero.m_dwData5380 = m_pInfo->dwData;
		::PostCmd(0x4D4, m_pInfo->unDir);
	}

	if (m_pInfo->usAction == action2625)
	{
		int nSource = (g_objHero.GetID() != m_pInfo->idUser) ? 1 : 0;
		CItem* pItem = g_objHero.GetItemBySource(m_pInfo->dwTimeStamp, nSource);
		if (!pItem)
			pItem = g_objHero.GetItemBySource(m_pInfo->dwTimeStamp, 4);
		if (!pItem)
			pItem = g_objHero.GetItemBySource(m_pInfo->dwTimeStamp, 5);
		if (!pItem)
			return;
		USHORT usLevel = m_pInfo->unPosY;
		USHORT usShow;
		if (usLevel <= 1)
			usShow = 1;
		else if (usLevel <= 5)
			usShow = 2;
		else if (usLevel <= 20)
			usShow = 3;
		else if (usLevel <= 100)
			usShow = 4;
		else
			usShow = 120 < usLevel ? 6 : 5;
		pItem->SetData278(usShow);
		pItem->SetData27C((m_pInfo->unPosX + 300) * 1000 + m_pInfo->unPosY);
		CPet* pPet;
		if (nSource == 0)
			pPet = g_objHero.GetPetByItem(pItem->GetID(), 0);
		else
			pPet = g_objHero.GetPetKeptByItemID(pItem->GetID());
		if(pPet)
		{
			PetRankInfo info;
			info.usType		=m_pInfo->unPosX;
			info.usLevel	=m_pInfo->unPosY;
			info.usShow		=usShow;
			pPet->SetRankInfo(&info);
		}
	}

	CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
	if (!pPlayer)
	{
		switch(m_pInfo->usAction)
		{
		case actionJump:
		case actionMine:
		case actionChgDir:
		case actionEmotion:
			{
				CMyPos posHero = g_objHero.GetAlignPos();
				{
					CMsgAction msg;
					if (msg.Create(g_objHero.GetID(), posHero.x, posHero.y, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idUser))
						msg.Send();
				}

				if (strstr(g_objHero.GetName(), "PM"))
					g_objGameMsg.AddMsg("QueryPlayer: %u", m_pInfo->idUser);
			}
			break;

		case actionMapARGB:
			{
				g_objGameMap.SetARGB(m_pInfo->dwData);
			}
			break;

		default:
			break;
		}

		return;
	}

	switch(m_pInfo->usAction)
	{
	case actionPostCmd:
		::PostCmd(m_pInfo->dwData, 0);
		break;

	case actionSynchro:
		{
			if (pPlayer->GetID() != g_objHero.GetID() && !pPlayer->IsMyPet())
			{
				pPlayer->ResetStepDir();

				CMyPos posPlayer;
				pPlayer->GetPos(posPlayer);

				if (posPlayer.x != m_pInfo->usTargetPosX
						|| posPlayer.y != m_pInfo->usTargetPosY)
				{
					pPlayer->SetActionCmd(_ACTION_STANDBY);
					pPlayer->SetPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
			}
			else if(pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.ResetActionData();

				CMyPos posHero;
				g_objHero.GetPos(posHero);

				if (posHero.x != m_pInfo->usTargetPosX
						|| posHero.y != m_pInfo->usTargetPosY)
				{
					m_pInfo->usTargetPosX = posHero.x;
					m_pInfo->usTargetPosY = posHero.y;

					this->Send();
				}
			}
			else
			{
				CPet* pPet = (CPet*)pPlayer;
				if(pPet && pPet->IsMyPet())
				{
					return;
				}
				pPet->ResetActionData();

				CMyPos posHero;
				pPet->GetPos(posHero);

				if (posHero.x != m_pInfo->usTargetPosX
					|| posHero.y != m_pInfo->usTargetPosY)
				{
					m_pInfo->usTargetPosX = posHero.x;
					m_pInfo->usTargetPosY = posHero.y;

					this->Send();
				}
			}
		}
		break;

	case actionMine:
		{
			pPlayer->ResetStepDir();
			pPlayer->SetActionCmd(_ACTION_MINE);

			int nChance = m_pInfo->dwData/30;
			if (::RandGet(5) < nChance)
			{
				int nPosX, nPosY;
				pPlayer->GetPos(nPosX, nPosY);

				const int _DELTA_X[8]={0,-1,-1,-1,0,1,1,1};
				const int _DELTA_Y[8]={1,1,0,-1,-1,-1,0,1};

				nPosX += _DELTA_X[pPlayer->GetDir()];
				nPosY += _DELTA_Y[pPlayer->GetDir()];

				CMyPos posWorld;
				g_objGameMap.Cell2World(nPosX, nPosY, posWorld.x, posWorld.y);
				g_objGameMap.Add3DMapEffect(posWorld, "Mine");
			}
		}
		break;

	case actionChgDir:
		{
			pPlayer->SetDir(m_pInfo->unDir);
		}
		break;

	case actionEmotion:
		{
			struct {
				WORD	wEmotion;
				BYTE	btProf;
				BYTE	btFlagAllNosuch;
			} infoEmotion;

			memcpy(&infoEmotion, &m_pInfo->dwData, sizeof(DWORD));
			if (infoEmotion.wEmotion == 0x7F || infoEmotion.wEmotion == 0x107)
				break;

			if (g_objHero.GetID() != m_pInfo->idUser)
			{
				CCommand cmdDemo;
				cmdDemo.iType		=_COMMAND_EMOTION;
				cmdDemo.iStatus		=_CMDSTATUS_BEGIN;
				cmdDemo.nData		=infoEmotion.wEmotion;
				cmdDemo.idTarget	=ID_NONE;
				cmdDemo.nDir		=m_pInfo->unDir;
				pPlayer->SetCommand(&cmdDemo);
				pPlayer->SetPetSocialAction(infoEmotion.wEmotion, m_pInfo->unDir);
			}

			if (infoEmotion.btProf)
				pPlayer->AddProfessionalCoolposEffect(infoEmotion.btProf/10, infoEmotion.btFlagAllNosuch);
		}
		break;

	case actionJump:
		{
			if (g_objHero.GetID() == m_pInfo->idUser)
			{
				g_objHero.SetAlignPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
			else if(pPlayer->IsMyPet())
			{
				CPet* pPet = (CPet*)pPlayer;
			}
			else
			{
				CCommand cmd;
				cmd.iType			=_COMMAND_JUMP;
				cmd.iStatus			=_CMDSTATUS_BEGIN;
				cmd.posTarget.x		=m_pInfo->usTargetPosX;
				cmd.posTarget.y		=m_pInfo->usTargetPosY;

				pPlayer->SetCommand(&cmd);
				CMyPos posAlign = g_objHero.GetAlignPos();
				CMyPos posTarget = { m_pInfo->usTargetPosX, m_pInfo->usTargetPosY };
				if (g_objGameMap.Outof9Block(posAlign, posTarget))
					g_objPlayerSet.DelPlayer(pPlayer->GetID(), true);
			}
		}
		break;

	case actionEnterMap:
		{
			extern unsigned int	g_uStatus;
			g_uStatus	=_STATUS_NORMAL;
			if (g_objHero.QueryInstruct()->GetData71())
				g_objHero.QueryInstruct()->SetData71(0);
			FeatureHubQuery()->SetData39C(0);

			{








































































































				IF_NOT (g_objGameMap.Create(m_pInfo->dwData))
					return;

				int nPosX	=m_pInfo->unPosX;
				int nPosY	=m_pInfo->unPosY;

				g_objHero.SetPos(nPosX, nPosY);
				g_objHero.SetAlignPos(nPosX, nPosY);

				g_objHero.SetDir(m_pInfo->unDir);

				g_objHero.EndMagicBusy();
				g_objHero.CPlayer::m_bMagicLock = false;
				g_objHero.m_setCmd.clear();
				g_objHero.StopLifeSkill();

				CCommand cmd;
				cmd.iType	=_COMMAND_STANDBY;
				cmd.iStatus	=_CMDSTATUS_BEGIN;

				g_objHero.SetCommand(&cmd);
				CMsgAction msg;
				MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetItemSet));
				msg.Send();
				CastleManagerQuery()->Reinit();
				{ CRealmSet* pSet = FeatureHubQuery()->GetRealmSet(); if (pSet) pSet->Reset(); }
			}
		}
		break;

	case actionFlyMap:
		{
			if (g_objHero.QueryInstruct()->GetData71())
				g_objHero.QueryInstruct()->SetData71(0);




			IF_NOT (m_pInfo->idUser == g_objHero.GetID())
				return;

			{
				extern UINT	g_uStatus;
				::PostCmd(CMD_NORMAL + 952, 0);
				DWORD dwOldARGB = g_objGameMap.GetARGB();
				g_uStatus = _STATUS_WAITING;
				IF_NOT (g_objGameMap.Create(m_pInfo->dwData))
					return;

				g_objGameMap.SetARGB(dwOldARGB);

				g_objHero.SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
				g_objHero.SetDir(m_pInfo->unDir);
				g_objHero.ResetActionData();

				CMyPos posWorld;
				g_objHero.GetWorldPos(posWorld);

				posWorld.x	-=CMyBitmap::GetScreenWidth()/2;
				posWorld.y	-=CMyBitmap::GetScreenHeight()/2;

				g_objGameMap.SetViewPos(posWorld);

				g_objHero.EndMagicBusy();
				g_objHero.CPlayer::m_bMagicLock = false;
				g_objHero.m_setCmd.clear();
				g_objHero.StopLifeSkill();

				CCommand cmd;
				cmd.iType	=_COMMAND_STANDBY;
				cmd.iStatus	=_CMDSTATUS_BEGIN;

				g_objHero.SetCommand(&cmd);

				if (g_objHero.m_nMirrorLook != 0)
					g_objHero.CreateMirror(g_objHero.m_nMirrorLook);
				else
					g_objHero.DestroyMirror();
				g_objHero.m_objCombatRegion.Clear();
				g_objHero.QueryAutoRun()->Interrupt();

				g_uStatus = _STATUS_NORMAL;
				CastleManagerQuery()->Reinit();
				{ CRealmSet* pSet = FeatureHubQuery()->GetRealmSet(); if (pSet) pSet->Reset(); }
			}
		}
		break;

	case actionLeaveMap:
		{
			CPlayer* pLeaver = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
			if (pLeaver)
			{
				if ((pLeaver->GetID() <= 999999 || pLeaver->GetID() >= 4001000000u) && pLeaver->TestStatus(USERSTATUS_DIE))
				{
					CMyPos posWorld;
					pPlayer->GetWorldPos(posWorld);

					g_objGameMap.Add3DMapEffect(posWorld, "BodyDisapear");
				}

				BOOL bDelObj	=true;
				g_objPlayerSet.DelPlayer(m_pInfo->idUser, bDelObj);
			}
		}
		break;

	case actionGetItemSet:
		{
			CMsgAction msg;










			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetGoodFriend));
			msg.Send();
			::PostCmd(CMD_SETPKMODE, 0);
			g_objHero.m_bData12BC = 1;
		}
		break;

	case actionGetGoodFriend:
		{
			CMsgAction msg;

			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetWeaponSkillSet));
			msg.Send();
		}
		break;

	case actionGetWeaponSkillSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetMagicSet));
			msg.Send();
		}
		break;

	case actionGetMagicSet:
		{
			g_objHero.m_dwTimeQueryWeaponSkill = ::TimeGet();
		}
		break;

	case actionGetSynAttr:
		{
			g_objHero.SetQuerySchoolMember(false);
			g_objHero.QuerySchoolMember();
			g_objHero.SendMsg2046Action1();
			g_objHero.OpenPackage2(g_objHero.GetID(), 0x46);
		}
		break;

	case actionQuerySchoolMember:
		{
			g_objHero.SetQuerySchoolMember(true);
			CMsgAction msg;


			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionCheckCarryStatus));
			msg.Send();
			g_objHero.m_bData11C0 = 1;
		}
		break;

	case actionCheckCarryStatus:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionQueryCharmSort));
			msg.Send();
			::PostCmd(0x7D0, 0);
			CMsgAction msgQuerySkill;

			MYASSERT (msgQuerySkill.Create(g_objHero.GetID(), 0, 0, 0, actionQuerySkillSet));
			msgQuerySkill.Send();
			FeatureHubQuery()->Send1032_6B();
			FeatureHubQuery()->SendNameEB();
		}
		break;
	case actionQuerySkillSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0,actionGetFamilyAttr));
			msg.Send();
		}
		break;
	case actionGetFamilyAttr:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0,actionQueryPwdState));
			msg.Send();
		}
		break;
	case actionQueryPwdState:
		{
			g_objHero.m_dwData630C = m_pInfo->dwData;
			g_objHero.ShowPwdProtectTip(0);
			g_objHero.QuerySynPrompt()->SetReady(true);
			g_objHero.QuerySynPrompt()->Refresh();
			FeatureHubQuery()->PopEntry16C();
			g_objHero.QuerySynTotem()->SetDataE8(1);
			char szPath[256] = "";
			sprintf(szPath, "Log/%s/%s/", g_szServerName, g_objHero.GetName());
			if ((USHORT)g_objHero.GetSyndicateRank() >= 900 && g_objHero.QuerySynTotem()->GetData94() < 64)
				RoleDataQueryEx()->LoadBattleAdd(szPath);
			RoleDataQueryEx()->LoadBatch(szPath);
			CMsgAction msg;








			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionQueryCard));
			msg.Send();
		}
		break;
	case action25CC:
		{
			::PostCmd(0x66B, 0);
			FeatureHubQuery()->SetData30C(1);
			FeatureHubQuery()->PostEntry284();
			FeatureHubQuery()->UpdateFlag308();
			FeatureHubQuery()->PostData2F4();
			FeatureHubQuery()->SetData358(::TimeGet());
			g_objHero.Send2051Action10();
			::PostCmd(CMD_NORMAL + 927, 0);
		}
		break;
	case actionEquip:
		{
			pPlayer->SetRWeapon(m_pInfo->dwData);
		}
		break;
	case actionUnequip:
		{
			pPlayer->SetRWeapon(ID_NONE);
		}
		break;
	case actionUplev:
		{
			if (pPlayer->IsMyPet())
			{
				char szMsg[256] = "";
				sprintf(szMsg, GameDataSetQuery()->GetStr(100178), pPlayer->GetName() );
				g_objGameMsg.AddMsg(szMsg);
			}
			pPlayer->DoLevelUp();
		}
		break;
	case actionSetPkMode:
		{
			g_objHero.SetPkMode(m_pInfo->iData, false);
		}
		break;
	case actionChangeFace:
		{
			pPlayer->SetHead((USHORT)m_pInfo->dwData);
			if (g_objHero.GetID() == m_pInfo->idUser)
			{
				ChaterInfoMgrQuery()->SetHeroFace((m_pInfo->dwData + 1) * 10000 + pPlayer->GetLook());
				::PostCmd(0x413, 0);
			}
		}
		break;

	case actionAbortMagic:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.EndMagicBusy();
				g_objHero.StopChargeUp();
			}
		}
		break;

	case actionCreateBooth:
	case actionResumeBooth:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_objBoothManager.Open(m_pInfo->idTarget);
		}
		break;

	case actionGetMoney:
		{
			pPlayer->AddMoneyEffect(m_pInfo->dwData);
		}
		break;

	case actionKickBack:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
			{
				CMyPos posCell;
				posCell.x = m_pInfo->unPosX;
				posCell.y = m_pInfo->unPosY;
				g_objHero.ResetActionData();
				g_objHero.ResetStepDir();
				g_objHero.SetPos(posCell);
				g_objHero.SetAlignPos(posCell.x, posCell.y);
				CMsgAction msg;
				if(msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionSynchro, posCell.x, posCell.y))
					msg.Send();
			}
			if(pPlayer->IsMyPet())
			{
				CMyPos posCell;
				pPlayer->GetPos(posCell);
				posCell.x = m_pInfo->unPosX;
				posCell.y = m_pInfo->unPosY;
				pPlayer->ResetActionData();
				pPlayer->ResetStepDir();
				pPlayer->SetPos(posCell);
				CMsgAction msg;
				if(msg.Create(pPlayer->GetID(), 0, 0, pPlayer->GetDir(), actionSynchro, posCell.x, posCell.y))
					msg.Send();
			}
		}
		break;

	case actionOpenDialog:
		{
			FeatureHubQuery()->OpenFeatureDialog(m_pInfo->dwData);
		}
		break;

	case action266C:
		::PostCmd(0x588, m_pInfo->dwData > 40 ? 40 : m_pInfo->dwData);
		break;

	case actionStudentApply:
		{
			g_objHero.SetLastStudentApply(m_pInfo->idUser, m_pInfo->dwData);
		}
		break;

	case actionTeacherApply:
		{
			g_objHero.SetLastTeacherApply(m_pInfo->idUser, m_pInfo->dwData);
		}
		break;

	case actionLockUser:
		{
			pPlayer->SetRoleLock(true);
			if(m_pInfo->idUser == g_objHero.GetID())
			{
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			}
			pPlayer->ResetStepDir();
			pPlayer->ResetActionData();
			CMyPos posCell = {m_pInfo->unPosX, m_pInfo->unPosY};
			CMyPos posWorld;
			g_objGameMap.Cell2World(posCell.x, posCell.y,posWorld.x, posWorld.y);
			pPlayer->SetDir(m_pInfo->unDir);
			pPlayer->SetPos(posCell);
			pPlayer->SetWorldPos(posWorld);
		}
		break;

	case actionUnLockUser:
		{
			BOOL bLocked = pPlayer->IsRoleLock();
			pPlayer->SetRoleLock(false);
			if(m_pInfo->idUser == g_objHero.GetID() && bLocked)
			{
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			}
		}
		break;

	case actionSoundEffect:
		{
			EffectIndex* pIndex = RoleDataQuery()->GetEffectIndexInfo(m_pInfo->dwData);
			if(pIndex)
			{
				pPlayer->m_objEffect.Add((char*)pIndex->strEffect.c_str(),false,0,pPlayer->GetLook());
				pPlayer->Disappear(pIndex->dwData);
				CMyPos posWorld;
				g_objGameMap.Cell2World(m_pInfo->unPosX, m_pInfo->unPosY, posWorld.x, posWorld.y);
				::DXPlaySound((char*)pIndex->strWave.c_str(), posWorld.x, posWorld.y, 1000);
			}
		}
		break;

	case actionMagicTrack:
		{
			if(m_pInfo->idUser == g_objHero.GetID())
			{
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			}
			pPlayer->ResetStepDir();

			CMyPos posWorld, posCell;
			pPlayer->GetActionEndPos(posWorld.x, posWorld.y);
			pPlayer->SetWorldPos(posWorld);
			g_objGameMap.World2Cell(posWorld.x, posWorld.y, posCell.x, posCell.y);
			pPlayer->SetPos(posCell);

			pPlayer->ResetActionData();
			pPlayer->SetDir(m_pInfo->unDir);
			CCommand cmd;
			cmd.iType	= _COMMAND_INTONE;
			cmd.iStatus	= _CMDSTATUS_BEGIN;
			cmd.nDir	= m_pInfo->unDir;
			cmd.bData	= false;
			cmd.bAddUp  = true;
			cmd.dwData  = 2;
			cmd.posTarget.x = m_pInfo->unPosX;
			cmd.posTarget.y = m_pInfo->unPosY;
			TrackInfo* pInfo = RoleDataQuery()->GetTrackInfo(m_pInfo->dwData);
			if(pInfo)
			{
				cmd.nTargetZ = pInfo->nHeight;
				cmd.nData = pInfo->nAction;
				strcpy(cmd.szString0, pInfo->strEffect.c_str());
				strcpy(cmd.szString1, pInfo->strWave.c_str());
				cmd.nFrameInterval = pInfo->nFrameInterval;
				cmd.nFrameStart = pInfo->nStartFrame;
				cmd.nFrameEnd = pInfo->nEndFrame;
			}
			else
			{
				cmd.nData = _ACTION_STANDBY;
			}
			CCommand* pCmd = new CCommand;
			memcpy(pCmd, &cmd, sizeof(CCommand));
			pPlayer->m_setCmd.push_back(pCmd);
		}
		break;

	case actionBurstXp:
		{
			if (m_pInfo->dwData == 0)
			{
				if (m_pInfo->idUser == g_objHero.GetID())
				{
					g_objHero.EndDataE3C();
					g_objHero.SetXP(0);
					::PostCmd(0x40E, 0);
				}
				else
				{
					CPlayer* pRole = g_objPlayerSet.GetPlayer(m_pInfo->idUser, false);
					if (pRole)
					{
						pRole->EndDataE3C();
					}
				}
			}
		}
		break;

	case action259A:
		{
			g_objHero.ReplaceStatus(g_objHero.GetRoleStatus() | CRoleStatus(0x0200000000000000) | CRoleStatus(0x0000000000000001));
			g_objHero.m_bData502C = 1;
			g_objHero.KeepPetItem2AndKillPets();
		}
		break;

	case actionChangeToRandomPos:
		if (m_pInfo->idUser == g_objHero.GetID())
		{
			g_objHero.SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
			g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			g_objHero.EndMagicBusy();
			g_objHero.CPlayer::m_bMagicLock = false;
			g_objHero.m_setCmd.clear();
			g_objHero.ResetActionData();
			g_objHero.m_objCombatRegion.Clear();
			g_objGameMap.ClearRegionEffect();
			g_objHero.QueryAutoRun()->Interrupt();
		}
		else
		{
			pPlayer->ResetActionData();
			pPlayer->ResetStepDir();
			pPlayer->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
			CMyPos posAlign = g_objHero.GetAlignPos();
			g_objPlayerSet.ProcessManager(posAlign.x, posAlign.y);
		}
		break;

	case action2609:
		g_objHero.AddPetRole(CPet::CreateNewPet(m_pInfo->idUser, 0, m_pInfo->dwData), 0);
		break;

	case action259D:
		::PostCmd(0x4A5, 0);
		break;

	case action259E:
		::PostCmd(0x4A6, 0);
		break;

	case action260E:
		::PostCmd(0x4B0, m_pInfo->dwData);
		break;

	case action2611:
		if (m_pInfo->dwData != 0)
			::PostCmd(0x4B0, m_pInfo->dwData);
		break;

	case action2612:
	case actionProbeResult:
	case action2622:
		::PostCmd(0x4B0, 1);
		break;

	case action25CD:
		{
			DWORD dwProfession = pPlayer->GetProfession();
			if (dwProfession == 10)
				pPlayer->m_objEffect.Add("CoolPose02", 0, 0, 0, 0);
			else if (dwProfession == 20)
				pPlayer->m_objEffect.Add("CoolPose01", 0, 0, 0, 0);
			else
				pPlayer->m_objEffect.Add("CoolPose03", 0, 0, 0, 0);
		}
		break;

	case action2613:
		g_objHero.m_dwData524C = m_pInfo->dwData;
		::PostCmd(0x4B4, 1);
		break;

	case action2614:
		g_objHero.m_dwData5248 = m_pInfo->dwTimeStamp;
		::PostCmd(0x4B4, 2);
		break;

	case action2615:
		::PostCmd(0x4B5, m_pInfo->dwData);
		break;

	case action2616:
		pPlayer->m_objEffect.Add("TransMissionScroll", 0, 0, pPlayer->GetLook(), 0);
		break;

	case action2619:
		::PostCmd(0x43F, 1);
		break;

	case action261A:
		::PostCmd(0x4B1, 2);
		break;

	case action2618:
		{
			if(m_pInfo->idUser != g_objHero.GetID())
				break;
			CPet* pPet = g_objHero.GetPetByItem(m_pInfo->dwTimeStamp, 0);
			if(!pPet)
				break;
			g_objHero.m_idData1D90 = pPet->GetID();
			pPet->SetCoolDown(m_pInfo->unDir, ::TimeGet(), 1);
			CPlayer* pRole = g_objPlayerSet.GetPlayer(pPet->GetID());
			if(pRole)
				pRole->m_objEffect.Add(m_pInfo->dwData != 0 ? "talentsucceed2" : "talentfail2", 0, 0, pRole->GetLook(), 0);
			::PostCmd(0x4B7, m_pInfo->dwData);
		}
		break;

	case action2617:
		{
			if(m_pInfo->idUser != g_objHero.GetID())
				g_objHero.m_objTeam.SetMemberFlag(m_pInfo->idUser, m_pInfo->dwData != 0);
		}
		break;

	case action25CF:
		{
			int nSum = ::ExeSum(NULL);
			CMsgAction msg;
			if (msg.Create(nSum, g_objHero.GetID(), action25CF))
				msg.Send();
		}
		break;

	case action25D8:
		{
			if(m_pInfo->idUser != g_objHero.GetID())
				break;
			g_objHero.m_dwData11D8 = m_pInfo->dwData != 0 ? ::TimeGet() + m_pInfo->dwData * 1000 : 0;
			g_objHero.m_dwData11DC = ::TimeGet() / 1000;
			g_objHero.m_dwData11E0 = m_pInfo->dwTimeStamp;
			g_objHero.SetData1588(::ServerDaysTo(m_pInfo->dwTimeStamp / 1000000 + 2000, m_pInfo->dwTimeStamp % 1000000 / 10000, m_pInfo->dwTimeStamp % 10000 / 100, m_pInfo->dwTimeStamp % 100));
			if (m_pInfo->dwData <= 86400 && m_pInfo->dwData > 60)
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(120135));
		}
		break;

	case action25D9:
		{
			if(m_pInfo->idUser != g_objHero.GetID())
				break;
			g_objHero.m_objEffect.Add("mdexp", 0, 0, 0, 0);
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(120134));
		}
		break;

	case actionTableRequest:
		g_objHero.m_dwTableParam[0] = m_pInfo->dwData;
		::PostCmd(0x4BE, 0);
		break;

	case actionTableClear:
		{
			int nCompatible = 0;
			RoleDataQueryEx()->GetCompatible("10002", &nCompatible);
			if (nCompatible != 0 && g_objHero.GetLev() >= 10)
				g_objHero.m_ucData6394 = 1;
			else
				g_objHero.ActTable(3, 0);
		}
		break;

	case actionTableAct:
		g_objHero.m_dwTableParam[1] = m_pInfo->unPosX;
		g_objHero.m_dwTableParam[2] = m_pInfo->unPosY;
		g_objHero.m_dwTableParam[0] = m_pInfo->dwData;
		::PostCmd(0x4BE, 3);
		break;

	case action2620:
		::PostCmd(0x4C2, m_pInfo->dwData);
		break;

	case action2628:
		pPlayer->m_objEffect.Add("UltraAddtion", 0, 0, pPlayer->GetLook(), 0);
		break;

	case action25DA:
		g_objHero.m_objEffect.Add("bless", 0, 0, 0, 0);
		break;

	case action262A:
		g_objHero.m_dwData52B8 = m_pInfo->dwData;
		g_objHero.m_dwData52BC = m_pInfo->dwTimeStamp;
		g_objHero.m_dwData52C0 = m_pInfo->unPosX;
		g_objHero.m_dwData52C4 = m_pInfo->unPosY;
		::PostCmd(0x4C8, 0);
		break;

	case action2629:
		{
			char szEffect[128] = "";
			sprintf(szEffect, "lottery%02d-%02d", m_pInfo->unDir, m_pInfo->dwData);
			pPlayer->m_objEffect.Add(szEffect, 0, 0, pPlayer->GetLook(), 0);

			memset(szEffect, 0, sizeof(szEffect));
			sprintf(szEffect, "quickLottery%02d-%02d", m_pInfo->unDir, m_pInfo->dwData);
			FeatureHubQuery()->SetStr4B8(std::string(szEffect));
		}
		break;

	case action262D:
		g_objHero.m_dwData52E0 = m_pInfo->dwData;
		g_objHero.m_dwData52DC = ::TimeGet();
		break;

	case action2664:
		{
			pPlayer->m_objEffect.Add("guardian", 0, 0, pPlayer->GetLook(), 0);
			if(m_pInfo->idUser == g_objHero.GetID())
			{
				g_objHero.m_dwData1270 = ::TimeGet();
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129032));
				char szMsg[256] = "";
				if (g_objHero.m_dwData126C != 0)
				{
					sprintf(szMsg, GameDataSetQuery()->GetStr(129033), g_objHero.m_dwData126C / 100, g_objHero.m_dwData126C % 100);
					g_objGameMsg.AddMsg(szMsg);
				}
			}
			if(m_pInfo->dwTimeStamp == g_objHero.GetID())
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129029));
		}
		break;

	case action25D2:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.StopLifeSkill();
		}
		break;

	case action263C:
		{
			CItem* pItem = g_objHero.GetItem(m_pInfo->dwTimeStamp, true);
			if (pItem)
				pItem->SetWord1((USHORT)m_pInfo->dwData);
		}
		break;

	case action2645:
		::PostCmd(0x653, m_pInfo->dwData);
		break;

	case action2646:
		::PostCmd(0x654, m_pInfo->dwData);
		break;

	case action2673:
		if (!g_objHero.m_objEffect.TestEffect("skill305"))
			g_objHero.m_objEffect.Add("skill305", 0, 0, 0, 0);
		::PostCmd(0x716, m_pInfo->unDir);
		break;

	case action2675:
		g_objHero.SetData5E28(m_pInfo->dwData);
		break;

	case action2674:
		{
			CItem* pItem = g_objHero.GetItem(g_objHero.m_dwData62F0, true);
			CItem::EudemonInfo* pEudemonInfo = pItem->m_pEudemonInfo;
			DWORD dwSlot[5];
			dwSlot[0] = pItem->m_infoType.ucMagic1;
			dwSlot[1] = pItem->m_infoType.ucMagic2;
			dwSlot[2] = pItem->m_infoType.ucMagic3;
			dwSlot[3] = pEudemonInfo ? pEudemonInfo->m_ucData2B4 : 0;
			dwSlot[4] = pEudemonInfo ? pEudemonInfo->m_ucData2B5 : 0;
			if (!pItem)
				break;
			for (int i = 0; i < 5; i++)
			{
				if (g_objHero.m_dwData62EC != dwSlot[i])
					continue;
				switch(i)
				{
				case 0:	pItem->m_infoType.ucMagic1 = 0xFF;	break;
				case 1:	pItem->m_infoType.ucMagic2 = 0xFF;	break;
				case 2:	pItem->m_infoType.ucMagic3 = 0xFF;	break;
				case 3:	if (pEudemonInfo) pEudemonInfo->m_ucData2B4 = 0xFF;	break;
				case 4:	if (pEudemonInfo) pEudemonInfo->m_ucData2B5 = 0xFF;	break;
				}
				::PostCmd(0x717, 0);
				break;
			}
		}
		break;

	case action267B:
	case action267D:
		{
			int nCompatible = 0;
			RoleDataQueryEx()->GetCompatible("10002", &nCompatible);
			if (nCompatible == 0 || g_objHero.GetLev() < 10)
				break;
			if (m_pInfo->unPosX == 0)
			{
				g_objHero.m_dwData638C = 1;
				::PostCmd(0x71E, 0);
			}
			else if (m_pInfo->unPosX == 1)
			{
				g_objHero.m_dwData638C = 2;
				::PostCmd(0x71E, 0);
			}
			else if (m_pInfo->unPosX == 2)
			{
				g_objHero.m_dwData638C = 3;
				if (g_objHero.m_ucData63E8)
					::PostCmd(0x71E, 0);
				else if (g_objHero.m_ucData6394)
					g_objHero.ActTable(3, 0);
			}
		}
		break;

	case action261B:
		::PostCmd(0x7D2, 0);
		::PostCmd(0x3EB, 0);
		break;

	case action267E:
		::PostCmd(0x662, m_pInfo->unDir);
		break;

	case action2680:
		g_objHero.QueryAntiAddiction()->SetEnable(m_pInfo->dwData == 1);
		break;

	case action2681:
		g_objHero.QueryAntiAddiction()->SetTime(m_pInfo->unPosX, m_pInfo->unPosY);
		break;

	case actionQueryCard:
		if (m_pInfo->dwData == 1)
			::PostCmd(0x5AA, 0);
		break;

	case action263D:
		{
			CItem* pItem = g_objHero.GetItemBySource(m_pInfo->dwData, 0);
			if (pItem)
				pItem->SetWord17(m_pInfo->unDir);
			COUNSELLOR_INFO* pRecord = CounsellorQuery()->GetActive(m_pInfo->dwData);
			if (pRecord)
			{
				pRecord->dwTime	=m_pInfo->unDir + 360000;
				::PostCmd(0x5BB, 1);
			}
		}
		break;
	}
}
