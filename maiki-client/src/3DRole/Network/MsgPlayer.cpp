#include "AllMsg.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "3droledata.H"
#include "3DRoleDataEx.h"
#include "3dGameMap.h"
#include "GameMsg.h"
#include "MonsterFace.h"
#include "CharmRank.h"
CMsgPlayer::CMsgPlayer()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgPlayer::~CMsgPlayer()
{
}

BOOL CMsgPlayer::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_PLAYER != this->GetType())
		return false;

	return true;
}
void CMsgPlayer::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgPlayer, id:%u, pos(%u,%u)", m_pInfo->id, m_pInfo->usPosX, m_pInfo->usPosY);
#endif
	if (m_pInfo->id == g_objHero.GetID())
	{
		return;
	}

	if(m_pInfo->dwLookFace == 0)
		return;

	if (g_objGameMap.m_idDoc == 1010)
		return;

	char szName[_MAX_NAMESIZE]		="";
	m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);

	if (m_pInfo->id == 0)
		return;

	CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(m_pInfo->id);
	if (!pPlayer)
	{
		pPlayer	=new CPlayer;
		IF_NOT (pPlayer)
			return;



		pPlayer->SetID(m_pInfo->id);
		pPlayer->SetName(szName);
		if(CRole::GetIDType(m_pInfo->id) == _PLAYER_ID_DYNNPC)
		{
			pPlayer->SetRoleType(_ROLE_STATUARY_NPC);
			pPlayer->Create(m_pInfo->dwLookFace%1000, _ROLE_VIEW_STATUARY);
		}
		else
		{
			pPlayer->SetRoleType(_ROLE_PLAYER);
			pPlayer->Create(m_pInfo->dwLookFace%1000);

			if (0 == strcmp(g_objHero.m_szWanted, szName))
			{
				CMsgName msg;
				if (msg.Create(NAMEACT_QUERY_WANTED, ""))
					msg.Send();
			}

			if (0 == strcmp(g_objHero.m_szPoliceWanted, szName))
			{
				CMsgName msg;
				if (msg.Create(NAMEACT_QUERY_POLICEWANTED, ""))
					msg.Send();
			}
		}

		if (m_pInfo->ucData40 == 0) {
			MYASSERT (g_objPlayerSet.AddPlayer(pPlayer));
		} else if (m_pInfo->ucData40 == 1)
		{
			SAFE_DELETE(g_pViewPlayer);
			pPlayer->SetNobilityRank(m_pInfo->ucNobilityRank, false);
			g_pViewPlayer = pPlayer;
			::PostCmd(CMD_NORMAL + 2200, m_pInfo->id);
		}
	}

	pPlayer->SetDataEBC(m_pInfo->ucData47);
	pPlayer->SetName(szName);

	if (pPlayer->IsNpc())
	{
		pPlayer->SetLev(m_pInfo->dwMonsterLevel);
		pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->dwMonsterLife);

		pPlayer->SetMonsterTypeId(m_pInfo->dwMonsterType);
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(m_pInfo->dwMonsterType);
		if (pInfo)
		{
			pPlayer->SetMaxLife(pInfo->nMaxLife);
			pPlayer->SetAddSize(pInfo->nAddSize);
			pPlayer->SetZoomPercent(pInfo->nZoomPercent);
		}
	}
	else
	{
		pPlayer->SetLev(m_pInfo->ucLevel);
		pPlayer->SetProfession(m_pInfo->ucProfession);
		pPlayer->SetTutorLevel(m_pInfo->ucTutorLevel);
		pPlayer->SetNobilityRank(m_pInfo->ucNobilityRank, true);
		pPlayer->SetUcF7C(m_pInfo->ucData41);
		pPlayer->m_byB8C[2] = m_pInfo->ucData42;
	}

	if(pPlayer->IsPet())
	{
		pPlayer->SetMonsterTypeId(m_pInfo->dwMonsterType);
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(m_pInfo->dwMonsterType);
		if (pInfo)
		{
			pPlayer->SetMaxLife(m_pInfo->idOwner);
			pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->dwMonsterType);
			pPlayer->SetAddSize(pInfo->nAddSize);
			pPlayer->SetZoomPercent(pInfo->nZoomPercent);
		}
	}
	else if (pPlayer->IsMonster() && !pPlayer->IsGuard())
	{
		const CMonsterInfo* pMonsterInfo = RoleDataQuery()->GetMonsterInfoByType(m_pInfo->dwMonsterType);
		if (pMonsterInfo)
			if (g_objHero.QueryMonsterFace()->GetCount(pMonsterInfo->dwReserved[2], 0) == -1)
			{
				CMsg1028 msg;
				if (msg.Create(g_objHero.GetID(), pMonsterInfo->dwReserved[2] + 1000000000, 0, 0, 1))
					msg.Send();
			}
			else if (!g_objHero.QueryMonsterFace()->IsFaceExist(pMonsterInfo->dwReserved[2]))
				g_objHero.QueryMonsterFace()->AddFace(pMonsterInfo->dwReserved[2], g_objHero.QueryMonsterFace()->GetCount(pMonsterInfo->dwReserved[2], 0), 0);
	}

	CRoleStatus status;
	status.i64High = (((__int64)(int)m_pInfo->dwStatus[1]) << 32) | (__int64)(int)m_pInfo->dwStatus[0];
	status.i64Low = (((__int64)(int)m_pInfo->dwStatus[3]) << 32) | (__int64)(int)m_pInfo->dwStatus[2];
	pPlayer->ReplaceStatus(status);
	pPlayer->SetDir(m_pInfo->ucDir);
	pPlayer->m_pIRoleView->SetVariable(_VAR_DIR, m_pInfo->ucDir);

	if(m_pInfo->ucPose == _ACTION_SITDOWN)
		m_pInfo->ucPose = _ACTION_SITDOWN_STATIC;
	pPlayer->SetPose(m_pInfo->ucPose);

	pPlayer->SetHead((m_pInfo->dwLookFace/10000)%1000);
	pPlayer->SetSex(m_pInfo->dwLookFace%10);
	pPlayer->SetDataA48(m_pInfo->ucActionSpeed);

	if (pPlayer->IsPet() && pPlayer->TestStatus(USERSTATUS_GHOST))
		pPlayer->SetLook(999);
	else
		pPlayer->SetLook(m_pInfo->dwLookFace%1000);

	pPlayer->SetHair(m_pInfo->usHair);
	pPlayer->SetArmor(m_pInfo->dwArmorType);
	pPlayer->SetDwBA4(m_pInfo->dwArmorType);
	pPlayer->SetDataB4(m_pInfo->ucData56);
	if (pPlayer->IsPlayer())
	{
		CCharmRank* pCharmRank = pPlayer->GetCharmRank();
		if (pCharmRank)
			{ pCharmRank->SetRedRose(m_pInfo->ucData43, m_pInfo->ucData44); pCharmRank->SetWhiteRose(m_pInfo->ucData45, m_pInfo->ucData46); pPlayer->SetUcA0D(); }
		pPlayer->SetDataDD8(m_pInfo->dwData4C, m_pInfo->usData50);
	}
	pPlayer->SetRWeapon(m_pInfo->dwWeaponRType);
	pPlayer->Transform(m_pInfo->dwLookFace/10000000);

	if(pPlayer->IsMonster())
	{
		pPlayer->SetLife(m_pInfo->dwMonsterLife);
	}
	else if (m_pInfo->dwMountType)
	{
		int idMount, nZoomPercent;
		if (RoleDataQueryEx()->GetMountType(m_pInfo->dwMountType >> 8, (UCHAR)m_pInfo->dwMountType, &idMount, &nZoomPercent))
		{
			if (!pPlayer->GetDataD4())
			{
				pPlayer->SetMount(idMount);
				pPlayer->SetZoomPercent(nZoomPercent);
			}
		}
	}
	else
	{
		pPlayer->SetMount(0);
	}

	OBJID idSyndicate = m_pInfo->dwSynID_Rank;
	DWORD dwRank = m_pInfo->usSynRank & 0x7fff;
	MYASSERT (!pPlayer->IsPet());
	pPlayer->SetSyndicateID(idSyndicate);
	pPlayer->SetSyndicateRank(dwRank);
	pPlayer->SetDataEB1((m_pInfo->usSynRank >> 15) & 1);
	pPlayer->SetDataE0(m_pInfo->usData54);

	if (pPlayer->IsDead() && !pPlayer->TestStatus(USERSTATUS_GHOST))
	{
		CCommand cmd;
		cmd.iType		=_COMMAND_POSE;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nData		=_ACTION_BODY0;
		cmd.nDir		=m_pInfo->ucDir;

		pPlayer->SetCommand(&cmd);
	}
	else if(!pPlayer->IsPet())
	{
		CCommand cmd;
		cmd.iType		=_COMMAND_EMOTION;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nData		=m_pInfo->ucPose;
		cmd.nDir		=m_pInfo->ucDir;

		pPlayer->SetCommand(&cmd);
		pPlayer->SetPetSocialAction(m_pInfo->ucPose, m_pInfo->ucDir);
	}

	int nPosX = m_pInfo->usPosX, nPosY = m_pInfo->usPosY;
	pPlayer->SetPos(nPosX, nPosY);
	if(CRole::GetIDType(m_pInfo->id) == _PLAYER_ID_DYNNPC)
	{
		if (pPlayer->m_pIRoleView)
			pPlayer->m_pIRoleView->SetVariable(_VAR_FRAME, m_pInfo->usStatuaryFrame);
		if(dwRank == RANK_LEADER)
		{
			pPlayer->SetMaxLife(RoleDataQuery()->GetLeaderMaxLife());
			pPlayer->SetZoomPercent(RoleDataQuery()->GetLeaderScale());
			pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->usStatuaryLife*100);
		}
		else if(dwRank == RANK_ASSISTANT)
		{
			pPlayer->SetMaxLife(RoleDataQuery()->GetAssistantMaxLife());
			pPlayer->SetZoomPercent(RoleDataQuery()->GetAssistantScale());
			pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->usStatuaryLife*100);
		}
		else if(dwRank == RANK_SUBLEADER)
		{
			pPlayer->SetMaxLife(RoleDataQuery()->GetSubLeaderMaxLife());
			pPlayer->SetZoomPercent(RoleDataQuery()->GetSubLeaderScale());
			pPlayer->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->usStatuaryLife*100);
		}
		NpcTypeInfo* pNpcInfo = RoleDataQuery()->GetNpcTypeInfo(m_pInfo->dwLookFace/10);
		if (pNpcInfo)
		{
			pPlayer->SetZoomPercent(pNpcInfo->nZoomPercent);
			if (_stricmp(pNpcInfo->szNpcName, "NULL") != 0)
				pPlayer->SetNpcTitle(pNpcInfo->szNpcTitle);
		}
	}

	pPlayer->SetSpeedRate(m_pInfo->ucActionSpeed);
	pPlayer->SetMercenaryLevel(m_pInfo->ucMercenaryLevel);
	if (m_pInfo->dwMirrorLook)
		pPlayer->CreateMirror(m_pInfo->dwMirrorLook);
	else
		pPlayer->DestroyMirror();
}

CPlayer*	g_pViewPlayer	= NULL;
OBJID		g_idViewPlayer	= 0;
