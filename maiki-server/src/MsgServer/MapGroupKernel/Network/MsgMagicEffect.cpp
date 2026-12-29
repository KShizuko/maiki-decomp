#include "AllMsg.h"
#include "MsgMagicEffect.h"
#include "Eudemon.h"
#include "User.h"
CMsgMagicEffect::CMsgMagicEffect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMagicEffect::~CMsgMagicEffect()
{

}

BOOL CMsgMagicEffect::Create(OBJID idUser, int nType, int nLevel, OBJID idTarget, UCHAR ucDir)
{
	CHECKF(idUser != ID_NONE && idTarget != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->ucDir			= ucDir;
	m_pInfo->ucEffectNum	= 0;

	return true;
}

bool CMsgMagicEffect::Create(IRole* pAtker, int nType, int nLevel, OBJID idTarget, OBJID idRole, DWORD dwData)
{
	CHECKF(pAtker);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= pAtker->GetID();
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->ucDir			= pAtker->GetDir();
	m_pInfo->ucEffectNum	= 0;

	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idRole;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}

bool CMsgMagicEffect::CreateByDmg(IRole* pAtker, int nType, int nLevel, OBJID idTarget, OBJID idRole, DWORD dwData, DWORD dwDmgStyle)
{
	CHECKF(pAtker);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= pAtker->GetID();
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->ucDir			= pAtker->GetDir();
	m_pInfo->usDmgStyle		= (USHORT)dwDmgStyle;
	m_pInfo->ucEffectNum	= 0;

	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idRole;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}

BOOL CMsgMagicEffect::Create(OBJID idUser, int nType, int nLevel, OBJID idTarget, DWORD dwData, UCHAR ucDir)
{
	CHECKF(idUser != ID_NONE && idTarget != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->ucDir			= ucDir;
	m_pInfo->ucEffectNum	= 0;

	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idTarget;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}

BOOL CMsgMagicEffect::CreateByPos(OBJID idUser, int nType, int nLevel, int x, int y, UCHAR ucDir, OBJID idTarget , DWORD dwData )
{
	CHECKF(idUser != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->usPosX			= x;
	m_pInfo->usPosY			= y;
	m_pInfo->ucDir			= ucDir;
	m_pInfo->ucEffectNum	= 0;

	if(idTarget != ID_NONE)
	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idTarget;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}

BOOL CMsgMagicEffect::AppendRole(OBJID idRole, DWORD dwData)
{
	CHECKF(idRole != ID_NONE);
	CHECKF(m_unMsgSize + sizeof(EffectRoleStruct) < MAX_PACKETSIZE);

	m_unMsgSize		+= sizeof(EffectRoleStruct);
	m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idRole;
	m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
	m_pInfo->ucEffectNum++;

	return true;
}

bool CMsgMagicEffect::AppendRole(IRole* pRole, DWORD dwData)
{
	CHECKF(pRole);
	CHECKF(m_unMsgSize + sizeof(EffectRoleStruct) < MAX_PACKETSIZE);

	OBJID idRole = pRole->GetID();
	CEudemon* pEudemon = NULL;
	if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->IsShowAsOwner())
	{
		CUser* pUser = pEudemon->QueryOwnerUser();

		IF_OK(pUser)
			idRole = pUser->GetID();
	}

	m_unMsgSize		+= sizeof(EffectRoleStruct);
	m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idRole;
	m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
	m_pInfo->ucEffectNum++;

	return true;
}

BOOL CMsgMagicEffect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICEFFECT != this->GetType())
		return false;

	return true;
}

void CMsgMagicEffect::Process(CGameSocket* pSocket)
{
	::LogSave("invalid msg CMsgMagicEffect.");
}
