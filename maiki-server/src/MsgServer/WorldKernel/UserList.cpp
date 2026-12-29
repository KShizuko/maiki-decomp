#include "MessagePort.h"
#include "common.h"
#include "NetMsg.h"
#include "I_mydb.h"
#include "protocol.h"
#include "inifile.h"
#include "MsgFee_A.h"
using namespace world_kernel;
#include "AllMsg.h"
#include "supermanlist.h"
#include "UserList.h"
#include "MessageBoard.h"
#include "WorldKernel.h"
#include "UserInfoTrace.h"
#include "MyArray.h"

const int	SECS_PER_GAMEHOUR		= 300;
const int	NEWBIE_ATTR_POINT		= 10;
const int	PROF_MASK_PHICS			= 10;
const int	PROF_MASK_FIGHTER		= 20;
const int	PROF_MASK_EVOCATOR		= 30;
static CPlayer*	CreatePlayerObj()		{ return new CPlayer; }

MYHEAP_IMPLEMENTATION(CUserList,s_heap)

static CUserList*	s_pUserList		= NULL;

CUserList::CUserList()
{
	m_nPlayerAmount		= 0;
	m_nMaxPlayerAmount	= 0;
	m_nHour				= 6;
	m_setAgent			= AGENT_SET::CreateNew(true);
	s_pUserList			= this;
}

CUserList::~CUserList()
{
}

bool CUserList::Create(ISocket* pSocket, IDatabase* pDb)
{
	CHECKF(pSocket);
	m_pSocket	= pSocket;

	m_pSupermanSet = CSupermanList::CreateNew();
	CHECKF(m_pSupermanSet && m_pSupermanSet->Create(pDb));

	return true;
}

int CUserList::LoginUser(OBJID idAccount, SOCKET_ID idSocket, LPCTSTR szInfo, int nVipLevel, int nState, DWORD dwIP, UCHAR ucType, DWORD dwData, OBJID idUser)
{
	if(idUser == ID_NONE && ucType > 0)
		return LOGIN_NEW;

	int	nRet = LOGIN_NEW;
	SQLBUF	szSQL;
	if(ucType <= 0)
		sprintf(szSQL, "SELECT id, name, account_id, recordmap_id, level, password_id, type FROM %s WHERE account_id=%u && type=%d", _TBL_USER, idAccount, ucType);
	else
		sprintf(szSQL, "SELECT id, name, account_id, recordmap_id, level, password_id, type FROM %s WHERE id=%u && account_id=%u", _TBL_USER, idUser, idAccount);
	IRecordset*	pRes = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL);
	if(pRes)
	{
		idUser	= pRes->LoadDWord("id");
		OBJID	idAccountRes	= pRes->LoadDWord("account_id");
		if(idAccountRes != idAccount)
		{
			::MyLogSave("syslog\\login", "[error]: account id dismatch! account_id from account server: [%u],  from user table: [%u].", idAccount, idAccountRes);
			if(ucType == 0)
			{
				GameWorld()->SendFee(idAccount, CMsgFee_A::FEE_OFFLINE);
				UserTrace()->FeeOffline(idAccount);
			}
			pRes->Release();
			return LOGIN_BAN;
		}
		NAMESTR	szName = "无";
		pRes->LoadString(szName, "name", _MAX_NAMESIZE);
		OBJID	idMap	= pRes->LoadDWord("recordmap_id");
		PROCESS_ID	idProcess	= MapList()->GetMapProcessID(idMap);
		int		nLevel	= pRes->LoadInt("level");

		PlayerInfo	info;
		memset(&info, 0, sizeof(PlayerInfo));
		info.idUser		= idUser;
		info.idAccount	= idAccount;
		info.nLevel		= nLevel;
		info.dwData0C	= nVipLevel;
		info.dwData10	= nState;
		info.idSocket	= idSocket;
		info.dwData14	= dwIP;
		info.nData58	= 3;
		info.idProcess	= idProcess;
		SafeCopy(info.szName, szName, _MAX_NAMESIZE);
		SafeCopy(info.szAccount, szInfo, _MAX_NAMESIZE);
		info.idPassword	= pRes->LoadInt("password_id");
		info.ucType		= (UCHAR)pRes->LoadInt("type");
		info.dwData68	= dwData;

		if(strcmp(szInfo, FLAG_NO_POINT) == 0 && nLevel >= LOGIN_FREE_LEVEL)
		{
			if(ucType == 0)
			{
				GameWorld()->SendFee(idAccount, CMsgFee_A::FEE_OFFLINE);
				UserTrace()->FeeOffline(idAccount);
			}
			pRes->Release();
			return LOGIN_BAN;
		}

		if(!CreateUser(&info))
		{
			if(ucType == 0)
			{
				GameWorld()->SendFee(idAccount, CMsgFee_A::FEE_OFFLINE);
				UserTrace()->FeeOffline(idAccount);
			}
			pRes->Release();
			return LOGIN_BAN;
		}

		nRet = LOGIN_OK;
		if(ucType == 0)
		{
			GameWorld()->SendFee(idAccount, CMsgFee_A::FEE_BEGIN);
			UserTrace()->FeeBegin(idAccount);
		}
		pRes->Release();
	}

	return nRet;
}

