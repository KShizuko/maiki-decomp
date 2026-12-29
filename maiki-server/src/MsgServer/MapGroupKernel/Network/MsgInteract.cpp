#include "AllMsg.h"
#include "MsgInteract.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Magic.h"
static USHORT MkRushEndY(USHORT usEndX, USHORT usCode, DWORD dwTimeStamp);
CMsgInteract::CMsgInteract()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgInteract::~CMsgInteract()
{

}

BOOL CMsgInteract::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_INTERACT != this->GetType())
		return false;

	return true;
}

BOOL CMsgInteract::Create(USHORT unType, OBJID idSender, OBJID idTarget, USHORT unPosX, USHORT unPosY, DWORD dwData )
{
	DEBUG_CREATEMSG("Interact",idSender,unType,"",idTarget,dwData)
	CHECKF(unType && idSender);

	this->Init();
	m_pInfo->unType			= unType;
	m_pInfo->idSender		= idSender;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->unPosX			= unPosX;
	m_pInfo->unPosY			= unPosY;

	m_pInfo->dwData			= dwData;

	m_unMsgType	=_MSG_INTERACT;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

bool CMsgInteract::CreateByDmg(USHORT unType, OBJID idSender, OBJID idTarget, USHORT unPosX, USHORT unPosY, DWORD dwData, DWORD dwDmgStyle)
{
	CHECKF(unType && idSender);

	this->Init();
	m_pInfo->unType			= unType;
	m_pInfo->idSender		= idSender;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->unPosX			= unPosX;
	m_pInfo->unPosY			= unPosY;

	m_pInfo->dwData			= dwData;
	m_pInfo->dwDmgStyle		= dwDmgStyle;
	m_unMsgType	=_MSG_INTERACT;	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
#include "Eudemon.h"
#include "CombineRole.h"
#include "Analyst.h"
BOOL CMsgInteract::Create(USHORT unType, OBJID idSender, OBJID idTarget, USHORT unPosX, USHORT unPosY, USHORT usMagicType, USHORT usMagicLev)
{
	DEBUG_CREATEMSG("Interact",idSender,unType,"",idTarget,dwData)
	CHECKF(unType && idSender);

	this->Init();
	m_pInfo->unType			= unType;
	m_pInfo->idSender		= idSender;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->unPosX			= unPosX;
	m_pInfo->unPosY			= unPosY;

	m_pInfo->usMagicType	= usMagicType;
	m_pInfo->usMagicLevel	= usMagicLev;

	m_unMsgType	=_MSG_INTERACT;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgInteract::ProcessPhyAttack(IRole* pAtker, IRole* pTarget)
{
	CHECK(pAtker && pTarget);

	if (pAtker->QueryStatus(64) || pAtker->QueryStatus(150))
		return;

	CUser* pUser = NULL;
	pAtker->QueryObj(OBJ_USER, IPP_OF(pUser));

	if (pUser)
	{
		int nOldX = pUser->GetPosX();
		int nOldY = pUser->GetPosY();
		if (!pUser->SynPosition(m_pInfo->unPosX, m_pInfo->unPosY))
		{
			LOGERROR("Error position when phy attack. old[%u %u] client[%u %u]", nOldX, nOldY, m_pInfo->unPosX, m_pInfo->unPosY);
			return;
		}

		if (pUser->GetMap()->IsNewbieMap())
		{
			pUser->SendSysMsg(STR_NO_PK_VILLAGE);
			return;
		}

		if (pUser->QueryMagic()->IsInLaunch())
		{
#ifdef _DEBUGx
			pUser->SendSysMsg("DEBUG: magic in launch!");
#endif
			return;
		}
		if (pUser->QueryMagic()->IsIntone())
		{
			pUser->QueryMagic()->AbortMagic();
		}
	}

	pAtker->DetachStatus(STATUS_LURKER);
	pAtker->DetachStatus(184);
	if(pUser)
	{
		CCombineRole* pCombine = NULL;
		if (pAtker->QueryObj(0x1000000, IPP_OF(pCombine)))
		{
			int nRand = ::RandGet(pCombine->GetMemberAmount() + 1);
			if (nRand != 0)
			{
				IRole* pRole = pCombine->GetMemberByIndex(nRand - 1);
				IF_OK(pRole)
					pRole->SetAttackTarget(pTarget);
				return;
			}
		}

		pUser->ProcessOnAttack();
		pUser->SetAttackTarget(pTarget);
		pUser->ProcessAutoAttack();
		return;
	}

	CEudemon* pEudemon = NULL;
	if (pAtker->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
	{
		if (!pEudemon->IsAlive() || !pEudemon->IsPart12())
			return;
	}
	pAtker->SetAttackTarget(pTarget);
}

static bool IsUnionRecursiveGroup(int nGroupType)
{
	return nGroupType == 5;
}

void CMsgInteract::ProcessMagicAttack(IRole* pAtker, int nData)
{
	CHECK(pAtker);

	CUser* pUser = NULL;
	pAtker->QueryObj(OBJ_USER, IPP_OF(pUser));

	if (pUser)
	{
		if (pUser->GetMap()->IsNewbieMap())
			pUser->SendSysMsg(STR_NO_PK_VILLAGE);

		if (pUser->QueryMagic()->IsInLaunch())
		{
#ifdef _DEBUGx
			pUser->SendSysMsg("DEBUG: magic in launch!");
#endif
			return;
		}
		if (pUser->QueryMagic()->IsIntone())
		{
			pUser->QueryMagic()->AbortMagic();
		}

		pUser->ResetEnergyInc();
	}
	pAtker->DetachStatus(STATUS_LURKER);
	pAtker->DetachStatus(184);

	if (!this->IsNpcMsg())
	{
		if(pUser && !pUser->CheckTimeStamp(m_pInfo->dwTimeStamp))
			return ;

		bool bTestMagic = false;
		switch(m_pInfo->usData0)
		{
		case 1000:
		case 1001:
		case 1002:
		case 1030:
		case 1125:
		case 1150:
		case 1165:
		case 1160:
			m_pInfo->usData1 ^= 0x6279;
			bTestMagic	= true;
			break;

		default:
			break;
		}

		USHORT usLev  = (m_pInfo->usData1^0x3721)&0xff;
		USHORT usData = (m_pInfo->usData1^0x3721)>>8;
		if (usData != (m_pInfo->dwTimeStamp%0x100))
		{
			UserManager()->KickOutSocket(m_idSocket, "cheat!");
			return;
		}

		m_pInfo->usData1 = usLev;

#define	ENCODE_MAGICATTACK(idUser,usType,idTarget,usPosX,usPosY) {	\
				usType		= (::ExchangeShortBits((usType - 0x14BE),3) ^ (idUser) ^ 0x915D);	\
				idTarget	= ::ExchangeLongBits(((idTarget - 0x8B90B51A) ^ (idUser) ^ 0x5F2D2463),32-13); \
				usPosX		= (::ExchangeShortBits((usPosX - 0xDD12),1) ^ (idUser) ^ 0x2ED6);	\
				usPosY		= (::ExchangeShortBits((usPosY - 0x76DE),5) ^ (idUser) ^ 0xB99B);	}
#define	DECODE_MAGICATTACK(idUser,usType,idTarget,usPosX,usPosY) {	\
				usType		= 0xFFFF&(::ExchangeShortBits(((usType) ^ (idUser) ^ 0x915D),16-3) + 0x14BE);	\
				idTarget	= (::ExchangeLongBits((idTarget),13) ^ (idUser) ^ 0x5F2D2463) + 0x8B90B51A; \
				usPosX		= 0xFFFF&(::ExchangeShortBits(((usPosX) ^ (idUser) ^ 0x2ED6),16-1) + 0xDD12);	\
				usPosY		= 0xFFFF&(::ExchangeShortBits(((usPosY) ^ (idUser) ^ 0xB99B),16-5) + 0x76DE);	}
		if(!IsNpcMsg())
			DECODE_MAGICATTACK(pAtker->GetID(), m_pInfo->usMagicType, m_pInfo->idTarget, m_pInfo->unPosX, m_pInfo->unPosY)

		if (pUser)
		{
			if (bTestMagic && pUser->IsMagicAtkCheat(m_pInfo->idTarget, m_pInfo->unPosX, m_pInfo->unPosY, m_pInfo->dwTimeStamp))
			{
				::MyLogSave("gmlog/cheater", "Cheater found: %s[%d]",
							pUser->GetName(),
							pUser->GetID());

				if (1 == ::RandGet(8))
				{
					pUser->DoCheaterPunish();
					return;
				}
			}
		}

		if (!pAtker->QueryMagic())
			return;
		IMagicData* pMagicData = pAtker->QueryMagic()->FindMagic(m_pInfo->usMagicType);
		if (pMagicData)
		{
			if ((pMagicData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_RANDOM) != 0)
			{
#ifdef _DEBUG
				pUser->SendSysMsg("Passive skills cannot be triggered actively!");
#endif
				return;
			}
		}
	}

	if(pUser)
	{
		pUser->ProcessOnAttack();

		if (pUser->QueryMagic())
		{
			IMagicData* pData = pUser->QueryMagic()->FindMagic(m_pInfo->usMagicType);
			if (pData)
			{
				if (IsUnionRecursiveGroup(pData->GetInt(MAGICDATA_GROUP_TYPE)))
				{
					pUser->SetUnionMagic(true);
					if (pData->GetInt(MAGICDATA_GROUP_TYPE) == 5)
					{
						if (!CMagic::UnionMagicAttack(pUser, pData->GetInt(MAGICDATA_MAGIC1), pData->GetInt(MAGICDATA_MAGIC2), pData->GetInt(MAGICDATA_MAGIC3), pData->GetInt(MAGICDATA_MAGIC4),
								m_pInfo->idTarget, m_pInfo->unPosX, m_pInfo->unPosY, false))
							return;
					}
				}
				else
				{
					pUser->SetUnionMagic(false);
				}
			}
		}
	}

	DEBUG_TRY
	pAtker->MagicAttack(m_pInfo->usMagicType, m_pInfo->idTarget, m_pInfo->unPosX, m_pInfo->unPosY);
	DEBUG_CATCH("ProcessMgcAttack pAtker->MagicAttack")
}

void CMsgInteract::Process(void *pInfo)
{
	DEBUG_PROCESSMSG("Interact",m_pInfo->idSender,m_pInfo->unType,"",m_pInfo->idTarget,m_pInfo->dwData)

	IRole* pRole = RoleManager()->QueryRole(this, m_pInfo->idSender);
	if(!pRole)
		return;

	if (pRole->QueryStatus(STATUS_FREEZE) || pRole->QueryStatus(STATUS_FAINT)
		|| pRole->QueryStatus(125) || pRole->QueryStatus(132))
		return;
	if (pRole->QueryStatus(STATUS_LOCK) && INTERACT_MAGICATTACK != m_pInfo->unType)
		return;

	IRole* pTarget = RoleManager()->QueryRole(m_pInfo->idTarget);
	if(!pTarget && INTERACT_MAGICATTACK != m_pInfo->unType)
		return;

	CUser* pUser = NULL;
	pRole->QueryObj(OBJ_USER, IPP_OF(pUser));

	if(pUser && !pUser->IsAlive())
	{
		pUser->SendSysMsg(STR_DIE);
		return ;
	}

	if (pUser)
		pUser->SetPose(_ACTION_STANDBY);

	m_pInfo->idSender	= pRole->GetID();

	pRole->ClrAttackTarget();
	if (pUser)
		pUser->StopMine();

	DEBUG_TRY
	switch(m_pInfo->unType)
	{
	case	INTERACT_ATTACK:
	case	INTERACT_SHOOT:
		{
			DEBUG_TRY
			CAnalystTimer	timer(ANALYST_PHYATTACK);
			ProcessPhyAttack(pRole, pTarget);
			DEBUG_CATCH("MsgInteract ProcessPhyAttack crash.")
		}
		break;

	case	INTERACT_RUSHATK:
		{
			if (pUser)
			{
				LOGCHEAT("rush attack: user[%s][%u]", pUser->GetName(), pUser->GetAccountID());

				if (!pUser->SynPosition(m_pInfo->unPosX, m_pInfo->unPosY)
						|| pUser->GetDistance(m_pInfo->usData0, MkRushEndY(m_pInfo->usData0, m_pInfo->usData1, m_pInfo->dwTimeStamp)) >= 2*CELLS_PER_BLOCK)
				{
					pUser->SendSysMsg(STR_INVALID_MSG);
					UserManager()->KickOutSocket(m_idSocket, "RUSHATK too far");
					return;
				}

				if (pUser->QueryMagic()->IsInLaunch())
				{
#ifdef _DEBUGx
					pUser->SendSysMsg("DEBUG: magic in launch!");
#endif
					return;
				}
				if (pUser->QueryMagic()->IsIntone())
				{
					pUser->QueryMagic()->AbortMagic();
				}

				pUser->BroadcastRoomMsg(this, INCLUDE_SELF);

				IRole* pTarget = pUser->FindAroundRole(m_pInfo->idTarget);
				if (!pTarget)
					return;

				pUser->DetachStatus(STATUS_LURKER);
				pUser->DetachStatus(184);

				pUser->ProcessOnAttack();
				pUser->SetAttackTarget(pTarget);
				pUser->ProcessAutoAttack();
			}
		}
		break;

	case	INTERACT_MAGICATTACK:
		{
			DEBUG_TRY
			CAnalystTimer	timer(ANALYST_MGCATTACK);
			ProcessMagicAttack(pRole, 0);
			DEBUG_CATCH("MsgInteract ProcessMagicAttack crash.")
		}
		break;

	case	INTERACT_ABORTMAGIC:
		{
			if(pUser)
			{
				if(pUser->QueryMagic()->AbortMagic())
					pUser->BroadcastRoomMsg(this, INCLUDE_SELF);
			}
		}
		break;

	case	INTERACT_COURT:
		{
			if (!pUser)
				break;

			pUser->Court(m_pInfo->idTarget);
		}
		break;

	case	INTERACT_MARRY:
		{
			if (!pUser)
				break;

			pUser->Marry(m_pInfo->idTarget);
		}
		break;

	case	INTERACT_DIVORCE:
		{
			if (!pUser)
				break;
		}
		break;

	case	INTERACT_MINE:
		{
			DEBUG_TRY
			if(pUser)
			{
				if (!pUser->SynPosition(m_pInfo->unPosX, m_pInfo->unPosY))
				{
					UserManager()->KickOutSocket(m_idSocket, "CMsgInteract SynPosition");
					return;
				}

				pUser->Mine(pTarget);
			}
			DEBUG_CATCH("MSG interact mine.")
		}
		break;

	default:
		{
			LOGERROR("INVALID MSG INTERACT TYPE %d", m_pInfo->unType);
		}
	}
	DEBUG_CATCH2("switch(MSGINTERACT) [%d]", m_pInfo->unType)

	return;

#ifdef _MSGDEBUG
	::LogMsg("Process CMsgInteract, id:%u", m_pInfo->id);
#endif
}

static USHORT MkRushEndY(USHORT usEndX, USHORT usCode, DWORD dwTimeStamp)
{
	switch(usEndX)
	{
	case 1000:
	case 1001:
	case 1002:
	case 1030:
	case 1125:
	case 1150:
	case 1160:
	case 1165:
		usCode ^= 0x6279;
		break;
	default:
		break;
	}
	return (USHORT)(((usCode ^ 0x3721) - ((dwTimeStamp & 0xFF) << 8)) & 0xFFFF);
}
