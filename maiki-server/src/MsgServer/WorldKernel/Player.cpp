#include "MessagePort.h"
#include "common.h"
#include "NetMsg.h"
#include "I_mydb.h"
#include "protocol.h"
#include "MsgFee_A.h"
using namespace world_kernel;
#include "AllMsg.h"
#include "Player.h"
#include "WorldKernel.h"
#include "UserList.h"

static long		s_nPwdTimeoutTest	= 0;
MYHEAP_IMPLEMENTATION(CPlayer,s_heap)
CPlayer::CPlayer()
{
	memset(&m_tPoint, 0, sizeof(PlayerInfo));
	idSocket		= SOCKET_NONE;
	nData60			= 3;
	m_nPwdErrCount	= 0;
}

void CPlayer::OnTimer(time_t tCurr)
{
	if(IsAgent())
		return;

	if(m_nLevel < LOGIN_FREE_LEVEL && !ucType)
	{
		m_tPoint	= time(NULL);
		if (m_tTick.ToNextTime(POINTFEE_SECS))
			GameWorld()->SendFee(m_idAccount, CMsgFee_A::FEE_TICK);
		return;
	}

	if(GameWorld()->IsAccountLoginOK() && time(NULL) > m_tPoint + POINTFEE_DELAY_SECS && !ucType)
	{
		m_tPoint += POINTFEE_SECS;
		GameWorld()->SendFee(m_idAccount, CMsgFee_A::FEE_POINT);
	}

	if(m_tPwd.TimeOver())
	{
		LOGERROR("[kickout] name:[%s] account_id[%u] password login timeout.", szName, m_idAccount);
		UserList()->KickOutSocket(idSocket);
	}
	if(s_nPwdTimeoutTest)
	{ char setAns[3] = { 1, 2, 3 }; CheckPwd(setAns, 3); }
}

bool CPlayer::SendMsg(CNetMsg* pMsg)
{
	if(IsAgent())
		return GameWorld()->SendNpcMsg(GetID(), pMsg);
	else
		return GameWorld()->SendClientMsg(idSocket, pMsg);
}

void CPlayer::Create(const PlayerInfo* pInfo)
{
	memcpy(&m_tPoint, pInfo, sizeof(PlayerInfo));
	m_tPoint	= time(NULL);
	if(ucTimer)
		m_tTimer.Startup(10);
	if(pInfo->idPassword != 0 && !pInfo->ucType)
	{
		char szSQL[1024];
		sprintf(szSQL, "SELECT * FROM cq_password WHERE id=%u LIMIT 1", pInfo->idPassword);
		IRecordset* pRes = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL, true);
		IF_OK(pRes)
		{
			for(int i = 0; i < 26; i++)
			{
				SetPwdChar(i, (UCHAR)pRes->GetInt(i+1));
			}
			SendPwdChallenge();
		}
		m_tPwd.Startup(300);
		if(pRes)
			pRes->Release();
		return;
	}

	CMsgName	msg;
	if(msg.Create(52, NULL, 1))
		SendMsg(&msg);
}

bool CPlayer::MatchPwd(const int* pIdx, const char* pInput, int nLen)
{
	for(int i = 0; i < nLen; i++)
	{
		if(m_setPwd[pIdx[i]] != (UCHAR)pInput[i])
			return false;
	}
	return true;
}

void CPlayer::SendPwdChallenge()
{
	m_setPwdIdx[0]	= ::RandGet(26);
	m_setPwdIdx[1]	= ::RandGet(26);
	m_setPwdIdx[2]	= ::RandGet(26);
	char	szChallenge[4] = { (char)('A' + m_setPwdIdx[0]),
							(char)('A' + m_setPwdIdx[1]), (char)('A' + m_setPwdIdx[2]), 0 };

	CMsgName	msg;
	if(msg.Create(51, szChallenge, 0))
		SendMsg(&msg);
}

bool CPlayer::CheckPwd(const char* pInput, int nLen)
{
	CHECKF(nLen == 3);
	CHECKF(IsPwdSetted());

	int	setIdx[3] = { m_setPwdIdx[0], m_setPwdIdx[1], m_setPwdIdx[2] };
	if(!MatchPwd(setIdx, pInput, 3))
	{
		if(++m_nPwdErrCount < 3)
		{
			CMsgName	msg;
			if(msg.Create(52, "", 0))
				SendMsg(&msg);
			return false;
		}
		CMsgName	msg;
		if(msg.Create(52, "", 2))
			SendMsg(&msg);
		LOGINBAN_INFO	info;
		info.idAccount	= m_idAccount;
		info.tStart		= time(NULL);
		info.nSecs		= 1800;
		g_setPwdBan.insert(make_pair(m_idAccount, info));
		LOGERROR("[kickout] name:[%s] account_id[%u] password login error times too many.", szName, m_idAccount);
		UserList()->KickOutSocket(idSocket);
		return false;
	}

	m_tPwd.Clear();
	CMsgName	msg;
	if(msg.Create(52, "", 1))
		SendMsg(&msg);
	LoginToMapGroup();
	return true;
}

void CPlayer::LoginToMapGroup()
{
	IMessagePort* pPort = GameWorld()->GetMsgPort();
	ST_DB_LOGINUSER	cLogin;
	cLogin.idSocket		= idSocket;
	cLogin.idUser		= GetID();
	cLogin.idAccount	= m_idAccount;
	cLogin.dwData0C		= m_dwData14;
	cLogin.dwData10		= m_dwData18;
	cLogin.dwData14		= m_dwData1C;
	cLogin.idProcess	= idProcess;
	pPort->Send(MSGPORT_DBSERVICE, DB_LOGINUSER, STRUCT_TYPE(ST_DB_LOGINUSER), &cLogin);

	if(!IsAgent())
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, REPLAY_OK_STR, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendMsg(&msg);
	}
}

int CPlayer::GetRoleLimit() const
{
	int	nLimit	= m_nLevel >= 100 ? 4 : (m_nLevel >= 50 ? 3 : 0);
	if((int)m_dwData14 > 0)
		nLimit++;
	return nLimit;
}

CLoginBanSet	g_setPwdBan;
CLoginBanSet	g_setPunishBan;

void CLoginBanSet::ClearTimeout()
{
	time_t	tNow = time(NULL);
	for(iterator it = begin(); it != end(); )
	{
		LOGINBAN_INFO	info = it->second;
		if((DWORD)(it->second.tStart + it->second.nSecs) < (DWORD)tNow)
			erase(it++);
		else
			it++;
	}
}
