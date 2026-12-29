#include "User.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "MsgDataArray.h"
#include "ClusterMsg.h"
#include "HungGame.h"
#include "I_MDatabase.h"
#include "AutoPtr.h"
#include <vector>
using std::vector;
extern I_MemDb*	g_pMemDb;
const int	STATUS_HUNG_BLESS	= 152;	const int	MAX_DELSUBUSER	= 5;	const int	DELSUBUSER_KEEP_DAYS	= 30;
#include "MsgName.h"
UCHAR CUser::GetType()
{
	return m_data.m_Info.ucType;
}

void CUser::SetUserType(UCHAR ucType, bool bUpdate)
{
	m_data.SetType(ucType, bUpdate);
}

bool CUser::IsSubUser()
{
	return m_data.m_Info.ucType > 0;
}

bool CUser::HasSubUser()
{
	return m_setSubUser.size() > 0;
}

void CUser::SendMainUserInfo()
{
	if(GetType() > 0)
	{
	}
}
void CUser::SendSubUserInfo()
{
	if(GetType() != 0)
		return;
}
void CUser::SendSubUserLevel()
{
	if(GetType() > 0)
	{
		SUBUSER_INFO* pInfo = QueryMainUserInfo();
		if(pInfo)
		{
			CUser* pMain = UserManager()->GetUser(pInfo->id);
			if(pMain)
			{
				pMain->SetSubUserLevel(GetID(), GetLev());
				CMsgDataArray	msg;
				long	lSubId[2];
				lSubId[0]	= GetID();
				lSubId[1]	= GetLev();
				IF_OK(msg.Create(_DATAARRAY_SUB_USER_LEVEL, 2, lSubId))
					pMain->SendMsg(&msg);
			}
		}
	}
}
void CUser::LoadSubUser()
{
	if(GetType() != 0)
		return;

	m_setSubUser.clear();
	IRecordset* pRes = g_pMemDb->GetRecordset(GetID(), 27);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			SUBUSER_INFO	info;
			info.id				= pRes->GetInt(USERDATA_ID);
			info.dwProfession	= pRes->GetInt(USERDATA_PROFESSION);
			info.nLevel			= pRes->GetInt(USERDATA_LEVEL);
			info.ucUserType		= (UCHAR)pRes->GetInt(USERDATA_TYPE);
			info.dwLastLogin	= pRes->GetInt(USERDATA_LAST_LOGIN);
			SafeCopy(info.szName, pRes->GetStr(USERDATA_NAME), _MAX_NAMESIZE);
			info.bOnline		= false;
			info.bDel			= false;
			m_setSubUser.push_back(info);
		}
	}
}

void CUser::LoadMainUser()
{
	if(GetType() == 0)
		return;

	memset(&m_infoMainUser, 0, sizeof(m_infoMainUser));
	IRecordset* pRes = g_pMemDb->GetRecordset(GetID(), 26);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		m_infoMainUser.id			= pRes->GetInt(USERDATA_ID);
		m_infoMainUser.dwProfession	= pRes->GetInt(USERDATA_PROFESSION);
		m_infoMainUser.nLevel		= pRes->GetInt(USERDATA_LEVEL);
		m_infoMainUser.ucUserType	= (UCHAR)pRes->GetInt(USERDATA_TYPE);
		m_infoMainUser.dwLastLogin	= pRes->GetInt(USERDATA_LAST_LOGIN);
		SafeCopy(m_infoMainUser.szName, pRes->GetStr(USERDATA_NAME), _MAX_NAMESIZE);
		m_infoMainUser.bOnline		= true;
		m_infoMainUser.bDel			= false;
	}
}

void CUser::LoadDelSubUser()
{
	if(GetType() != 0)
		return;

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && id != %u && type>0 ORDER BY last_login DESC LIMIT 5", _TBL_DELUSER, GetAccountID(), GetID());
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			if(::DateStampDiff(::TimeGet(TIME_MINUTE) / 10000, (DWORD)pRes->GetInt(USERDATA_LAST_LOGIN) / 10000) > DELSUBUSER_KEEP_DAYS)
				break;
			SUBUSER_INFO	info;
			info.id				= pRes->GetInt(USERDATA_ID);
			info.dwProfession	= pRes->GetInt(USERDATA_PROFESSION);
			info.nLevel			= pRes->GetInt(USERDATA_LEVEL);
			info.ucUserType		= (UCHAR)pRes->GetInt(USERDATA_TYPE);
			info.dwLastLogin	= pRes->GetInt(USERDATA_LAST_LOGIN);
			SafeCopy(info.szName, pRes->GetStr(USERDATA_NAME), _MAX_NAMESIZE);
			info.bOnline		= false;
			info.bDel			= true;
			m_setDelSubUser.push_back(info);
		}
	}
}