bool CUserList::LoginAgent(OBJID idAgent)
{
	int	nRet = LOGIN_NEW;
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id, name, recordmap_id, level FROM %s WHERE id=%u && account_id=0", _TBL_USER, idAgent);
	IRecordset*	pRes = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL);
	if(pRes)
	{
		OBJID	idUser	= pRes->LoadDWord("id");
		NAMESTR	szName = "无";
		pRes->LoadString(szName, "name", _MAX_NAMESIZE);
		OBJID	idAccount	= ID_NONE;
		SOCKET_ID	idSocket	= SOCKET_NONE;
		OBJID	idMap	= pRes->LoadDWord("recordmap_id");
		PROCESS_ID	idProcess	= MapList()->GetMapProcessID(idMap);
		int		nLevel	= pRes->LoadInt("level");

		pRes->Release();

		if(CreateAgent(idProcess, idAgent, szName))
			return true;
	}

	return false;
}

bool CUserList::LogoutUser(SOCKET_ID idSocket)
{
	if(!( idSocket != SOCKET_NONE && idSocket < m_setUser.size() && m_setUser[idSocket] ))
		return false;

	RemovePendingLogin(idSocket);

	CPlayer* pPlayer = m_setUser[idSocket];
	CHECKF(pPlayer);
	if(!pPlayer->ucType)
	{
		GameWorld()->SendFee(pPlayer->m_idAccount, CMsgFee_A::FEE_END);
		UserTrace()->FeeEnd(pPlayer->m_idAccount);
	}
	int	tCurr = time(NULL);
	if(tCurr > pPlayer->m_tPoint + POINTFEE_SECS)
	{
		LOGWARNING("Player[%s][%u] left with [%d] points not sent!",
				pPlayer->szName, pPlayer->GetID(), (tCurr - pPlayer->m_tPoint) / POINTFEE_SECS);
	}

	if (pPlayer->IsGM())
	{
		vector<OBJID>::iterator iter;
		for (iter = m_setGm.begin(); iter != m_setGm.end(); iter++)
		{
			if (pPlayer->GetID() == *iter)
			{
				m_setGm.erase(iter);
				break;
			}
		}
	}

	{
		m_nPlayerAmount--;
		extern struct STAT_STRUCT	g_stat;
		InterlockedExchange(&g_stat.nAllPlayers, m_nPlayerAmount);
		InterlockedIncrement(&g_stat.nLogoutPlayers);
	}
	{
		SAFE_RELEASEBYOWNER(m_setUser[idSocket]);
		m_setUser[idSocket] = NULL;
		return true;
	}
}

bool CUserList::KickOutAccount(OBJID idAccount, LPCTSTR szText)
{
	CHECKF(szText);

	CPlayer* pPlayer = GetPlayerByAccountID(idAccount);
	if(!pPlayer)
		return false;
	LOGDEBUG("DEBUG: the world kernel kicked out account[%u], SOCKET_ID[%d]", idAccount, pPlayer->idSocket);

	for(int i = 0; i < m_setUser.size(); i++)
	{
		CPlayer* p = m_setUser[i];
		if(p && p->m_idAccount == idAccount && p->GetID() != pPlayer->GetID())
		{
			CMsgTalk	msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, (char*)szText, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
				pPlayer->SendMsg(&msg);
			if(!GameWorld()->GetSocketInterface()->CloseSocket(pPlayer->idSocket))
				LOGDEBUG("DEBUG: the world kernel could not kick out a connection of account[%u], PLAYERID[%u], SOCKET_ID[%d]", idAccount, pPlayer->GetID(), pPlayer->idSocket);
		}
	}

	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, (char*)szText, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			pPlayer->SendMsg(&msg);
	}
	return GameWorld()->GetSocketInterface()->CloseSocket(pPlayer->idSocket);
}

