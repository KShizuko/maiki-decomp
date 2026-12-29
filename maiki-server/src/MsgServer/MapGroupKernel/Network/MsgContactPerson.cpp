#include "AllMsg.h"
#include "MsgContactPerson.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "ContactPerson.h"
#include "LeaveWord.h"
CMsgContactPerson::CMsgContactPerson()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgContactPerson::~CMsgContactPerson()
{
}
BOOL CMsgContactPerson::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_CONTACTPERSON != this->GetType())
		return false;
	return true;
}
bool CMsgContactPerson::Create(USHORT usType, OBJID id, LPCTSTR szName)
{
	CHECKF(usType > MSGCONTACTPERSON_NONE);

	this->Init();
	m_pInfo->usType	= usType;
	m_pInfo->id		= id;
	if(szName)
		m_StrPacker.AddString(szName);
	m_unMsgType	=_MSG_CONTACTPERSON;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
void CMsgContactPerson::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	switch(m_pInfo->usType)
	{
	case MSGCONTACTPERSON_APPLY:
		{
			char szName[_MAX_NAMESIZE] = "";
			if(m_StrPacker.GetStrAmount() > 0)
				m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);

			if(!pUser->IsAlive())
				return;

			CUser* pTarget = UserManager()->GetUser(szName);
			if(!pTarget)
			{
				pUser->SendSysMsg("Unable to find the player to add. Request failed.");
				return;
			}
			if(!pTarget->IsAlive())
				pUser->SendSysMsg("The target is dead. Unable to add.");
			if(pUser->GetFriend(pTarget->GetID()))
			{
				pUser->SendSysMsg("The target is already your friend.");
				return;
			}
			CContactPerson* pContact = pUser->QueryContactPerson();
			if(!pContact)
				return;
			if(pContact->IsContact(pTarget->GetID()))
			{
				pUser->SendSysMsg("The target is already your contact.");
				return;
			}
			if(pContact->GetAmount() >= pContact->GetMaxAmount())
			{
				pUser->SendSysMsg("Sorry, your contact list is full.");
				return;
			}
			CContactPerson* pTargetContact = pTarget->QueryContactPerson();
			if(!pTargetContact)
				return;
			if(pTargetContact->GetAmount() >= pTargetContact->GetMaxAmount())
			{
				pUser->SendSysMsg("The target's contact list is full. Request failed.");
				return;
			}
			if(pContact->GetApplyID() == pTarget->GetID())
			{
				pContact->AddContact(pTarget->GetID(), pTarget->GetName());
				pTargetContact->AddContact(pUser->GetID(), pUser->GetName());
				IF_OK(this->Create(MSGCONTACTPERSON_ADDSUCC, pTarget->GetID(), pTarget->GetName()))
					pUser->SendMsg(this);
				IF_OK(this->Create(MSGCONTACTPERSON_ADDSUCC, pUser->GetID(), pUser->GetName()))
					pTarget->SendMsg(this);
				pContact->SetApplyID(ID_NONE);
				pTargetContact->SetApplyID(ID_NONE);
				return;
			}
			pTargetContact->SetApplyID(pUser->GetID());
			IF_OK(this->Create(MSGCONTACTPERSON_APPLY, pUser->GetID(), pUser->GetName()))
				pTarget->SendMsg(this);
			pUser->SendSysMsg("You asked %s to become your contact. Waiting for confirmation.", pTarget->GetName());
		}
		break;
	case MSGCONTACTPERSON_AGREE:
		{
			if(!pUser->IsAlive())
				return;
			CContactPerson* pContact = pUser->QueryContactPerson();
			if(!pContact)
				return;
			OBJID idApply = pContact->GetApplyID();
			if(idApply == ID_NONE)
				return;
			if(pUser->GetFriend(idApply))
			{
				pUser->SendSysMsg("The target is already your friend.");
				return;
			}
			if(pContact->IsContact(idApply))
			{
				pUser->SendSysMsg("The target is already your contact.");
				return;
			}
			if(pContact->GetAmount() >= pContact->GetMaxAmount())
			{
				pUser->SendSysMsg("Sorry, your contact list is full.");
				return;
			}
			CUser* pTarget = UserManager()->GetUser(idApply);
			if(!pTarget)
			{
				pUser->SendSysMsg("Unable to find the player to add. Request failed.");
				return;
			}
			if(!pTarget->IsAlive())
			{
				pUser->SendSysMsg("The target is dead. Unable to add.");
				return;
			}
			CContactPerson* pTargetContact = pTarget->QueryContactPerson();
			if(!pTargetContact)
				return;
			pContact->AddContact(pTarget->GetID(), pTarget->GetName());
			pTargetContact->AddContact(pUser->GetID(), pUser->GetName());
			IF_OK(this->Create(MSGCONTACTPERSON_ADDSUCC, pTarget->GetID(), pTarget->GetName()))
				pUser->SendMsg(this);
			IF_OK(this->Create(MSGCONTACTPERSON_ADDSUCC, pUser->GetID(), pUser->GetName()))
				pTarget->SendMsg(this);
			pContact->SetApplyID(ID_NONE);
			pTargetContact->SetApplyID(ID_NONE);
		}
		break;
	case MSGCONTACTPERSON_REFUSE:
		{
			CContactPerson* pContact = pUser->QueryContactPerson();
			if(!pContact)
				return;
			OBJID idApply = pContact->GetApplyID();
			pContact->SetApplyID(ID_NONE);
			CUser* pTarget = UserManager()->GetUser(idApply);
			if(pTarget)
				pTarget->SendSysMsg("%s refused your request to add him/her as a contact.", pUser->GetName());
		}
		break;
	case MSGCONTACTPERSON_QUERYINFO:
		{
			CContactPerson* pContact = pUser->QueryContactPerson();
			if(!pContact)
				return;
			pContact->SendContactInfo(m_pInfo->id);
		}
		break;
	case MSGCONTACTPERSON_DEL:
		{
			if(!pUser->IsAlive())
				return;
			CContactPerson* pContact = pUser->QueryContactPerson();
			if(!pContact)
				return;
			OBJID idTarget = m_pInfo->id;
			if(!pContact->IsContact(idTarget))
			{
				pUser->SendSysMsg("This player is not your contact.");
				return;
			}
			char szName[_MAX_NAMESIZE];
			sprintf(szName, "%s", pContact->GetName(idTarget));
			char szWords[512];
			sprintf(szWords, "Your contact %s has removed you from his/her contact list.", pUser->GetName());
			CUser* pTarget = UserManager()->GetUser(idTarget);
			if(pContact->DelContact(idTarget))
			{
				IF_OK(this->Create(MSGCONTACTPERSON_DEL, idTarget, NULL))
					pUser->SendMsg(this);
				if(pTarget)
					pTarget->SendSysMsg("Your contact %s has removed you from his/her contact list.", pUser->GetName());
			}
			if(pTarget)
			{
				CContactPerson* pTargetContact = pTarget->QueryContactPerson();
				if(!pTargetContact)
					return;
				pTargetContact->DelContact(pUser->GetID());
				IF_OK(this->Create(MSGCONTACTPERSON_DEL, pUser->GetID(), NULL))
					pTarget->SendMsg(this);
			}
			else
			{
				pContact->DelContactRecord(idTarget);
				CLeaveWord* pLeaveWord = MapGroup(m_idProcess)->GetLeaveWord();
				if(pLeaveWord)
					pLeaveWord->InsertWords(pUser->GetName(), szName, szWords, pUser->GetLookFace());
			}
		}
		break;
	}
}
