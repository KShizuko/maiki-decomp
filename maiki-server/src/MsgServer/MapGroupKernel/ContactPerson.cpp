#include "windows.h"
#include "define.h"
#include "ContactPerson.h"
#include "I_mydb.h"
#include "I_MDatabase.h"
#include "User.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "UserManager.h"

extern I_MemDb*	g_pMemDb;

CContactPerson::CContactPerson() : m_pDb(NULL), m_idApply(0)
{

}

CContactPerson::~CContactPerson()
{

}

bool CContactPerson::Create(CUser* pUser, IDatabase* pDb)
{
	if(!pUser || !pDb)
		return false;

	m_pDb		= pDb;
	m_pOwner	= pUser;

	IRecordset* pRes = g_pMemDb->GetRecordset(pUser->GetID(), 25);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			OBJID	idLink	= pRes->GetInt(2);
			CONTACTINFO	info;	memset(&info, 0, sizeof(info));
			info.dwPart18		= 0;
			info.nLeaveWordTime	= 0;
			info.id				= pRes->GetInt(0);
			LPCTSTR	pszName	= pRes->GetStr(3);
			if(pszName)
				SafeCopy(info.szName, pszName, _MAX_NAMESIZE);
			m_setContact.insert(CONTACT_SET::value_type(idLink, info));
		}
	}
	return true;
}

bool CContactPerson::AddContact(OBJID idLink, LPCTSTR szName)
{
	if(!idLink || !szName || !m_pDb || !m_pOwner)
		return false;

	if(m_setContact.find(idLink) != m_setContact.end())
		return false;

	SQLBUF	szSQL;
	sprintf(szSQL, "INSERT %s SET user_id=%u,link_id=%u,link_name='%s'", _TBL_ADDRESSLIST, m_pOwner->GetID(), idLink, szName);
	m_pDb->ExecuteSQL(szSQL);

	OBJID	id = m_pDb->GetInsertId();
	if(!id)
		return false;

	CONTACTINFO	info;
	info.id				= id;
	info.dwPart18		= 0;
	info.nLeaveWordTime	= 0;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	m_setContact.insert(CONTACT_SET::value_type(idLink, info));
	return true;
}

bool CContactPerson::DelContact(OBJID idLink)
{
	if(!idLink || !m_pDb)
		return false;

	OBJID	id	= ID_NONE;
	CONTACT_SET::iterator iter = m_setContact.find(idLink);
	if(iter != m_setContact.end())
	{
		id	= iter->second.id;
		m_setContact.erase(iter);
	}

	if(id)
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "DELETE FROM %s WHERE id=%u", _TBL_ADDRESSLIST, id);
		m_pDb->ExecuteSQL(szSQL);
	}
	return true;
}
bool CContactPerson::DelContactRecord(OBJID idLink)
{
	if(!idLink || !m_pDb || !m_pOwner)
		return false;

	SQLBUF	szSQL;
	sprintf(szSQL, "DELETE FROM %s WHERE user_id=%u AND link_id=%u", _TBL_ADDRESSLIST, idLink, m_pOwner->GetID());
	m_pDb->ExecuteSQL(szSQL);
	return true;
}

bool CContactPerson::BeforeDelRole()
{
	return true;
}

BOOL CContactPerson::AppendList(int nFrom, int nTo, CMsgName* pMsg)
{
	BOOL	bRet	= true;
	int		nIndex	= 0;
	for(CONTACT_SET::iterator iter = m_setContact.begin(); iter != m_setContact.end(); iter++, nIndex++)
	{
		if(nIndex >= nFrom && nIndex < nTo)
		{
			char	szBuf[1024];
			sprintf(szBuf, "%d %s %u", UserManager()->GetUser(iter->first) != NULL, iter->second.szName, iter->first);
			bRet &= pMsg->AppendStr(szBuf);
		}
	}
	return bRet;
}

#include "MsgContactInfo.h"
bool CContactPerson::SendContactInfo(OBJID idUser)
{
	CHECKF(m_pOwner);

	if(!IsContact(idUser))
		return false;

	CUser* pUser = UserManager()->GetUser(idUser);
	if(!pUser)
		return false;

	CMsgContactInfo	msg;
	IF_OK(msg.Create(idUser, pUser->GetLookFace(), pUser->GetLev(), pUser->GetProfession(), pUser->GetPk(), pUser->GetSynID(), pUser->GetNobilityRank(), pUser->GetMemberTitle(), pUser->GetSynRankShow(), pUser->GetMate()))
	{
		m_pOwner->SendMsg(&msg);
		return true;
	}
	return false;
}
bool CContactPerson::SendList(int nStep)
{
	CHECKF(m_pOwner);

	if(nStep > 4 || nStep <= 0)
		return false;

	int nAmount = m_setContact.size();
	if(nAmount == 0)
		return false;

	CMsgName	msg;

	IF_NOT(msg.CreateHead2(NAMEACT_CONTACTPERSON_LIST, nAmount, nStep))
		return false;

	int nPart = nAmount / 4;
	if(nPart == 0)
	{
		if(nStep != 1)
			return false;
		if(!AppendList(0, nAmount, &msg))
			return false;
		m_pOwner->SendMsg(&msg);
		return true;
	}

	int nFrom	= (nStep-1) * nPart;
	int nTo		= nStep * nPart;
	if(nStep == 4)
		nTo	= nAmount;
	if(!AppendList(nFrom, nTo, &msg))
		return false;
	m_pOwner->SendMsg(&msg);
	return true;
}

int CContactPerson::GetMaxAmount()
{
	CHECKF(m_pOwner);

	switch(m_pOwner->GetVipLevel())
	{
	case 0:
		return 50;
	case 1:
	case 2:
	case 3:
		return 80;
	default:
		return 100;
	}
}

int CContactPerson::GetAmount()
{
	return m_setContact.size();
}

LPCTSTR CContactPerson::GetName(OBJID idLink)
{
	CONTACT_SET::iterator iter = m_setContact.find(idLink);
	if(iter == m_setContact.end())
		return NULL;
	return iter->second.szName;
}

bool CContactPerson::IsContact(OBJID idLink)
{
	return m_setContact.find(idLink) != m_setContact.end();
}

OBJID CContactPerson::FindByName(LPCTSTR szName)
{
	if(!szName)
		return ID_NONE;

	for(CONTACT_SET::iterator iter = m_setContact.begin(); iter != m_setContact.end(); iter++)
	{
		if(strcmp(szName, iter->second.szName) == 0)
			return iter->first;
	}
	return ID_NONE;
}

bool CContactPerson::IsLeaveWordEnable(OBJID idLink)
{
	CONTACT_SET::iterator iter = m_setContact.find(idLink);
	if(iter == m_setContact.end())
		return false;

	if(clock()/1000 < iter->second.nLeaveWordTime + 60)
		return false;

	iter->second.nLeaveWordTime	= clock()/1000;
	return true;
}

void CContactPerson::BroadcastOnline(bool bOnline)
{
	CHECK(m_pOwner);

	for(CONTACT_SET::iterator iter = m_setContact.begin(); iter != m_setContact.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(iter->first);

		if(pUser)
		{
			char	szBuf[1024];
			sprintf(szBuf, "%u %d", m_pOwner->GetID(), bOnline);

			CMsgName	msg;
			IF_OK(msg.Create(NAMEACT_CONTACTPERSON_ONLINEORNOT, szBuf))
				pUser->SendMsg(&msg);
		}
	}
}