bool CUserList::KickOutSocket(SOCKET_ID idSocket)
{
	LOGDEBUG("DEBUG: the world kernel kicked out SOCKET_ID[%d]", idSocket);
	if(idSocket >= 0 && idSocket < m_setUser.size() && m_setUser[idSocket] && !m_setUser[idSocket]->ucType)
	{
		OBJID	idAccount	= GetUserSetSize();
		for(int i = 0; i < m_setUser.size(); i++)
		{
			CPlayer* p = m_setUser[i];
			if(p && p->m_idAccount == idAccount && p->idSocket != idSocket)
				GameWorld()->GetSocketInterface()->CloseSocket(p->idSocket);
		}
	}
	return GameWorld()->GetSocketInterface()->CloseSocket(idSocket);
}

void CUserList::OnTimer(time_t tCurr)
{
	for(int i = 0; i < m_setUser.size(); i++)
	{
		if(m_setUser[i])
			m_setUser[i]->OnTimer(tCurr);
	}

	if(m_tHour.ToNextTick(SECS_PER_GAMEHOUR))
	{
		m_nHour = (++m_nHour) % 24;
	}

	for(PENDINGLOGIN_SET::iterator it = m_setPendingLogin.begin(); it != m_setPendingLogin.end(); it++)
	{
		LOGIN_INFO* pInfo = *it;
		if(pInfo && pInfo->tTimeOut.IsTimeOut())
		{
			int nRet = LoginUser(pInfo->idAccount, pInfo->idSocket, pInfo->szInfo, pInfo->nVipLevel, pInfo->nState, pInfo->dwIP,
									pInfo->ucType, pInfo->dwData, pInfo->idPlayer);
			if(nRet == LOGIN_OK)
			{
				CPlayer* pPlayer = GetPlayerBySocket(pInfo->idSocket);
				IF_OK(pPlayer)
				{
					pPlayer->LoginToMapGroup();
					if(pInfo->nData24 != 3)
					{
						pPlayer->nData60	= pInfo->nData24;
						pPlayer->nData64	= pInfo->nData28;
						pPlayer->nData68	= pInfo->nData2C;
					}
				}
			}
			else if(nRet == LOGIN_BAN)
			{
				CMsgTalk msg;
				if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Error: insufficient balance. Please recharge soon!", NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
					GameWorld()->SendClientMsg(pInfo->idSocket, &msg);
			}
			delete pInfo;
			m_setPendingLogin.erase(it);
			return;
		}
	}
}

void CUserList::SendTimeToSocket(SOCKET_ID idSocket)
{
}

void CUserList::LogoutAllUser()
{
}

CPlayer* CUserList::CreateUser(const PlayerInfo* pInfo)
{
	int	idSocket = pInfo->idSocket;
	if(idSocket >= m_setUser.size())
		m_setUser.resize(idSocket + 1, NULL);

	IF_NOT(!m_setUser[idSocket])
	{
		if (m_setUser[idSocket]->IsGM())
		{
			vector<OBJID>::iterator iter;
			for (iter = m_setGm.begin(); iter != m_setGm.end(); iter++)
			{
				if (m_setUser[idSocket]->GetID() == *iter)
				{
					m_setGm.erase(iter);
					break;
				}
			}
		}
		LOGERROR("A player logged in with a used SOCKET, new player[%s][%u], SOCKET[%d], old player[%s][%d]",
					pInfo->szName, pInfo->idUser, idSocket, m_setUser[idSocket]->szName, m_setUser[idSocket]->idUser);
		KickOutSocket(idSocket);
		return NULL;
	}

	CPlayer* pPlayer = CreatePlayerObj();
	CHECKF(pPlayer);

	pPlayer->Create(pInfo);
	m_setUser[idSocket] = pPlayer;

	if (pPlayer->IsGM())
		m_setGm.push_back(pPlayer->GetID());

	{
		m_nPlayerAmount++;
		if(m_nMaxPlayerAmount < m_nPlayerAmount)
			m_nMaxPlayerAmount = m_nPlayerAmount;
		extern struct STAT_STRUCT	g_stat;
		InterlockedExchange(&g_stat.nAllPlayers, m_nPlayerAmount);
		InterlockedExchange(&g_stat.nMaxPlayers, m_nMaxPlayerAmount);
		InterlockedIncrement(&g_stat.nLoginPlayers);
	}
	return pPlayer;
}

bool CUserList::CreateAgent(PROCESS_ID idProcess, OBJID idAgent, LPCTSTR szName)
{
	CPlayer* pAgent = CreatePlayerObj();
	if(!pAgent)
		return false;

	PlayerInfo	info;
	memset(&info, 0, sizeof(PlayerInfo));
	info.idSocket		= SOCKET_NONE;
	info.nData58		= 3;
	info.idUser			= idAgent;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	info.idProcess		= idProcess;
	info.szNotify[0]	= 0;
	info.idAccount		= ID_NONE;
	info.nLevel			= 0;
	info.szAccount[0]	= 0;
	pAgent->Create(&info);

	m_setAgent->AddObj(pAgent);

	return true;
}

