#include <windows.h>
#include "define.h"
#include "RemoteBoothMgr.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "Booth.h"
#include "MsgTalk.h"
#include "MsgName.h"
#include <vector>
#include "MsgItem.h"
CRemoteBooth::CRemoteBooth()	{ m_nRegHour = 0; m_dwPart43 = 0; m_tHour.Clear(); }
CRemoteBooth::~CRemoteBooth()
{
}

bool CRemoteBooth::Create(CUser* pUser, int nRegHour)
{
	CHECKF(pUser);
	CHECKF(nRegHour > 0);
	if(!pUser->QueryBooth())
		return false;
	m_nRegHour	= nRegHour;
	m_pOwner	= pUser;
	bool bRet = ProcessHour();
	if(!bRet)
		m_nRegHour	= 0;
	return bRet;
}

bool CRemoteBooth::ProcessHour()
{
	CHECKF(m_pOwner);
	CHECKF(m_pOwner->QueryBooth());

	m_tHour.Clear();
	if(m_nRegHour <= 0)
	{
		CMsgTalk	msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_BOOTH_REMOTE_TIMEOVER ))
			m_pOwner->SendMsg(&msg);
		return false;
	}

	if(m_pOwner->GetMoney() < REMOTE_BOOTH_COST)
	{
		CMsgTalk	msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_BOOTH_REMOTE_NO_MONEY ))
			m_pOwner->SendMsg(&msg);
		return false;
	}

	IF_NOT(m_pOwner->SpendMoney( REMOTE_BOOTH_COST, SYNCHRO_TRUE ))
		return false;

	DecHour();
	m_dwPart43	= TimeGet(TIME_SECOND);

	CBooth* pBooth = m_pOwner->QueryBooth();
	::MyLogSave("gmlog/RemoteBooth", "UserId[%u], UserName[%s], BoothNum[%d], CostMoney[%u]", m_pOwner->GetID(), m_pOwner->GetName(), pBooth->GetBoothNum(), REMOTE_BOOTH_COST);
	m_tHour.Startup(3600);
	return true;
}

DWORD CRemoteBooth::GetRemainSec()
{
	DWORD dwPass = TimeGet(TIME_SECOND) - m_dwPart43;
	return m_nRegHour * 3600 + (dwPass > 3600 ? 0 : 3600 - dwPass);
}

void CRemoteBooth::DecHour()
{
	if(m_nRegHour > 0)
		m_nRegHour--;
	else
		m_nRegHour = 0;
}

CBooth* CRemoteBooth::QueryBooth()
{
	CHECKF(m_pOwner);
	return m_pOwner->QueryBooth();
}

bool CRemoteBooth::SendGoods(CUser* pTarget, int nMode)
{
	CHECKF(m_pOwner);
	CBooth* pBooth = m_pOwner->QueryBooth();

	CHECKF(pBooth);
	pBooth->SendGoodsRemote(pTarget, nMode != 0);	return true;
}
CRemoteBoothMgr::CRemoteBoothMgr()
{
}

CRemoteBoothMgr::~CRemoteBoothMgr()
{
	m_setBooth.clear();
}

bool CRemoteBoothMgr::Register(CUser* pUser, int nRegHour)
{
	CHECKF(pUser);
	CBooth* pBooth = pUser->QueryBooth();
	if(!pBooth)
	{
		pUser->SendSysMsg("You have no booth open; no need to enable remote browsing of your booth.");
		return false;
	}
	int nBoothNum = pBooth->GetBoothNum();
	if(m_setBooth.find(nBoothNum) != m_setBooth.end())
	{
		pUser->SendSysMsg("Remote browsing of your booth is already enabled; no need to enable it again.");
		return false;
	}
	if(pUser->GetMoney() < (DWORD)(nRegHour*REMOTE_BOOTH_COST))
	{
		pUser->SendSysMsg("You do not carry enough gold to enable remote browsing of your booth.");
		return false;
	}

	CRemoteBooth	objBooth;
	IF_NOT(objBooth.Create(pUser, nRegHour))
		return false;
	m_setBooth.insert(BOOTH_SET::value_type(nBoothNum, objBooth));

	CMsgName	msg;
	IF_OK(msg.CreateHead(NAMEACT_REMOTE_BOOTH_REMAIN_TIME, nRegHour*3600))
		pUser->SendMsg(&msg);
	CMsgName	msgSucc;
	IF_OK(msgSucc.CreateHead(NAMEACT_REMOTE_BOOTH_REG_SUCC, nRegHour))
		pUser->SendMsg(&msgSucc);	return true;
}
bool CRemoteBoothMgr::UnRegister(CUser* pUser)
{
	CHECKF(pUser);

	CBooth* pBooth = pUser->QueryBooth();
	if(!pBooth)
		return false;

	BOOTH_SET::iterator iter = m_setBooth.find(pBooth->GetBoothNum());
	if(iter == m_setBooth.end())
		return false;

	m_setBooth.erase(iter);
	return true;
}

bool CRemoteBoothMgr::IsValidBoothNum(int nBoothNum)
{
	return nBoothNum > 0 && nBoothNum <= 98;
}