void CUser::SubUserLogin()
{
	if(GetType() == 0)
		return;

	SUBUSER_INFO* pMainInfo = QueryMainUserInfo();
	if(!pMainInfo)
		return;
	CUser* pMain = UserManager()->GetUser(pMainInfo->id);
	if(!pMain)
		return;

	if(pMain->FindSubUser(GetID()))
	{
		pMain->SetSubUserOnline(GetID(), true);
		CMsgDataArray	msg;
		long	lSubId[2] = { (long)GetID(), 1 };
		IF_OK(msg.Create(_DATAARRAY_SUB_USER_ONLINE_STATUS, 2, lSubId))
			pMain->SendMsg(&msg);
		return;
	}

	SUBUSER_INFO	info;
	info.ucUserType		= GetType();
	info.bDel			= false;
	info.bOnline		= true;
	info.dwLastLogin	= GetLastLogin();
	info.dwProfession	= GetProfession();
	info.id				= GetID();
	info.nLevel			= GetLev();
	SafeCopy(info.szName, GetName(), _MAX_NAMESIZE);
	pMain->AddSubUser(&info);

}

int CUser::GetSubUserAmount()
{
	return m_setSubUser.size();
}

SUBUSER_INFO* CUser::GetSubUserByIndex(int nIndex)
{
	if(nIndex < 0 || nIndex >= m_setSubUser.size())
		return NULL;
	return &m_setSubUser[nIndex];
}

CUser* CUser::GetSubUserObjByIndex(int nIndex)
{
	SUBUSER_INFO* pInfo = GetSubUserByIndex(nIndex);
	if(pInfo)
		return UserManager()->GetUser(pInfo->id);
	return NULL;
}

SUBUSER_INFO* CUser::FindSubUser(OBJID idUser)
{
	if(idUser == ID_NONE)
		return NULL;
	for(int i = 0; i < m_setSubUser.size(); i++)
	{
		if(m_setSubUser[i].id == idUser)
			return &m_setSubUser[i];
	}
	return NULL;
}

void CUser::AddSubUser(const SUBUSER_INFO* pInfo)
{
	if(!pInfo)
		return;
	for(int i = 0; i < m_setSubUser.size(); i++)
	{
		SUBUSER_INFO* pSubInfo = &m_setSubUser[i];
		if(pSubInfo && pSubInfo->id == pInfo->id)
			return;
	}
	m_setSubUser.push_back(*pInfo);
}

void CUser::DelSubUser(OBJID idUser)
{
	for(vector<SUBUSER_INFO>::iterator it = m_setSubUser.begin(); it != m_setSubUser.end(); it++)
	{
		if(it->id == idUser)
		{
			m_setSubUser.erase(it);
			return;
		}
	}
}

void CUser::SetSubUserOnline(OBJID idUser, bool bOnline)
{
	for(int i = 0; i < m_setSubUser.size(); i++)
	{
		if(m_setSubUser[i].id == idUser)
		{
			m_setSubUser[i].bOnline	= bOnline;
			return;
		}
	}
}

void CUser::SetSubUserLevel(OBJID idUser, int nLev)
{
	for(int i = 0; i < m_setSubUser.size(); i++)
	{
		if(m_setSubUser[i].id == idUser)
		{
			m_setSubUser[i].nLevel	= nLev;
			return;
		}
	}
}

void CUser::AddDelSubUser(const SUBUSER_INFO* pInfo)
{
	if(!pInfo)
		return;
	for(int i = 0; i < m_setDelSubUser.size(); i++)
	{
		SUBUSER_INFO* pDelInfo = &m_setDelSubUser[i];
		if(pDelInfo && pDelInfo->id == pInfo->id)
			return;
	}
	m_setDelSubUser.insert(m_setDelSubUser.begin(), *pInfo);
	if(m_setDelSubUser.size() > MAX_DELSUBUSER)
		m_setDelSubUser.pop_back();
}