CPlayer* CUserList::GetPlayer(LPCTSTR szName)
{
	for(int i = 0; i < m_setUser.size(); i++)
	{
		if(m_setUser[i])
		{
			if(strcmp(m_setUser[i]->szName, szName) == 0)
				return m_setUser[i];
		}
	}

	AGENT_SET::Iterator pAgent = m_setAgent->NewEnum();
	while(pAgent.Next())
	{
		if(strcmp(pAgent->szName, szName) == 0)
			return pAgent;
	}

	return NULL;
}

CPlayer* CUserList::GetPlayer(OBJID idUser)
{
	for(int i = 0; i < m_setUser.size(); i++)
	{
		if(m_setUser[i])
		{
			if(m_setUser[i]->idUser == idUser)
				return m_setUser[i];
		}
	}

	AGENT_SET::Iterator pAgent = m_setAgent->NewEnum();
	while(pAgent.Next())
	{
		if(pAgent->GetID() == idUser)
			return pAgent;
	}

	return NULL;
}

CPlayer* CUserList::GetPlayerByAccountID(OBJID idAccount)
{
	for(int i = 0; i < m_setUser.size(); i++)
	{
		if(m_setUser[i])
		{
			if(m_setUser[i]->m_idAccount == idAccount && !m_setUser[i]->ucType)
				return m_setUser[i];
		}
	}

	return NULL;
}

