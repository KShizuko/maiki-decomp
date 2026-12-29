#include	"MsgPetInfo.h"
#include	"Pet.h"
#include	"GamePlayerSet.h"
#include	"Hero.h"
#include	"GameMsg.h"
#include	"GameDataSet.h"

CMsgPetInfo::CMsgPetInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

}

CMsgPetInfo::~CMsgPetInfo()
{

}

BOOL CMsgPetInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_PETINFO != this->GetType())
		return false;

	return true;
}
void CMsgPetInfo::Process(void* pInfo)
{
	CPet* pPet = (CPet*)g_objPlayerSet.GetPlayer(m_pInfo->id);
	CMyPos posPet;
	posPet.x = m_pInfo->usPosX;
	posPet.y = m_pInfo->usPosY;
	if(pPet)
	{
		pPet->SetAIType(m_pInfo->nAIType);
		pPet->ResetActionData();
	}
	else
	{
		pPet = CPet::CreateNewPet(m_pInfo->id, m_pInfo->nAIType, m_pInfo->idItem);
		if(!pPet)
			return;
		pPet->Create(m_pInfo->dwLookFace, _ROLE_VIEW_ROLE);
		pPet->SetPos(posPet);
		g_objPlayerSet.AddPlayer((CPlayer*)pPet);
		g_objHero.AddPet(m_pInfo->id);
	}
	pPet->SetLook((USHORT)m_pInfo->dwLookFace);
	pPet->SetRoleType(_ROLE_CALL_PET);
	pPet->SetPos(posPet);

	CItem* pItem = g_objHero.GetItem(m_pInfo->idItem, true);
	if(!pItem)
		return;
	pPet->SetLife(pItem->GetWarGhostExp());
	pPet->SetMaxLife(pItem->GetOriginalAmountLimit());
	char szMsg[256] = "";
	sprintf(szMsg, GameDataSetQuery()->GetStr(100174), pItem->GetMonsterName());
	g_objGameMsg.AddMsg(szMsg);
	::PostCmd(CMD_NORMAL + 316);
}
