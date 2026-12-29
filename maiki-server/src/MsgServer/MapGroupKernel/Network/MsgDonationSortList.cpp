#include "AllMsg.h"
#include "MsgDonationSortList.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "DonationDynaSortMgr.h"
CMsgDonationSortList::CMsgDonationSortList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgDonationSortList::~CMsgDonationSortList()
{
}
BOOL CMsgDonationSortList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_DONATIONSORTLIST != this->GetType())
		return false;

	return true;
}
bool CMsgDonationSortList::Create(int nPageNo, int nPgAmount, USHORT usPart63)
{
	this->Init();
	m_pInfo->usAction	= DONATIONSORTLIST_PAGE;
	m_pInfo->dwData		= nPageNo;
	m_pInfo->dwPgAmount	= nPgAmount;
	m_pInfo->usPart63		= usPart63;
	m_pInfo->sAmount	= 0;

	m_unMsgSize	=sizeof(MSG_Info)-sizeof(m_pInfo->setMember);
	m_unMsgType	=_MSG_DONATIONSORTLIST;
	return true;
}
bool CMsgDonationSortList::Create(const DONATION_MEMBER& infoMember)
{
	this->Init();
	m_pInfo->usAction	= DONATIONSORTLIST_MEMBER;
	memcpy(m_pInfo->dwMember, &infoMember, sizeof(DONATION_MEMBER));

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_DONATIONSORTLIST;
	return true;
}
bool CMsgDonationSortList::Append(const DONATION_MEMBER& infoMember)
{
	memcpy(m_pInfo->setMember[m_pInfo->sAmount], &infoMember, sizeof(DONATION_MEMBER));
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(DONATION_MEMBER);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
void CMsgDonationSortList::Process(void* pInfo)
{
	CUserPtr pUser = UserManager()->GetUser(this);
	CHECK(pUser);

	DEBUG_TRY
	switch(m_pInfo->usAction)
	{
	case DONATIONSORTLIST_PAGE:
		MapGroup(PID)->GetDonationSortMgr()->SendMemberList(pUser, m_pInfo->dwData);
		break;
	case DONATIONSORTLIST_MEMBER:
		{
			OBJID idUser = m_pInfo->dwData;
			if(!idUser)
				idUser = pUser->GetID();
			MapGroup(PID)->GetDonationSortMgr()->SendMember(pUser, idUser);
		}
		break;
	}
	DEBUG_CATCH("CMsgDonationSortList::Process()")
}