bool CUserList::CreateNewPlayer(SOCKET_ID idSocket, LPCTSTR szAccount, LPCTSTR szName, LPCTSTR szPassword,
						int unLook, int nData, OBJID idAccount, char cLength, char cFat, UCHAR ucType, DWORD dwIP, OBJID idMainRole)
{
	int idMap	= DEFAULT_LOGIN_MAPID;
	CMapSt* pMap = MapList()->GetMap(idMap);
	if(!pMap)
		return false;

	::MyLogSave("syslog\\newplayer", "enter idSocket[%d] idAccount[%d]", idSocket, idAccount);
	LOGIN_INFO	info;
	if(!GameWorld()->GetLoginInfo(idSocket, &info))
	{
		LOGERROR("CreateNewPlayer cannot find idSocket[%u] connect.", idSocket);
		return false;
	}
	if(info.idAccount != idAccount || info.idSocket != idSocket || info.ucType != ucType)
	{
		LOGERROR("CreateNewPlayer idSocket[%u] idAccount[%u] info.idAccount[%u] type[%d]", idSocket, idAccount, info.idAccount, ucType);
		return false;
	}

	if(ucType > 0)
	{
		CPlayer* pMain = GetPlayer(idMainRole);
		if(!pMain)
		{
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Invalid registration. Please try again.", NULL, _COLOR_WHITE, _TXTATR_REGISTER))
				GameWorld()->SendClientMsg(idSocket, &msg);
			return false;
		}
		if(pMain->m_idAccount != idAccount || pMain->ucType != 0)
		{
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Invalid registration. Please try again.", NULL, _COLOR_WHITE, _TXTATR_REGISTER))
				GameWorld()->SendClientMsg(idSocket, &msg);
			return false;
		}
		if(!pMain->ucSubUser)
		{
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Invalid registration. Please try again.", NULL, _COLOR_WHITE, _TXTATR_REGISTER))
				GameWorld()->SendClientMsg(idSocket, &msg);
			return false;
		}
		pMain->ucSubUser	= 0;
		if(CountRoles(idAccount) - 1 >= pMain->GetRoleLimit())
		{
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Invalid registration. Please try again.", NULL, _COLOR_WHITE, _TXTATR_REGISTER))
				GameWorld()->SendClientMsg(idSocket, &msg);
			return false;
		}
	}

	int nProfession = nData;
	CHECKF(nProfession== PROF_MASK_PHICS || nProfession== PROF_MASK_FIGHTER || nProfession== PROF_MASK_EVOCATOR);

	int nForce	= 0;
	int nHealth	= 0;
	int nDex	= 0;
	int nSoul	= 0;
	int nSoulValue		= 0;
	int nSoulValueLev	= 0;
	if (nProfession == 20)
	{
		nForce	= 15;
		nHealth	= 10;
		nDex	= 1;
		nSoul	= 0;
	}
	else if (nProfession == 30)
	{
		nForce	= 15;
		nHealth	= 8;
		nDex	= 1;
		nSoul	= 3;
		nSoulValue		= 15000;
		nSoulValueLev	= 1;
	}
	else
	{
		nForce	= 15;
		nHealth	= 5;
		nDex	= 2;
		nSoul	= 4;
	}

	int nMaxLife = nHealth * 10;
	int nMaxMana = nSoul * 20;
	int nDefaultMoney = 0;

	const int	setPosX[3]	= { 164, 180, 140 };
	const int	setPosY[3]	= { 402, 417, 409 };
	CMyArray<int, 3>	setX(setPosX, 3);
	CMyArray<int, 3>	setY(setPosY, 3);
	int	nPos	= ::RandGet(3);
	int	nPosX	= setX[nPos];
	int	nPosY	= setY[nPos];
	BORNPOINT* pBorn = GameWorld()->QueryWorldConfig()->GetBornPoint();
	if(pBorn && pBorn->idMap)
	{
		idMap	= pBorn->idMap;
		nPosX	= pBorn->nPosX;
		nPosY	= pBorn->nPosY;
	}

	int nSex = (unLook/1000)%10;
	int nDefaultHair = 101;
	const int DEFAULT_ALLOT_POINT = 0;

	SQLBUF	szSQL;
	if(ucType == 0)
	{
		sprintf(szSQL, "SELECT id FROM %s WHERE account_id = %u && type=0 LIMIT 1", _TBL_USER, idAccount);
		IRecordset* pRes = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL);
		if(pRes && pRes->RecordCount() > 0)
		{
			char	szCallStack[1024];
			::SysLogSave("mainregister", "accountid:[%u] playid:[%u] type:[%d] dumpaddr:[%s]", idAccount, pRes->GetInt(0), ucType, ::DumpCallStack(6, szCallStack, NULL));
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Invalid registration. Please try again.", NULL, _COLOR_WHITE, _TXTATR_REGISTER))
				GameWorld()->SendClientMsg(idSocket, &msg);
			pRes->Release();
			return false;
		}
		if(pRes)
			pRes->Release();
	}

	sprintf(szSQL, "INSERT %s SET account_id=%u,name='%s',lookface=%d,hair=%d,length=%d,fat=%d,life=%d,mana=%d,money=%u,\t\t\t\trecordmap_id=%u, recordx=%u, recordy=%u, power=%d,dexterity=%d,health=%d,soul=%d,profession=%d,\t\t\t\tadditional_point=%d, medal_select=%d, reg_time=%u,soul_value=%d, soul_value_lev=%d, type=%u",
					_TBL_USER,
					idAccount, szName, unLook, nDefaultHair, cLength, cFat,
					nMaxLife, nMaxMana, nDefaultMoney,
					idMap, nPosX, nPosY,
					nForce, nDex, nHealth, nSoul, nProfession, DEFAULT_ALLOT_POINT,
					2, ::TimeGet(TIME_MINUTE), nSoulValue, nSoulValueLev, ucType);
	if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_DUPLICATE_NAME, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			GameWorld()->SendClientMsg(idSocket, &msg);
		return false;
	}
	info.idPlayer	= GameWorld()->GetDatabase()->GetInsertId();
	OBJID idUser	= info.idPlayer;

	if(nProfession == 20)
	{
		sprintf(szSQL, "INSERT INTO cq_item set type=1010000, owner_id=%d,player_id=%d,amount=1, amount_limit=1, ident=0, position=50, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=131300, owner_id=%d,player_id=%d,amount=3000, amount_limit=3000, ident=0, position=3, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=410000, owner_id=%d,player_id=%d,amount=3000, amount_limit=3000, ident=0, position=4, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT cq_eudemon SET item_type=1081020, owner_id=%d, player_id=%d, availabletime=12345678, position=52", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
	}
	else if(nProfession == 10)
	{
		sprintf(szSQL, "INSERT INTO cq_item set type=1010000, owner_id=%d,player_id=%d,amount=1, amount_limit=1, ident=0, position=50, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=1011000, owner_id=%d,player_id=%d,amount=1, amount_limit=1, ident=0,position=50, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=135300, owner_id=%d,player_id=%d,amount=3000, amount_limit=3000, ident=0,position=3, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=440000, owner_id=%d,player_id=%d,amount=3000, amount_limit=3000, ident=0,position=4, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_magic VALUES(0, %d, 3000, 0000, 0000, 000, 0)", idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT cq_eudemon SET item_type=1081220, owner_id=%d, player_id=%d, availabletime=12345678, position=52", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
	}
	else if(nProfession == 30)
	{
		sprintf(szSQL, "INSERT INTO cq_item set type=490000, owner_id=%d,player_id=%d,amount=3000, amount_limit=3000, ident=0, position=4, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=133300, owner_id=%d,player_id=%d,amount=7000, amount_limit=7000, ident=0, position=3, availabletime=12345678", idUser, idUser);
		if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
			return false;
		sprintf(szSQL, "INSERT INTO cq_item set type=1010000, owner_id=%d,player_id=%d,amount=1, amount_limit=1, ident=0, position=50, availabletime=12345678", idUser, idUser);
		for(int i = 0; i < 3; i++)
		{
			if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
				return false;
		}
		sprintf(szSQL, "INSERT INTO cq_item set type=1011000, owner_id=%d,player_id=%d,amount=1, amount_limit=1, ident=0, position=50, availabletime=12345678", idUser, idUser);
		for(int i = 0; i < 3; i++)
		{
			if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
				return false;
		}
		sprintf(szSQL, "INSERT cq_eudemon SET item_type=1081300, owner_id=%d, player_id=%d, position=52, availabletime=12345678", idUser, idUser);
		for(int i = 0; i < 2; i++)
		{
			if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
				return false;
		}
	}
	else
	{
		ASSERT(false);
	}

	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, REPLAY_OK_STR, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			GameWorld()->SendClientMsg(idSocket, &msg);
	}
	GameWorld()->DelLoginInfo(idSocket);
	::MyLogSave("syslog\\newplayer", "quit idSocket[%d] idAccount[%d]", info.idSocket, info.idAccount);

	LOGIN_INFO* pInfo = new LOGIN_INFO;
	CHECKF(pInfo);
	pInfo->idAccount	= info.idAccount;
	pInfo->idSocket		= info.idSocket;
	SafeCopy(pInfo->szInfo, info.szInfo, _MAX_NAMESIZE);
	pInfo->nVipLevel	= info.nVipLevel;
	pInfo->nState		= info.nState;
	pInfo->dwIP			= info.dwIP;
	pInfo->ucType		= info.ucType;
	pInfo->dwData		= info.dwData;
	pInfo->idPlayer		= info.idPlayer;
	pInfo->tTimeOut.Startup(10);
	m_setPendingLogin.push_back(pInfo);
	return true;
}

