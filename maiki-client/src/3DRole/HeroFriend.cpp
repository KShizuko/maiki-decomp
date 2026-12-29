#include "hero.h"
#include "GameMsg.h"
#include "allmsg.h"
#include "GamePlayerset.h"
#include "GameDataSet.h"

void CHero::QueryFriendReturn(int nType)
{
	if (nType == 1)
		m_bFriendQueryReturn1 = true;
	else
		m_bFriendQueryReturn = true;
}
OBJID CHero::GetCurrentQueryFriendID(int nType)
{
	if (nType == 1)
		return m_idFriendQuery1;
	return m_idFriendQuery;
}
const char* CHero::GetNameFriendLastApply(int nType)
{
	if (nType == 1)
		return m_szNameFriendLastApply1.c_str();
	return m_szNameFriendLastApply.c_str();
}
void CHero::SetNameFriendLastApply(char* pszName, int nType)
{
	if(pszName && strlen(pszName) < _MAX_NAMESIZE)
	{
		if (nType == 1)
			m_szNameFriendLastApply1 = pszName;
		else
			m_szNameFriendLastApply = pszName;
	}
}

BOOL CHero::AddFriend(CFriend* pFriend, int nType)
{
	if(!pFriend)
	{
		return false;
	}
	DWORD dwFlag = 0;
	if (nType == 1)
	{
		if (!this->GetFriend(pFriend->GetID(), 1))
			m_setFriend1.push_back(pFriend);
		::PostCmd(CMD_FLASHFRIENDLIST);
		dwFlag = 2;
	}
	else
	{
		m_setFriend.push_back(pFriend);
		::PostCmd(CMD_FLASHFRIENDLIST);
		::PostCmd(CMD_NORMAL + 639);
		dwFlag = 1;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pFriend->GetID(), false);
	if (pPlayer)
		pPlayer->AddDataDC(dwFlag);
	return true;
}

BOOL CHero::DelFriend(OBJID id, int nType)
{
	if(id == ID_NONE)
		return false;

	DWORD dwFlag = 0;
	if (nType == 1)
	{
		int nAmount = m_setFriend1.size();
		int i;
		for(i = 0; i < nAmount; i++)
		{
			CFriend* pFriend = m_setFriend1[i];
			if(pFriend && pFriend->GetID() == id)
				break;
		}
		if (i >= nAmount)
			return false;
		CFriend* pFriend = m_setFriend1[i];
		SAFE_DELETE(pFriend);
		m_setFriend1.erase(m_setFriend1.begin()+i);
		::PostCmd(CMD_FLASHFRIENDLIST);
		dwFlag = 2;
	}
	else
	{
		int nAmount = m_setFriend.size();
		int i;
		for(i = 0; i < nAmount; i++)
		{
			CFriend* pFriend = m_setFriend[i];
			if(pFriend && pFriend->GetID() == id)
				break;
		}
		if (i >= nAmount)
			return false;
		CFriend* pFriend = m_setFriend[i];
		SAFE_DELETE(pFriend);
		m_setFriend.erase(m_setFriend.begin()+i);
		::PostCmd(CMD_FLASHFRIENDLIST);
		::PostCmd(CMD_NORMAL + 639);
		dwFlag = 1;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(id, false);
	if (pPlayer)
		pPlayer->DelDataDC(dwFlag);
	return true;
}

BOOL CHero::MakeFriend(OBJID id, int nType)
{
	if(id == this->GetID())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61177));
		return false;
	}

	int nRealFrinedAmount = 0;
	int nAmount = this->GetFriendAmount(nType);
	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = this->GetFriendByIndex(i, nType);
		if((pFriend) && (pFriend->GetID()!=ID_NONE))
		{
			nRealFrinedAmount++;
		}
	}

	struct { int nLevel; int nAmount; } setLimit[6] = { {0, 50}, {1, 60}, {2, 70}, {3, 80}, {4, 90}, {5, 100} };
	int nIndex = (int)this->GetData6298()->GetData();
	if (nIndex <= 0)
		nIndex = 0;
	if (nIndex >= 5)
		nIndex = 5;

	if(nRealFrinedAmount >= setLimit[nIndex].nAmount)
	{
		char szTemp[256] = {0};
		if (nIndex < 5)
			sprintf(szTemp, GameDataSetQuery()->GetStr(160725), nIndex + 1, setLimit[nIndex + 1].nAmount);
		else
			strcpy(szTemp, GameDataSetQuery()->GetStr(160726));
		g_objGameMsg.AddMsg(szTemp);
		return false;
	}

	CFriend* pFriend = this->GetFriend(id, nType);
	if(pFriend)
	{
		char szTemp[256] = {0};
		OBJID idIsFriend = (nType == 1) ? 129909 : 100042;
		if (nType == 1 && pFriend->GetData08())
			idIsFriend = 129910;
		sprintf(szTemp, GameDataSetQuery()->GetStr(idIsFriend), pFriend->GetName());
		g_objGameMsg.AddMsg(szTemp);
		return false;
	}
	if (id == ID_NONE)
		return false;
	if (nType)
	{
		CMsg2059 msg;
		msg.Create(1, id);
		msg.Send();
	}
	else
	{
		CMsgFriend msg;
		if (msg.Create( _FRIEND_APPLY, id, false, ""))
			msg.Send();
	}

	return true;
}

