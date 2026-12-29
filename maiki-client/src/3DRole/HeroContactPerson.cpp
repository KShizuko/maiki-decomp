#include "Hero.h"
#include "ContactPerson.h"
#include "AllMsg.h"
#include "GameMsg.h"
#include "GameDataSet.h"

bool CHero::AddContact(CContactPerson* pContact)
{
	if (!pContact)
		return false;

	if (g_objHero.IsContactFull())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127335));
		return false;
	}

	m_setContact.push_back(pContact);
	::PostCmd(CMD_NORMAL + 451, 0);
	return true;
}
void CHero::ClearContactList()
{
	int nAmount = m_setContact.size();
	for(int i = 0; i < nAmount; i++)
	{
		CContactPerson* pContact = m_setContact[i];
		SAFE_DELETE(pContact);
	}
	m_setContact.erase(m_setContact.begin(), m_setContact.end());
}
int CHero::GetContactAmount()
{
	return m_setContact.size();
}
CContactPerson* CHero::GetContact(OBJID id)
{
	if (id == ID_NONE)
		return NULL;
	int nAmount = m_setContact.size();
	for(int i = 0; i < nAmount; i++)
	{
		CContactPerson* pContact = m_setContact[i];
		if (pContact && pContact->GetID() == id)
			return pContact;
	}
	return NULL;
}
CContactPerson* CHero::GetContactByIndex(int nIndex)
{
	if (nIndex < 0)
		return NULL;
	if (nIndex >= (int)m_setContact.size())
		return NULL;
	return m_setContact[nIndex];
}
CContactPerson* CHero::GetContactByName(const char* pszName)
{
	if (!pszName)
		return NULL;
	int nAmount = this->GetContactAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CContactPerson* pContact = this->GetContactByIndex(i);
		if (pContact && strcmp(pContact->GetName(), pszName) == 0)
			return pContact;
	}
	return NULL;
}
int CHero::GetContactLimit()
{
	struct { int nLevel; int nAmount; } setLimit[7] = { {0, 50}, {1, 80}, {2, 80}, {3, 80}, {4, 100}, {5, 100}, {6, 100} };
	int nIndex = (int)g_objHero.GetData6298()->GetData();
	if (nIndex <= 0)
		nIndex = 0;
	if (nIndex >= 6)
		nIndex = 6;
	return setLimit[nIndex].nAmount;
}
bool CHero::IsContactFull()
{
	return (UINT)m_setContact.size() >= (UINT)this->GetContactLimit();
}
bool CHero::ApplyContact(const char* pszName)
{
	if (g_objHero.GetContactByName(pszName))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127333));
		return false;
	}
	if (g_objHero.GetFriendByName(pszName, 0))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127334));
		return false;
	}
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61090));
		return false;
	}
	if (g_objHero.IsContactFull())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127335));
		return false;
	}

	CMsgContactPerson msg;
	if (msg.Create(1, 0, pszName))
	{
		msg.Send();
		return true;
	}
	return false;
}
bool CHero::AcceptContact(OBJID id)
{
	if (this->GetID() == id)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61177));
		return false;
	}
	if (id == ID_NONE)
		return false;

	CMsgContactPerson msg;
	if (msg.Create(2, id, ""))
		msg.Send();
	return true;
}
bool CHero::RefuseContact(OBJID id)
{
	if (id == ID_NONE)
		return false;

	CMsgContactPerson msg;
	if (msg.Create(4, id, ""))
		msg.Send();
	return true;
}
bool CHero::DelContact(OBJID id, bool bSendMsg)
{
	if (id == ID_NONE)
		return false;
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61090));
		return false;
	}

	int nAmount = m_setContact.size();
	for(int i = 0; i < nAmount; i++)
	{
		CContactPerson* pContact = m_setContact[i];
		if (pContact && pContact->GetID() == id)
		{
			if (bSendMsg)
			{
				CMsgContactPerson msg;
				if (msg.Create(6, id, pContact->GetName()))
					msg.Send();
			}

			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(127348), pContact->GetName());
			g_objGameMsg.AddMsg(szMsg);
			SAFE_DELETE(pContact);
			m_setContact.erase(m_setContact.begin() + i);
			::PostCmd(CMD_NORMAL + 451, 0);
			return true;
		}
	}
	return false;
}
void CHero::ProcessContact()
{
	const DWORD dwTimeout = 8*1000;

	if (!m_bContactQueryBusy)
		return;

	if (m_bContactQueryReturn)
	{
		CContactPerson* pContact = this->GetContact(m_idContactQuery);
		if (pContact)
		{
			if (strlen(pContact->GetSyndicateName()) != 0)
			{
				m_bContactQueryBusy = false;
				::PostCmd(CMD_NORMAL + 453, 0);
			}
		}
	}
	else if (::TimeGet() - m_dwContactBeginQuery > dwTimeout)
	{
		m_bContactQueryBusy = false;
		m_idContactQuery = ID_NONE;
		::PostCmd(CMD_NORMAL + 454, 0);
	}
}
void CHero::QueryContact(OBJID id)
{
	if (m_bEnemyQueryBusy)
		return;

	m_bContactQueryBusy = true;
	m_dwContactBeginQuery = ::TimeGet();
	m_idContactQuery = id;
	m_bContactQueryReturn = false;

	CMsgContactPerson msg;
	if (msg.Create(5, id, ""))
		msg.Send();
}
void CHero::SetContactQueryReturn()
{
	m_bContactQueryReturn = true;
}
const char* CHero::GetContactApplyName()
{
	return m_strContactApplyName.c_str();
}
void CHero::SetContactApplyName(const char* pszName)
{
	m_strContactApplyName = pszName;
}