void CUserList::ChangeProcessID(SOCKET_ID idSocket, PROCESS_ID idProcess)
{
	CHECK(idProcess >= MSGPORT_MAPGROUP_FIRST && idProcess < GameWorld()->GetMsgPort()->GetSize());
	CHECK(idSocket >= 0 && idSocket < m_setUser.size());

	m_setUser[idSocket]->idProcess = idProcess;
}

void CUserList::BroadcastMsg(CNetMsg* pMsg, CPlayer* pExcludeSender )
{
	CHECK(pMsg);

	for(int i = 0; i < m_setUser.size(); i++)
	{
		CPlayer* pPlayer = m_setUser[i];
		if(pPlayer && (!pExcludeSender || pExcludeSender->GetID() != pPlayer->GetID()))
			pPlayer->SendMsg(pMsg);
	}

	AGENT_SET::Iterator pAgent = m_setAgent->NewEnum();
	while(pAgent.Next())
	{
		if(pAgent && (!pExcludeSender || pExcludeSender->GetID() != pAgent->GetID()))
		{
			pAgent->SendMsg(pMsg);
			return;
		}
	}
}

void CUserList::BroadcastMsg(LPCTSTR szMsg, CPlayer* pExcludeSender , LPCTSTR pszEmotion, DWORD dwColor, int nAttribute)
{
	CHECK(szMsg);

	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, (char*)szMsg, (char*)pszEmotion, dwColor, nAttribute))
		BroadcastMsg(&msg, pExcludeSender);
}

void CUserList::DelAllAgent()
{
	AGENT_SET::Iterator pAgent	= m_setAgent->NewEnum();
	while(pAgent.Next())
		m_setAgent->DelObj(pAgent);
}

void CUserList::RemovePendingLogin(SOCKET_ID idSocket)
{
	for(PENDINGLOGIN_SET::iterator it = m_setPendingLogin.begin(); it != m_setPendingLogin.end(); it++)
	{
		LOGIN_INFO* pInfo = *it;
		if(pInfo && pInfo->idSocket == idSocket)
		{
			delete pInfo;
			m_setPendingLogin.erase(it);
			return;
		}
	}
}

void CUserList::PostMapGroup10021(CPlayer* pPlayer, DWORD dwData)
{
	CHECK(pPlayer);

	OBJID	setData[2];
	setData[0]	= pPlayer->GetID();
	setData[1]	= dwData;
	GameWorld()->GetMsgPort()->Send(pPlayer->idProcess, MAPGROUP_FEECMD100, STRUCT_TYPE(setData), setData);
}

