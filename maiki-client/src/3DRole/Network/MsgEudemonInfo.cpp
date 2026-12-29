#include "AllMsg.h"
#include "Player.h"
#include "Pet.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "3DRoleData.h"
#include "Item.h"

CMsgEudemonInfo::CMsgEudemonInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgEudemonInfo::~CMsgEudemonInfo()
{

}

BOOL CMsgEudemonInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_EUDEMONINFO != this->GetType())
		return false;

	return true;
}

void CMsgEudemonInfo::Process(void *pInfo)
{
	if (m_pInfo->id == g_objHero.GetID())
	{
		return;
	}

	if(m_pInfo->dwLookFace == 0)
		return;

	char szName[_MAX_NAMESIZE]		="";
	m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
	if (m_pInfo->id == 0)
		return;
	CPet* pPet	=NULL;
	BOOL bNew	=false;
	if (!m_pInfo->ucHeroKeeps)
		pPet	=(CPet*)g_objPlayerSet.GetPlayer(m_pInfo->id);
	if (m_pInfo->ucHeroKeeps || !pPet)
	{
		bNew	=true;
		pPet	=new CPet;
		MYASSERT (pPet);
		pPet->SetRoleType(_ROLE_PLAYER);
		pPet->SetID(m_pInfo->id);
		pPet->Create(m_pInfo->dwLookFace%1000);
	}
	if (m_pInfo->ucHeroKeeps)
	{
		g_objHero.AddPetKept(pPet);
	}
	else if (bNew)
	{
		MYASSERT (g_objPlayerSet.AddPlayer(pPet));
	}
	pPet->SetName(szName);

	pPet->SetPetOwnerId(m_pInfo->idOwner);
	pPet->SetMonsterTypeId(m_pInfo->idMonsterType);
	pPet->SetMaxLife(m_pInfo->usMaxLife);
	pPet->SetData(CPlayer::_PLAYER_LIFE, m_pInfo->usCurLife);

	pPet->ClearKeyDeque();
	for (int i = 0; i < 5; i++)
		pPet->AddKeyDeque(m_pInfo->ucKey[i]);

	if (m_pInfo->ucRankType != 0)
	{
		PetRankInfo infoRank;
		infoRank.usType		= m_pInfo->ucRankType;
		infoRank.usLevel	= m_pInfo->ucRankLevel;
		UCHAR ucLevel = m_pInfo->ucRankLevel;
		if (ucLevel <= 1)
			infoRank.usShow = 1;
		else if (ucLevel <= 5)
			infoRank.usShow = 2;
		else if (ucLevel <= 20)
			infoRank.usShow = 3;
		else if (ucLevel <= 100)
			infoRank.usShow = 4;
		else
			infoRank.usShow = (ucLevel > 120) ? 6 : 5;
		pPet->SetRankInfo(&infoRank);
	}
	pPet->m_dwStar = m_pInfo->dwStar;
	pPet->m_dwData14FC = m_pInfo->ucData2A;
	pPet->m_dwData1500 = m_pInfo->usData3C;

	const CMonsterInfo* pPetInfo = RoleDataQuery()->GetMonsterInfoByType(m_pInfo->idMonsterType);
	if (pPetInfo)
	{
		pPet->SetAddSize(pPetInfo->nAddSize);
		pPet->SetZoomPercent(pPetInfo->nZoomPercent);
	}

	CRoleStatus status;
	status.i64High = ((__int64)(int)m_pInfo->dwStatus[1]) << 32;
	status.i64High |= (__int64)(int)m_pInfo->dwStatus[0];
	status.i64Low = ((__int64)(int)m_pInfo->dwStatus[3]) << 32;
	status.i64Low |= (__int64)(int)m_pInfo->dwStatus[2];
	pPet->ReplaceStatus(status);

	pPet->SetDir(m_pInfo->ucDir);
	pPet->m_pIRoleView->SetVariable(_VAR_DIR, m_pInfo->ucDir);
	if(m_pInfo->ucPose == _ACTION_SITDOWN)
		m_pInfo->ucPose = _ACTION_SITDOWN_STATIC;
	pPet->SetPose(m_pInfo->ucPose);

	if (pPet->TestStatus(USERSTATUS_GHOST))
		pPet->SetLook(999);
	else
		pPet->SetLook(m_pInfo->dwLookFace%1000);
	pPet->Transform(m_pInfo->dwLookFace/10000000);

	if (pPet->IsDead() && !pPet->TestStatus(USERSTATUS_GHOST))
	{
		pPet->ResetActionData();
		CCommand cmd;
		cmd.iType		=_COMMAND_POSE;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nData		=_ACTION_BODY0;
		cmd.nDir		=m_pInfo->ucDir;

		pPet->SetCommand(&cmd);
	}
	else
	{
		CPlayer* pOwner = g_objPlayerSet.GetPlayer(pPet->GetPetOwnerId());
		if (pOwner)
		{
			CCommand* pCmd = pOwner->GetCommand();
			if (pCmd && pCmd->iType == _COMMAND_EMOTION)
			{
				pPet->ResetActionData();
				pPet->SocialAction(pCmd->nData, pCmd->nDir);
			}
		}
	}

	if (pPet->IsDead() || pPet->IsGhost() || pPet->GetData(CPlayer::_PLAYER_LIFE) == 0)
	{
		if (g_objHero.GetLev() <= 15)
		{
			CItem* pItem = g_objHero.GetItem(pPet->GetItemID(), true);
			if (pItem)
				::PostCmd(CMD_NORMAL + 237, pItem->GetID());
		}
	}

	int nPosX = m_pInfo->usPosX, nPosY = m_pInfo->usPosY;
	pPet->SetPos(nPosX, nPosY);

}
