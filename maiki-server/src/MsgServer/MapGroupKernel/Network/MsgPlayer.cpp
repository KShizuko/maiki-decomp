#include "AllMsg.h"
#include "mapgroup.h"
#include "MsgPlayer.h"
#include "User.h"
#include "AiNpc.h"
#include "Npc.h"
#include "RoleManager.h"
#include "UserManager.h"
#include "Syndicate.h"
#include "FamilyAttr.h"
#include "Business.h"

const int	STATUARY_LIFE_SCALE					= 100;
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

BOOL CMsgPlayer::Create(IRole* pRole, BYTE ucData )
{
	DEBUG_CREATEMSG("CMsgPlayer",pRole->GetID(),pRole->IsUser(),"",pRole->GetPosX(),pRole->GetPosY())
	if (!pRole)
		return false;

	this->Init();

	m_pInfo->ucData		= ucData;
	m_pInfo->id			= pRole->GetID();
	pRole->GetEffect(m_pInfo->dwStatus);
	m_pInfo->dwLookFace	= pRole->GetLookFace();
	m_pInfo->usHair		= (USHORT)pRole->GetHair();

	m_pInfo->cLength	= pRole->GetLength();
	m_pInfo->cFat		= pRole->GetFat();

	m_pInfo->dwArmorType	= pRole->GetArmorTypeID();
	m_pInfo->dwWeaponRType	= pRole->GetWeaponRTypeID();

	CMonster* pMonster = NULL;
	ASSERT(!(pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->IsEudemon() && pMonster->QueryOwnerUser()));
	m_pInfo->dwSynID_Rank	= pRole->GetSynID();
	m_pInfo->usSynRank		= (USHORT)pRole->GetSynRankShow();

	CUser* pUser = NULL;
	if (pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		m_pInfo->dwMantleType		= pUser->GetMantleTypeID();

		m_pInfo->ucActionSpeed		= (UCHAR)pUser->GetSpeed();
		m_pInfo->ucTutorLevel		= pUser->GetTutorLevel();
		m_pInfo->ucMercenaryRank	= pUser->GetMercenaryRank();
		m_pInfo->ucNobilityRank		= pUser->GetNobilityRank();
		m_pInfo->ucTeamStatus		= pUser->GetTeamStatus();
		m_pInfo->ucTeamMemberAmount	= pUser->GetTeamMemberAmount();
		m_pInfo->ucLevel			= pUser->GetLev();
		m_pInfo->ucProfession		= pUser->GetProfession();
		m_pInfo->dwBusinessType		= pUser->QueryBusiness()->GetType();
		m_pInfo->ucFlowerRank[0]	= pUser->GetFlowerRank(0);
		m_pInfo->ucFlowerRank[1]	= pUser->GetFlowerRank2(0);
		m_pInfo->ucFlowerRank[2]	= pUser->GetFlowerRank(1);
		m_pInfo->ucFlowerRank[3]	= pUser->GetFlowerRank2(1);
		CFamilyAttr* pFamilyAttr = pUser->QueryFamilyAttr();
		m_pInfo->idFamily			= pFamilyAttr ? pFamilyAttr->GetInt(FAMILYATTRDATA_family_id) : 0;
		m_pInfo->usFamilyRank		= pFamilyAttr ? pFamilyAttr->GetInt(FAMILYATTRDATA_rank) : 0;
		m_pInfo->usCoach			= pUser->GetCoach() / 100;
		m_pInfo->ucWingLev			= pUser->GetWingLev();
		CSyndicate* pSyn = pUser->GetSyndicate();
		if (pSyn)
		{
			bool bOccupier = pUser->IsSynWarMapOwner();
			m_pInfo->ucSynMemberTitle	= pSyn->GetInt(SYNDATA_MEMBERTITLE);
			m_pInfo->usSynMapOccupier	= bOccupier;
		}
		if (pUser->IsMounted())
			m_pInfo->dwMountType	= pUser->GetMountShow();
	}
	else
	{
		m_pInfo->dwSynID_Rank	= pRole->GetMaxLife(1);
		m_pInfo->dwMantleType	= pRole->GetLife();

		if (pMonster)
			m_pInfo->idMonsterType	= pMonster->GetType();
	}

	m_pInfo->usPosX		= pRole->GetPosX();
	m_pInfo->usPosY		= pRole->GetPosY();
	m_pInfo->ucDir		= pRole->GetDir();
	m_pInfo->ucPose		= pRole->GetPose();

	if (IsSceneID(pRole->GetID()))
	{
		CNpc* pNpc;
		IF_OK(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		{
			if(pNpc->GetType()==_STATUARY_NPC)
			{
				m_pInfo->usStatuaryLife	 = pRole->GetLife() / STATUARY_LIFE_SCALE;
				m_pInfo->usStatuaryFrame = pNpc->GetInt(STATUARYDATA_FRAME);
			}
			else
			{
				m_pInfo->dwMantleType	= pRole->GetLife();
				m_pInfo->dwMountType	= pNpc->GetInt(NPCDATA_MAXLIFE);
			}
		}
	}
	else if (IsNpcID(pRole->GetID()))
	{
		m_pInfo->dwMantleType	= pRole->GetLife();
		m_pInfo->dwMountType	= pRole->GetLev();
	}

	BOOL bSucMake	=true;
	bSucMake	&=m_StrPacker.AddString((char*)pRole->GetName());

	m_unMsgType	=_MSG_PLAYER;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

void CMsgPlayer::Process(void *pInfo)
{
	return;
	CUser* pUser = g_UserManager.GetUser(this);
	pUser->BroadcastRoomMsg(this, EXCLUDE_SELF);

#ifdef _MSGDEBUG
	::LogMsg("Process CMsgPlayer, id:%u", m_pInfo->id);
#endif

	char szName[_MAX_NAMESIZE]		="";
	char szMate[_MAX_NAMESIZE]		="";
	char szSyndicate[_MAX_NAMESIZE]	="";
	char szTitle[_MAX_NAMESIZE]		="";

	m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
	m_StrPacker.GetString(1, szMate, _MAX_NAMESIZE);
	m_StrPacker.GetString(2, szSyndicate, _MAX_NAMESIZE);
	m_StrPacker.GetString(3, szTitle, _MAX_NAMESIZE);
}