void CUserList::PostMapGroup10023(CPlayer* pPlayer, DWORD dwData)
{
	CHECK(pPlayer);

	OBJID	setData[2];
	setData[0]	= pPlayer->GetID();
	setData[1]	= dwData;
	GameWorld()->GetMsgPort()->Send(pPlayer->idProcess, MAPGROUP_FEECMD101, STRUCT_TYPE(setData), setData);
}

void CUserList::PostMapGroup10024(const void* pBuf, int nSize)
{
	IMessagePort* pPort = GameWorld()->GetMsgPort();
	IF_OK(pPort)
		pPort->Send(MSGPORT_MAPGROUP_FIRST, MAPGROUP_FEECMD104, BUFFER_TYPE(nSize), pBuf);
}

void CUserList::PostMapGroup10027(const void* pInfo, int nSize)
{
	CHECK(pInfo);

	IMessagePort* pPort = GameWorld()->GetMsgPort();
	IF_OK(pPort)
		pPort->Send(MSGPORT_MAPGROUP_FIRST, MAPGROUP_FEECMD111, BUFFER_TYPE(nSize), pInfo);
}

DWORD CUserList::GetPlayerData(SOCKET_ID idSocket)
{
	if(idSocket >= 0 && idSocket < m_setUser.size() && m_setUser[idSocket])
		return m_setUser[idSocket]->m_idAccount;
	return 0;
}

struct LOGINRECORD
{
	int			nType;
	DWORD		dwData;
	int			nTime;
};
typedef	map<OBJID, LOGINRECORD>	LOGINRECORD_SET;
static LOGINRECORD_SET	s_mapLoginRecord;

void CUserList::SetLoginRecord(OBJID idKey, DWORD dwData1, DWORD dwData2, DWORD dwData3)
{
	LOGINRECORD&	rec = s_mapLoginRecord[idKey];
	rec.nType	= dwData1;
	rec.dwData	= dwData2;
	rec.nTime	= dwData3;
}

void CUserList::ProcessLoginRecord(OBJID idKey, SOCKET_ID idSocket)
{
	CPlayer* pPlayer = GetPlayerBySocket(idSocket);
	if(pPlayer)
	{
		LOGINRECORD_SET::iterator it = s_mapLoginRecord.find(idKey);
		if(it != s_mapLoginRecord.end())
		{
			if(it->second.nType != 3)
			{
				struct { int nAmount; OBJID idUser; int nType; DWORD dwData; int nTime; } st;
				st.nAmount	= 1;
				st.idUser	= pPlayer->GetID();
				st.nType	= it->second.nType;
				st.dwData	= it->second.dwData;
				st.nTime	= it->second.nTime;
				PostMapGroup10024(&st, sizeof(st));
			}
			s_mapLoginRecord.erase(it);
			return;
		}

		PENDINGMAPGROUP_SET::iterator it2 = m_mapPendingMapGroup.find(idKey);
		if(it2 != m_mapPendingMapGroup.end())
		{
			it2->second.dwData1	= pPlayer->GetID();
			PostMapGroup10027(&it2->second, sizeof(PENDING_MAPGROUP));
			m_mapPendingMapGroup.erase(it2);
		}
		return;
	}
	else
		ErasePendingMapGroup(idKey);
}

bool CUserList::CanResume(OBJID idAccount, RESUME_INFO* pInfo)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id = %u && type=0 LIMIT 1", _TBL_USER, idAccount);
	IRecordset* pUser = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL);
	if(pUser && pUser->RecordCount() > 0)
	{
		pUser->Release();
		return false;
	}

	sprintf(szSQL, "SELECT id, account_id, level, profession, name, last_login FROM %s WHERE account_id = %u && type=0 ORDER BY last_login DESC LIMIT 1", _TBL_DELUSER, idAccount);
	bool	bResume = false;
	IRecordset* pRes = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL);
	if(pRes && pRes->RecordCount() > 0)
	{
		DWORD	dwDate = pRes->LoadDWord("last_login") / 10000;
		if(::DateStampDiff(::TimeGet(TIME_MINUTE, 0) / 10000, dwDate) <= 30)
		{
			if(pInfo)
			{
				pInfo->idPlayer		= pRes->LoadDWord("id");
				pInfo->idAccount	= pRes->LoadDWord("account_id");
				pInfo->usLev		= pRes->LoadInt("level");
				pInfo->usProfession	= pRes->LoadInt("profession");
				pRes->LoadString(pInfo->szName, "name", _MAX_NAMESIZE);
			}
			bResume = true;
		}
	}
	if(pRes)
		pRes->Release();
	if(pUser)
		pUser->Release();
	return bResume;
}