void CHero::QueryFriendList()
{
	CMsg2059 msg;
	msg.Create(5, ID_NONE);
	msg.Send();
}

BOOL CHero::AcceptFriend(OBJID id, int nType)
{
	if(id == this->GetID())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61177));
		return false;
	}

	int nRealFrinedAmount = 0;
	int nAmount = this->GetFriendAmount(nType);
	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = this->GetFriendByIndex(i, nType);
		if((pFriend) && (pFriend->GetID()!=ID_NONE))
		{
			nRealFrinedAmount++;
		}
	}

	struct { int nLevel; int nAmount; } setLimit[6] = { {0, 50}, {1, 60}, {2, 70}, {3, 80}, {4, 90}, {5, 100} };
	int nIndex = (int)this->GetData6298()->GetData();
	if (nIndex <= 0)
		nIndex = 0;
	if (nIndex >= 5)
		nIndex = 5;

	if(nRealFrinedAmount >= setLimit[nIndex].nAmount)
	{
		char szTemp[256] = {0};
		if (nIndex < 5)
			sprintf(szTemp, GameDataSetQuery()->GetStr(160725), nIndex + 1, setLimit[nIndex + 1].nAmount);
		else
			strcpy(szTemp, GameDataSetQuery()->GetStr(160726));
		g_objGameMsg.AddMsg(szTemp);
		return false;
	}

	CFriend* pFriend = this->GetFriend(id, nType);
	if(pFriend)
	{
		char szTemp[256] = {0};
		OBJID idIsFriend = 100042;
		sprintf(szTemp, GameDataSetQuery()->GetStr(idIsFriend), pFriend->GetName());
		g_objGameMsg.AddMsg(szTemp);
		return false;
	}

	if (nType)
	{
		CMsg2059 msg;
		msg.Create(2, id);
		msg.Send();
	}
	else
	{
		CMsgFriend msg;
		MYASSERT (msg.Create( _FRIEND_ACCEPT, id, false, ""));
		msg.Send();
	}
	return true;
}

BOOL CHero::BreakOffFriend(OBJID id, int nType)
{
	if(id == ID_NONE)
		return false;

	CFriend* pFriend = this->GetFriend(id, nType);
	if(!pFriend)
	{
		OBJID idIsNotFriend = 100043;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idIsNotFriend));
		return false;
	}
	if (nType)
	{
		CMsg2059 msg;
		msg.Create(4, id);
		msg.Send();
	}
	else
	{
		CMsgFriend msg;
		MYASSERT (msg.Create( _FRIEND_BREAK, id, false, pFriend->GetName()));
		msg.Send();
	}

	return true;
}

int  CHero::GetFriendAmount(int nType)
{
	if (nType == 1)
		return m_setFriend1.size();
	return m_setFriend.size();
}

