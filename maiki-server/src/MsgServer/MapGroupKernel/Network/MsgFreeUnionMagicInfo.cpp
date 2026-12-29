#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Magic.h"
#include "FreeUnionMagic.h"
#include "MsgFreeUnionMagicInfo.h"

char	szFreeUnionMagicTable[]	= "cq_resultantmagic";

static void DecodeFreeUnionMagic(DWORD dwKey, OBJID* pId, OBJID* pTarget, USHORT* pX, USHORT* pY)
{
	*pId		= (((*pId) << 21) | ((*pId) >> 11)) ^ dwKey ^ 0x92738439;
	*pId		-= 0x65876EDD;
	*pTarget	= (((*pTarget) << 19) | ((*pTarget) >> 13)) ^ dwKey ^ 0x5F2D2463;
	*pTarget	-= 0x746F4AE6;
	DWORD dwX	= ((*pX) ^ dwKey ^ 0x2ED6) & 0xFFFF;
	*pX			= (USHORT)(((dwX >> 15) | (dwX << 1)) - 0x22EE);
	DWORD dwY	= ((*pY) ^ dwKey ^ 0xB99B) & 0xFFFF;
	*pY			= (USHORT)(((dwY >> 11) | (dwY << 5)) + 0x76DE);
}

CMsgFreeUnionMagicInfo::CMsgFreeUnionMagicInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgFreeUnionMagicInfo::~CMsgFreeUnionMagicInfo()
{
}

BOOL CMsgFreeUnionMagicInfo::Create(OBJID id, USHORT usAction, OBJID idUser, DWORD dwMagic1, DWORD dwMagic2, DWORD dwMagic3, DWORD dwMagic4)
{
	this->Init();
	CHECKF(m_pInfo);
	m_unMsgType	=_MSG_FREEUNIONMAGICINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	m_pInfo->id				= id;
	m_pInfo->idUser			= idUser;
	m_pInfo->usAction		= usAction;
	m_pInfo->setMagic[0]	= dwMagic1;
	m_pInfo->setMagic[1]	= dwMagic2;
	m_pInfo->setMagic[2]	= dwMagic3;
	m_pInfo->setMagic[3]	= dwMagic4;
	return true;
}
BOOL CMsgFreeUnionMagicInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_FREEUNIONMAGICINFO != this->GetType())
		return false;
	return true;
}

void CMsgFreeUnionMagicInfo::Process(void* pInfo)
{
	DEBUG_TRY
	IF_NOT(m_pInfo)
		return;
	CUserPtr pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;
	CFreeUnionMagicSet* pFreeUnionMagicSet = pUser->QueryFreeUnionMagicSet();
	IF_NOT(pFreeUnionMagicSet)
		return;
	IDatabase* pDb = Database();
	IF_NOT(pDb)
		return;

	switch(m_pInfo->usAction)
	{
	case FREEUNIONMAGIC_QUERY:
		pUser->SendFreeUnionMagicInfo();
		break;
	case FREEUNIONMAGIC_ADD:
		{
			if(pFreeUnionMagicSet->GetObj(m_pInfo->id))
			{
				LOGWARNING("Player[%s] sent the new free union skill[%d] twice.", pUser->GetName(), m_pInfo->id);
				return;
			}

			CFreeUnionMagic* pFreeUnionMagic = CFreeUnionMagic::CreateNew();
			IF_NOT(pFreeUnionMagic && pFreeUnionMagic->Create(Database(),ID_NONE))
				return;
			IF_NOT(pFreeUnionMagicSet->GetAmount() <= 10)
				return;
		}
		break;
	case FREEUNIONMAGIC_MODIFY:
		{
			CFreeUnionMagic* pFreeUnionMagic = pFreeUnionMagicSet->GetObj(m_pInfo->id);
			IF_NOT(pFreeUnionMagic)
				return;
			pFreeUnionMagic->SetInt(FREEUNIONMAGICDATA_OWNERID, pUser->GetID());
			pFreeUnionMagic->SetInt(FREEUNIONMAGICDATA_MAGIC1, m_pInfo->setMagic[0]);
			pFreeUnionMagic->SetInt(FREEUNIONMAGICDATA_MAGIC2, m_pInfo->setMagic[1]);
			pFreeUnionMagic->SetInt(FREEUNIONMAGICDATA_MAGIC3, m_pInfo->setMagic[2]);
			pFreeUnionMagic->SetInt(FREEUNIONMAGICDATA_MAGIC4, m_pInfo->setMagic[3]);
		}
		break;
	case FREEUNIONMAGIC_DEL:
		{
			CFreeUnionMagic* pFreeUnionMagic = pFreeUnionMagicSet->GetObj(m_pInfo->id);
			IF_NOT(pFreeUnionMagic)
				return;

			pFreeUnionMagic->DeleteRecord();
			pFreeUnionMagicSet->DelObj(m_pInfo->id);
		}
		break;
	case FREEUNIONMAGIC_SAVEALL:
		{
			for(CFreeUnionMagicSet::Iterator pFreeUnionMagic = pFreeUnionMagicSet->NewEnum(); pFreeUnionMagic.Next(); )
				pFreeUnionMagic->Update();
		}
		break;
	case FREEUNIONMAGIC_ATTACK:
		{
			if (pUser->GetMap()->IsNewbieMap())
				pUser->SendSysMsg(STR_NO_PK_VILLAGE);

			if (pUser->QueryMagic()->IsInLaunch())
				return;
			if (pUser->QueryMagic()->IsIntone())
				pUser->QueryMagic()->AbortMagic();

			pUser->ResetEnergyInc();
			pUser->QueryStatusSet()->DelObj(STATUS_LURKER);

			if(!pUser->CheckTimeStamp(m_pInfo->dwTimeStamp))
				return;

			DecodeFreeUnionMagic(pUser->GetID(), &m_pInfo->id, &m_pInfo->idTarget, &m_pInfo->usPosX, &m_pInfo->usPosY);
			if (((m_pInfo->usCheck ^ 0x3700) >> 8) != (m_pInfo->dwTimeStamp & 0xFF))
			{
				UserManager()->KickOutSocket(m_idSocket, "cheat!");
				return;
			}

			CFreeUnionMagic* pFreeUnionMagic = pFreeUnionMagicSet->GetObj(m_pInfo->id);
			IF_NOT(pFreeUnionMagic)
				return;

			pUser->SetUnionMagic(true);
			CMagic::UnionMagicAttack(pUser, pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC1), pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC2),
					pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC3), pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC4),
					m_pInfo->idTarget, m_pInfo->usPosX, m_pInfo->usPosY, true);
		}
		break;
	default:
		LOGERROR("INVALID MSG FREEUNIONMAGIC TYPE %d", m_pInfo->usAction);
		break;
	}
	DEBUG_CATCH2("switch(MSGFREEUNIONMAGIC) [%d]", m_pInfo->usAction)
}