bool CUserList::ResumePlayer(SOCKET_ID idSocket, OBJID idAccount)
{
	::SysLogSave("ResumePlayer", "prepare to resume idSocket[%d] idAccount[%d]", idSocket, idAccount);
	LOGIN_INFO	info;
	if(!GameWorld()->GetLoginInfo(idSocket, &info))
	{
		LOGERROR("ResumePlayer cannot find idSocket[%u] connect.", idSocket);
		return false;
	}
	if(info.idAccount != idAccount || info.idSocket != idSocket)
	{
		LOGERROR("ResumePlayer idSocket[%u] idAccount[%u] info.idAccount[%u]", idSocket, idAccount, info.idAccount);
		return false;
	}

	RESUME_INFO	infoResume;
	if(!CanResume(idAccount, &infoResume))
		return false;

	SQLBUF	szSQL;
	sprintf(szSQL, "INSERT INTO %s SELECT * FROM %s WHERE account_id=%u && type=0 ORDER BY last_login DESC LIMIT 1", _TBL_USER, _TBL_DELUSER, idAccount);
	CHECKF(GameWorld()->GetDatabase()->ExecuteSQL(szSQL));
	sprintf(szSQL, "DELETE FROM %s WHERE id=%u AND account_id=%u", _TBL_DELUSER, infoResume.idPlayer, idAccount);
	GameWorld()->GetDatabase()->ExecuteSQL(szSQL);
	sprintf(szSQL, "UPDATE %s SET amount=amount+1 WHERE leader_id=%u AND del_flag=0 LIMIT 1", _TBL_SYNDICATE, infoResume.idPlayer);
	GameWorld()->GetDatabase()->ExecuteSQL(szSQL);
	sprintf(szSQL, "UPDATE %s SET rank=1000 WHERE id=%u LIMIT 1", _TBL_SYNATTR, infoResume.idPlayer);
	GameWorld()->GetDatabase()->ExecuteSQL(szSQL);
	sprintf(szSQL, "UPDATE %s SET amount=amount+1 WHERE leader_id=%u AND del_flag=0 LIMIT 1", "cq_family", infoResume.idPlayer);
	GameWorld()->GetDatabase()->ExecuteSQL(szSQL);
	GameWorld()->DelLoginInfo(idSocket);
	{
		CMsgTalk msg;
		IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, REPLAY_OK_STR, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			GameWorld()->SendClientMsg(idSocket, &msg);
	}
	::SysLogSave("ResumePlayer", "prepare to login idSocket[%d] idAccount[%d]", info.idSocket, info.idAccount);

	LOGIN_INFO* pInfo = new LOGIN_INFO;
	CHECKF(pInfo);
	pInfo->idAccount	= info.idAccount;
	pInfo->idSocket		= info.idSocket;
	SafeCopy(pInfo->szInfo, info.szInfo, _MAX_NAMESIZE);
	pInfo->nVipLevel	= info.nVipLevel;
	pInfo->nState		= info.nState;
	pInfo->dwIP			= info.dwIP;
	pInfo->dwData		= info.dwData;
	pInfo->ucType		= info.ucType;
	pInfo->tTimeOut.Startup(10);
	m_setPendingLogin.push_back(pInfo);
	return true;
}

int CUserList::CountRoles(OBJID idAccount)
{
	if(idAccount == ID_NONE)
		return 0;

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT COUNT(*) AS amount  FROM %s WHERE account_id = %u", _TBL_USER, idAccount);
	IRecordset* pRes = GameWorld()->GetDatabase()->CreateNewRecordset(szSQL);
	if(pRes && pRes->RecordCount() > 0)
	{
		int	nAmount = pRes->GetInt(0);
		pRes->Release();
		return nAmount;
	}
	if(pRes)
		pRes->Release();
	return 0;
}

void CUserList::SetPendingMapGroup(const PENDING_MAPGROUP* pInfo)
{
	ErasePendingMapGroup(pInfo->idKey);
	m_mapPendingMapGroup.insert(PENDINGMAPGROUP_SET::value_type(pInfo->idKey, *pInfo));
}

void CUserList::ErasePendingMapGroup(OBJID idKey)
{
	PENDINGMAPGROUP_SET::iterator it = m_mapPendingMapGroup.find(idKey);
	if(it != m_mapPendingMapGroup.end())
		m_mapPendingMapGroup.erase(it);
}