bool CUser::IsSquareDealBusy()
{
	return QuerySquareDeal() != NULL || m_dwPart109 != 0;
}

void CUser::SetAllHungMode2()
{
	QueryHungGame()->SetHungMode(2);
	CUser* pMain = this;
	if(IsSubUser())
	{
		SUBUSER_INFO* pInfo = QueryMainUserInfo();
		if(!pInfo)
			return;
		pMain = UserManager()->GetUser(pInfo->id);
	}
	if(!pMain)
		pMain->QueryHungGame()->SetHungMode(2);
	if(pMain->QueryStatus(STATUS_HUNG_BLESS))
		pMain->QueryHungGame()->SetHungMode(2);
	int nAmount = pMain->GetSubUserAmount();
	for(int i = 0; i < nAmount; i++)
	{
		SUBUSER_INFO* pSubInfo = pMain->GetSubUserByIndex(i);
		if(pSubInfo)
		{
			CUser* pSub = UserManager()->GetUser(pSubInfo->id);
			if(pSub && pSub->QueryStatus(STATUS_HUNG_BLESS))
				pSub->QueryHungGame()->SetHungMode(2);
		}
	}
}

void CUser::SubUserAllCancelQuit()
{
	CUser* pMain = this;
	if(IsSubUser())
	{
		SUBUSER_INFO* pInfo = QueryMainUserInfo();
		if(!pInfo)
			return;
		pMain = UserManager()->GetUser(pInfo->id);
	}
	if(!pMain)
		return;
	pMain->SetAllQuit(false);
	pMain->CancelLogoutTimer();
	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_SUBUSER_ALL_CANCEL_QUIT, 0))
		pMain->SendMsg(&msg);
	for(int i = 0; i < pMain->GetSubUserAmount(); i++)
	{
		SUBUSER_INFO* pSubInfo = pMain->GetSubUserByIndex(i);
		if(pSubInfo)
		{
			CUser* pSub = UserManager()->GetUser(pSubInfo->id);
			if(pSub)
			{
				pSub->SetAllQuit(false);
				pSub->CancelLogoutTimer();
				CMsgName	msg;
				IF_OK(msg.CreateHead(NAMEACT_SUBUSER_ALL_CANCEL_QUIT, 0))
					pSub->SendMsg(&msg);
			}
		}
	}
}
void CUser::SetAllQuit(bool bAllQuit)
{
	m_bAllQuit = bAllQuit;
}
bool CUser::IsAllQuit()
{
	return m_bAllQuit;
}
void CUser::SetSubTradeTarget(OBJID idTarget)
{
	if(idTarget != GetID())
		m_dwPart109 = idTarget;
}
void CUser::SendMsgToSubUser(CNetMsg* pMsg, bool bSendSelf)
{
	CHECK(pMsg);
	if(IsSubUser())
		return;

	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));
	for(int i = 0; i < GetSubUserAmount(); i++)
	{
		SUBUSER_INFO* pInfo = GetSubUserByIndex(i);
		if(pInfo)
		{
			CUser* pUser = UserManager()->GetUser(pInfo->id);
			if(pUser)
				msgCluster.AddSocket(pUser->GetSocketID());
		}
	}
	if(bSendSelf)
		msgCluster.AddSocket(GetSocketID());
	if(msgCluster.GetSocketAmount() > 0)
		MapGroup(PID)->QueryIntraMsg()->SendClientMsgList(&msgCluster);
}

CUser* CUser::GetMainUser()
{
	if(!IsSubUser())
		return this;
	SUBUSER_INFO* pInfo = QueryMainUserInfo();
	if(!pInfo)
		return NULL;
	return UserManager()->GetUser(pInfo->id);
}
void CUser::SendMsgToAll(CNetMsg* pMsg, bool bSendSelf)
{
	CHECK(pMsg);
	CUser* pMain = GetMainUser();
	if(pMain)
		pMain->SendMsgToSubUser(pMsg, bSendSelf);
	else
		SendMsg(pMsg);
}
