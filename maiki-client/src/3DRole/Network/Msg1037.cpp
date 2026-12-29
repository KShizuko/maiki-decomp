#include "AllMsg.h"
#include "Hero.h"
#include "ContactPerson.h"

CMsg1037::CMsg1037()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1037::~CMsg1037()
{

}

BOOL CMsg1037::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1037 == this->GetType();
}

void CMsg1037::Process(void* pInfo)
{
	CContactPerson* pContact = g_objHero.GetContact(m_pInfo->id);
	if (pContact)
	{
		pContact->SetFace((m_pInfo->dwLook / 10000) % 1000);
		pContact->SetLook(m_pInfo->dwLook % 1000);
		pContact->SetLevel((DWORD)m_pInfo->ucLevel);
		pContact->SetProfessional((DWORD)m_pInfo->ucProfession);
		pContact->SetPK((int)m_pInfo->sPk);
		pContact->SetSyndicateID(m_pInfo->idSyndicate);
		pContact->SetNobilityRank(m_pInfo->ucData14);
		pContact->SetData50(m_pInfo->ucData15);
		pContact->SetRank(m_pInfo->usData16);
		pContact->SetMate(m_pInfo->szName);
	}
	::PostCmd(CMD_NORMAL + 453, 0);
}