void CRemoteBoothMgr::QueryRemote(CUser* pTarget, int nBoothNum, int nMode)
{
	CHECK(pTarget);
	if(!IsValidBoothNum(nBoothNum))
	{
		CMsgTalk	msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_BOOTH_REMOTE_QUERY_NOT_FOUND ))
			pTarget->SendMsg(&msg);
		return;
	}

	if(m_setBooth.size() == 0)
	{
		CMsgName	msg;
		IF_OK(msg.CreateHead(NAMEACT_REMOTE_BOOTH_NONE, 0))
			pTarget->SendMsg(&msg);
	}

	CRemoteBooth* pRemote = QueryRemoteBooth(nBoothNum);
	if(!pRemote)
	{
		CMsgName	msgName;
		IF_OK(msgName.CreateHead( NAMEACT_REMOTE_BOOTH_OWNER_NAME, 0 ))
			pTarget->SendMsg(&msgName);
		CMsgTalk	msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_BOOTH_REMOTE_QUERY_NO_REMOTE ))
			pTarget->SendMsg(&msg);	return;		}
	pRemote->SendGoods(pTarget, nMode);	}

void CRemoteBoothMgr::QueryNext(CUser* pTarget, int nBoothNum)
{
	CHECK(pTarget);
	if(m_setBooth.size() == 0)
	{
		CMsgName	msg;
		IF_OK(msg.CreateHead(NAMEACT_REMOTE_BOOTH_NONE, 0))
			pTarget->SendMsg(&msg);
		return;
	}
	BOOTH_SET::iterator iter = m_setBooth.begin();
	while(iter != m_setBooth.end() && iter->first <= nBoothNum)
		iter++;
	CRemoteBooth* pRemote = NULL;
	if(iter != m_setBooth.end())
		pRemote = &iter->second;
	if(!pRemote)
		pRemote = &m_setBooth.begin()->second;
	pRemote->SendGoods(pTarget, 1);
}

void CRemoteBoothMgr::SendRemainTime(CUser* pOwner)
{
	CHECK(pOwner);

	DWORD dwRemainSec = 0;
	CRemoteBooth* pRemote = QueryRemoteBoothByUser(pOwner);
	if(pRemote)
		dwRemainSec = pRemote->GetRemainSec();

	CMsgName	msg;
	IF_OK(msg.CreateHead(NAMEACT_REMOTE_BOOTH_REMAIN_TIME, dwRemainSec))
		pOwner->SendMsg(&msg);
}

bool CRemoteBoothMgr::BuyRemote(CUser* pTarget, OBJID idItem, int nPrice, bool bEmoney, int nBoothNum)
{
	CHECKF(pTarget);
	if(!IsValidBoothNum(nBoothNum))
		return false;
	CRemoteBooth* pRemote = QueryRemoteBooth(nBoothNum);
	if(!pRemote)
	{
		pTarget->SendSysMsg(STR_BOOTH_REMOTE_QUERY_NO_REMOTE);
		return false;
	}
	CBooth* pBooth = pRemote->QueryBooth();
	if(!pBooth)
		return false;

	int nMoney = 0, nEmoney = 0;
	if(!pBooth->GetCost(idItem, nMoney, nEmoney))
	{
		pTarget->SendSysMsg("This item is no longer in the booth. Purchase failed.");
		return false;
	}
	int nCost = bEmoney ? nEmoney : nMoney;
	if(nPrice != nCost)
	{
		pTarget->SendSysMsg("The booth owner has changed the price of this item. Purchase failed. Please check its price again.");
		pBooth->SendGoodsRemote(pTarget, false);
		return false;
	}

	bool bRet = pBooth->BuyItem(pTarget, idItem, true);
	if(bRet)
	{
		CMsgItem	msg;
		IF_OK(msg.Create(idItem, ITEMACT_BOOTH_DEL_REMOTE, nBoothNum))
			pTarget->SendMsg(&msg);
	}
	pBooth->SendGoodsRemote(pTarget, false);
	return bRet;
}

CRemoteBooth* CRemoteBoothMgr::QueryRemoteBooth(int nBoothNum)
{
	BOOTH_SET::iterator iter = m_setBooth.find(nBoothNum);
	if(iter != m_setBooth.end())
		return &iter->second;
	return NULL;
}

CRemoteBooth* CRemoteBoothMgr::QueryRemoteBoothByUser(CUser* pUser)
{
	CHECKF(pUser);

	CBooth* pBooth = pUser->QueryBooth();
	if(!pBooth)
		return NULL;
	return QueryRemoteBooth(pBooth->GetBoothNum());
}

bool CRemoteBoothMgr::IsRemoteBoothNum(int nBoothNum)	{ return QueryRemoteBooth(nBoothNum) != NULL; }
void CRemoteBoothMgr::OnTimer()
{
	std::vector<CUser*>	setDel;
	DEBUG_TRY
	for(BOOTH_SET::iterator iter = m_setBooth.begin(); iter != m_setBooth.end(); iter++)
	{
		CRemoteBooth& obj = iter->second;
		if(obj.m_tHour.ToNextTime() && !obj.ProcessHour())
			setDel.push_back(obj.m_pOwner);
	}
	DEBUG_CATCH("CRemoteBoothMgr::OnTimer()")

	for(int i = 0; i < setDel.size(); i++)
	{
		CUser* pUser = setDel[i];
		UnRegister(pUser);
		SendRemainTime(pUser);
	}
}