CFriend* CHero::GetFriend(OBJID id, int nType)
{
	if(id == ID_NONE)
		return NULL;

	if (nType == 1)
	{
		static CFriend s_objFriendGM;
		if (strstr(this->GetName(), "[GM]"))
		{
			s_objFriendGM.SetID(this->GetID());
			s_objFriendGM.SetName(const_cast<char*>(this->GetName()));
			return &s_objFriendGM;
		}
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(id, false);
		if (pPlayer && strstr(pPlayer->GetName(), "[GM]"))
		{
			s_objFriendGM.SetID(id);
			s_objFriendGM.SetName(const_cast<char*>(pPlayer->GetName()));
			return &s_objFriendGM;
		}
		int nAmount = m_setFriend1.size();
		for(int i = 0; i < nAmount; i++)
		{
			CFriend* pFriend = m_setFriend1[i];
			if(pFriend && pFriend->GetID() == id)
			{
				return pFriend;
			}
		}
		return NULL;
	}

	int nAmount = m_setFriend.size();
	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend && pFriend->GetID() == id)
		{
			return pFriend;
		}
	}
	return NULL;
}

CFriend* CHero::GetFriendByIndex(int nIndex, int nType)
{
	if(nIndex < 0)
		return NULL;
	if (nType == 1)
	{
		int nAmount = m_setFriend1.size();
		if(nIndex >= nAmount)
			return NULL;
		return m_setFriend1[nIndex];
	}
	int nAmount = m_setFriend.size();
	if(nIndex >= nAmount)
		return NULL;
	return m_setFriend[nIndex];
}

void CHero::ClearFriendList(int nType)
{
	int nAmount = m_setFriend.size();
	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = m_setFriend[i];
		SAFE_DELETE(pFriend);
	}
	m_setFriend.clear();
	int nAmount1 = m_setFriend1.size();
	for(int j = 0; j < nAmount1; j++)
	{
		CFriend* pFriend = m_setFriend1[j];
		SAFE_DELETE(pFriend);
	}
	m_setFriend1.clear();
}

CFriend* CHero::GetFriendByName(const char* pszName, int nType)
{
	if (!pszName)
		return NULL;

	int nAmount = this->GetFriendAmount(nType);
	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = this->GetFriendByIndex(i, nType);
		if((pFriend)&&(strcmp(pFriend->GetName(), pszName)== 0 ))
			return pFriend;
	}
	return NULL;
}

void CHero::Court(CPlayer* pTarget)
{
	if (!pTarget)
		return;

	CMyPos posHero;
	this->GetPos(posHero);

	CMsgInteract msg;
	MYASSERT (msg.Create(INTERACT_COURT, this->GetID(), pTarget->GetID(), posHero.x, posHero.y));

	msg.Send();
}

void CHero::Marriage(CPlayer* pTarget)
{
	if (!pTarget)
		return;

	CMyPos posHero;
	this->GetPos(posHero);

	CMsgInteract msg;
	MYASSERT (msg.Create(INTERACT_MARRY, this->GetID(), pTarget->GetID(), posHero.x, posHero.y));

	msg.Send();
}

void CHero::Divorce(CPlayer* pTarget)
{
	if (!pTarget)
		return;

	CMyPos posHero;
	this->GetPos(posHero);

	CMsgInteract msg;
	MYASSERT (msg.Create(INTERACT_DIVORCE, this->GetID(), pTarget->GetID(), posHero.x, posHero.y));

	msg.Send();
}
void CHero::QueryFriend	(OBJID id, int nType)
{
	if (nType == 1)
	{
		if (m_bFriendQueryBusy1)
			return;
		m_bFriendQueryBusy1 = true;
		m_dwFriendBeginQuery1 = ::TimeGet();
		m_idFriendQuery1 = id;
		m_bFriendQueryReturn1 = false;
		CMsg2059 msg;
		msg.Create(6, id);
		msg.Send();
		return;
	}

	if (m_bFriendQueryBusy)
		return;

	m_bFriendQueryBusy = true;
	m_dwFriendBeginQuery = ::TimeGet();
	m_idFriendQuery = id;
	m_bFriendQueryReturn = false;

	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionQueryFriendInfo, id))
		msg.Send();
}

void CHero::ResetFriendInfo()
{
	m_bFriendQueryBusy = false;
	m_idFriendQuery = ID_NONE;
	m_bFriendQueryReturn = false;
	m_idFriendLastApply = ID_NONE;
	m_szFriendLastApplyInfo = "";
	m_szFriendLastAcceptInfo = "";
	m_szNameFriendLastApply = "";
	m_bFriendQueryBusy1 = false;
	m_idFriendQuery1 = ID_NONE;
	m_bFriendQueryReturn1 = false;
	m_idFriendLastApply1 = ID_NONE;
	m_szFriendLastApplyInfo1 = "";
	m_szFriendLastAcceptInfo1 = "";
	m_szNameFriendLastApply1 = "";
}

void CHero::ProcessFriend()
{
	const DWORD dwTimeout = 8*1000;

	if(m_bFriendQueryBusy)
	{
		if(m_bFriendQueryReturn)
		{
			CFriend* pFriend = this->GetFriend(m_idFriendQuery, 0);
			if(pFriend)
			{
				if(strlen(pFriend->GetSyndicateName()) != 0)
				{
					m_bFriendQueryBusy = false;
					::PostCmd(CMD_QUERYFRIEND_OK);
				}
			}

		}
		else if(::TimeGet() - m_dwFriendBeginQuery > dwTimeout)
		{
			m_bFriendQueryBusy = false;
			m_idFriendQuery = ID_NONE;
			::PostCmd(CMD_QUERYFRIEND_TIMEOUT);
		}
		return;
	}

	if(!m_bFriendQueryBusy1)
		return;

	if(m_bFriendQueryReturn1)
	{
		CFriend* pFriend = this->GetFriend(m_idFriendQuery1, 1);
		if(pFriend)
		{
			if(strlen(pFriend->GetSyndicateName()) != 0)
			{
				m_bFriendQueryBusy1 = false;
				::PostCmd(CMD_QUERYFRIEND_OK);
			}
		}
	}
	else if(::TimeGet() - m_dwFriendBeginQuery1 > dwTimeout)
	{
		m_bFriendQueryBusy1 = false;
		m_idFriendQuery1 = ID_NONE;
		::PostCmd(CMD_QUERYFRIEND_TIMEOUT);
	}
}
void CHero::LeaveWords2Friend (OBJID idFriend, char* pszWords, int nType)
{
	if(!pszWords)
		return;
	CFriend* pFriend = this->GetFriend(idFriend, nType);
	if(!pFriend)
		pFriend = this->GetFriend(idFriend, nType == 0);
	if(!pFriend || pFriend->IsOnline())
		return;
	g_objHero.Talk(pFriend->GetName(), pszWords, NULL, 0xffffff00, _TXTATR_LEAVEWORD, _TXT_NORMAL);
}
void CHero::LeaveWords2Name (const char* pszName, char* pszWords)
{
	if(!pszName || !pszWords)
		return;
	g_objHero.Talk(pszName, pszWords, NULL, 0xffffff00, _TXTATR_LEAVEWORD, _TXT_NORMAL);
}
OBJID	CHero::GetIdFriendLastApply(int nType)
{
	if (nType == 0)
		return m_idFriendLastApply;
	return m_idFriendLastApply1;
}
void	CHero::SetIdFriendLastApply(OBJID id, int nType)
{
	if (nType == 0)
		m_idFriendLastApply = id;
	else
		m_idFriendLastApply1 = id;
}
const   char*	CHero::GetFriendLastApplyInfo(int nType)
{
	if (nType == 0)
		return m_szFriendLastApplyInfo.c_str();
	return m_szFriendLastApplyInfo1.c_str();
}
void	CHero::SetFriendLastApplyInfo(const char* pszInfo, int nType)
{
	if(pszInfo)
	{
		if (nType == 0)
			m_szFriendLastApplyInfo = pszInfo;
		else
			m_szFriendLastApplyInfo1 = pszInfo;
	}
}
const	char*	CHero::GetFriendLastAcceptInfo(int nType)
{
	if (nType == 0)
		return m_szFriendLastAcceptInfo.c_str();
	return m_szFriendLastAcceptInfo1.c_str();
}
void	CHero::SetFriendLastAcceptInfo(const char* pszInfo, int nType)
{
	if(pszInfo)
	{
		if (nType == 0)
			m_szFriendLastAcceptInfo = pszInfo;
		else
			m_szFriendLastAcceptInfo1 = pszInfo;
	}
}
BOOL	CHero::IsFriend1NoData08(OBJID idFriend)
{
	CFriend* pFriend = g_objHero.GetFriend(idFriend, 1);
	if (pFriend && pFriend->GetData08() <= 0)
		return true;
	return false;
}
