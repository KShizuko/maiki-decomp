#include "MessagePublish.h"
#include "AllMsg.h"
#include "MsgMessageList.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "GameConfig.h"
#include "User.h"
char	szAdQueueTable[]	= "cq_ad_queue";
CMessagePublish::CMessagePublish()
{
	m_tBroadcast.Startup(MESSAGE_INTERVAL_SECS);
	m_tPart3.Startup(MESSAGE_INTERVAL_SECS);
}
CMessagePublish::~CMessagePublish()
{
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(; it != m_setMessage.end(); it++)
	{
		CMessageData* pData = *it;
		if(pData)
			pData->Release();
	}
	m_setMessage.clear();
}
bool CMessagePublish::Create(IDatabase* pDb, PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;
	MESSAGE_SET	setTemp;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_ad_queue");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return true;

	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		CMessageData* pData = CMessageData::CreateNew();
		IF_OK(pData && pData->Create(pRes))
			setTemp.push_back(pData);
		pRes->MoveNext();
	}

	if(setTemp.empty())
		return true;
	CMessageData* pFirst = setTemp.front();
	m_setMessage.push_back(pFirst);
	setTemp.erase(setTemp.begin());
	OBJID	idHead		= pFirst->GetID();
	OBJID	idTailNext	= pFirst->GetInt(MESSAGE_NextId);
	MESSAGE_SET::iterator it = setTemp.begin();
	while(it != setTemp.end())
	{
		CMessageData* pData = *it;
		if(pData && (OBJID)pData->GetInt(MESSAGE_NextId) == idHead)
		{
			idHead	= pData->GetID();
			m_setMessage.push_front(pData);
			setTemp.erase(it);
			it = setTemp.begin();
		}
		else if(pData && pData->GetID() == idTailNext)
		{
			idTailNext	= pData->GetInt(MESSAGE_NextId);
			m_setMessage.push_back(pData);
			setTemp.erase(it);
			it = setTemp.begin();
		}
		else
			it++;
	}
	return true;
}

bool CMessagePublish::CanPublish(CUser* pUser)
{
	CHECKF(pUser);

	int nCount = 0;
	OBJID idUser = pUser->GetID();
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(; it != m_setMessage.end(); it++)
	{
		CMessageData* pData = *it;
		if(pData && (OBJID)pData->GetInt(MESSAGE_UserId) == idUser)
		{
			if(++nCount >= MESSAGE_MAX_PER_USER)
			{
				pUser->SendMessageBox("You already have 5 messages waiting to be posted. Please try again later.");
				return false;
			}
		}
	}
	return true;
}

bool CMessagePublish::CheckMessage(LPCTSTR szMessage)
{
	CHECKF(strlen(szMessage) < _MAX_MSG_DB_LEN);

	const char* pBegin	= strstr(szMessage, "$[");
	const char* pEnd	= strstr(szMessage, "]$");
	int nLen = strlen(szMessage);
	if(pBegin && pEnd && pBegin - szMessage < pEnd - szMessage)
	{
		char szLink[_MAX_MSG_DB_LEN];
		memset(szLink, 0, sizeof(szLink));
		char szWord[_MAX_MSG_DB_LEN];
		memset(szWord, 0, sizeof(szWord));
		strncpy(szLink, pBegin, pEnd - pBegin);
		if(4 == sscanf(szLink, "%s %s %s %s", szWord, szWord, szWord, szWord))
			nLen = nLen - (pEnd - pBegin) + strlen(szWord) - 2;
	}
	CHECKF(nLen < _MAX_MSG_SEND_LEN);
	return true;
}

#define	STR_GM_MESSAGE_USERNAME		"Service001[GM]"
const CONFIGDATA	CFGDATA_DESC	= CONFIGDATA_DESC;
extern CUser*	QueryAdWatchUser();
bool CMessagePublish::Publish(CUser* pUser, LPCTSTR szMessage)
{
	CHECKF(CheckMessage(szMessage));

	if(m_tPart3.ToNextTime() && m_setMessage.empty())
	{
		CMsgTalk msg;
		IF_OK(msg.Create(pUser->GetName(), ALLUSERS_NAME, szMessage, NULL, 0xffffff, _TXTATR_WORLD_AD))
			RoleManager()->BroadcastMapGroupMsg(&msg);
		m_tBroadcast.Startup(MESSAGE_INTERVAL_SECS);
		char szSQL[1024];
		sprintf(szSQL, "INSERT INTO %s set user_id=%u, user_name='%s', publish_time=%d, addition=%u, words='%s'",
					"cq_ad_log", pUser->GetID(), pUser->GetName(), TimeGet(TIME_SECOND), 0, szMessage);
		Database()->ExecuteSQL(szSQL, true);
		return true;
	}

	CMessageData* pData = CMessageData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(MESSAGE_UserId, pUser->GetID());
		pData->SetStr(MESSAGE_UserName, pUser->GetName(), _MAX_NAMESIZE);
		pData->SetInt(MESSAGE_CreateTime, TimeGet(TIME_SECOND));
		pData->SetStr(MESSAGE_Words, szMessage, _MAX_MSG_SEND_LEN);
		pData->InsertRecord();
		if(!m_setMessage.empty())
		{
			CMessageData* pLast = m_setMessage.back();
			if(pLast)
			{
				pLast->SetInt(MESSAGE_NextId, pData->GetID());
				pLast->Update();
			}
		}
		m_setMessage.push_back(pData);

		char szText[1024];
		sprintf(szText, "Magic Pigeon message accepted; your message is number %d in the queue.", m_setMessage.size());
		CMsgTalk msg;
		IF_OK(msg.Create(_TXTATR_MESSAGEBOX, szText))
			pUser->SendMsg(&msg);

		if(QueryAdWatchUser())
		{
			char szBuf[1024];
			sprintf(szBuf, "%s %s", pUser->GetName(), szMessage);
			CMsgName	msgName;
			if(msgName.Create(32, szBuf, pData->GetID()))
				QueryAdWatchUser()->SendMsg(&msgName);
		}
		return true;
	}
	return false;
}

int CMessagePublish::Promote(OBJID idMsg, int nSteps)
{
	MESSAGE_SET::iterator it = m_setMessage.begin();
	CMessageData* pData = NULL;
	int nIdx = 0;
	for(; it != m_setMessage.end(); it++, nIdx++)
	{
		pData = *it;
		if(pData && pData->GetID() == idMsg)
			break;
	}
	if(it == m_setMessage.end())
		return -1;

	int nPos = std::distance(m_setMessage.begin(), it);
	int nMove = (nSteps >= MESSAGE_PROMOTE_TOP) ? nPos : (nPos < nSteps ? nPos : nSteps);
	if(nMove == 0)
		return -2;
	MESSAGE_SET::iterator itNew = it;
	for(int i = 0; i < nMove; i++)
		itNew--;
	int nNewPos = nIdx - nMove;
	if(nNewPos <= 0)
		nNewPos = 0;

	pData->SetInt(MESSAGE_Addition, pData->GetInt(MESSAGE_Addition) + nSteps);
	MESSAGE_SET::iterator itPrev = it;
	itPrev--;
	CMessageData* pPrev = *itPrev;
	if(pPrev)
	{
		pPrev->SetInt(MESSAGE_NextId, pData->GetInt(MESSAGE_NextId));
		pPrev->Update();
	}
	m_setMessage.erase(it);
	if(itNew != m_setMessage.begin())
	{
		MESSAGE_SET::iterator itBefore = itNew;
		itBefore--;
		CMessageData* pBefore = *itBefore;
		if(pBefore)
		{
			pBefore->SetInt(MESSAGE_NextId, pData->GetID());
			pBefore->Update();
		}
	}
	MESSAGE_SET::iterator itIns = m_setMessage.insert(itNew, pData);
	itIns++;
	if(itIns != m_setMessage.end())
	{
		CMessageData* pNext = *itIns;
		if(pNext)
		{
			pData->SetInt(MESSAGE_NextId, pNext->GetID());
		}
	}
	pData->Update();	return nNewPos;
}

void CMessagePublish::Remove(OBJID idMsg)
{
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(; it != m_setMessage.end(); it++)
	{
		CMessageData* pData = *it;
		if(pData && pData->GetID() == idMsg)
		{
			if(it != m_setMessage.begin())
			{
				MESSAGE_SET::iterator itPrev = it;
				itPrev--;
				CMessageData* pPrev = *itPrev;
				if(pPrev)
				{
					pPrev->SetInt(MESSAGE_NextId, pData->GetInt(MESSAGE_NextId));
					pPrev->Update();
				}
			}
			NotifyRemoved(pData->GetInt(MESSAGE_UserId));
			pData->DeleteRecord();
			pData->Release();
			m_setMessage.erase(it);

			if(m_setMessage.size() == 0)
			{
				CConfigData* pData = ConfigSet()->QueryConfig(CONFIGTYPE_GM_MESSAGE + ::RandGet(5));
				if(!pData)
					pData = ConfigSet()->QueryConfig(CONFIGTYPE_GM_MESSAGE);
				if(pData)
				{
					CMsgTalk msg;
					IF_OK(msg.Create( STR_GM_MESSAGE_USERNAME, ALLUSERS_NAME, pData->GetStr(CFGDATA_DESC), NULL, 0xffffff, _TXTATR_WORLD_AD))
						RoleManager()->BroadcastMapGroupMsg(&msg);
				}
			}
			return;
		}
	}
}

void CMessagePublish::NotifyRemoved(OBJID idUser)
{
	CUser* pUser = UserManager()->GetUser(idUser);
	if(pUser)
		pUser->SendSysMsg("Your Magic Pigeon message held illegal content and was deleted.");
}

bool CMessagePublish::OnTimer()
{
	if(m_tBroadcast.ToNextTime() && !m_setMessage.empty())
	{
		CMessageData* pData = m_setMessage.front();
		if(pData)
		{
			CMsgTalk msg;
			IF_OK(msg.Create(pData->GetStr(MESSAGE_UserName), ALLUSERS_NAME, pData->GetStr(MESSAGE_Words), NULL, 0xffffff, _TXTATR_WORLD_AD))
				RoleManager()->BroadcastMapGroupMsg(&msg);
			m_tPart3.Startup(MESSAGE_INTERVAL_SECS);
			char szSQL[1024];
			sprintf(szSQL, "INSERT INTO %s set user_id=%u, user_name='%s', publish_time=%d, addition=%u, words='%s'",
						"cq_ad_log", pData->GetInt(MESSAGE_UserId), pData->GetStr(MESSAGE_UserName), TimeGet(TIME_SECOND),
						pData->GetInt(MESSAGE_Addition), pData->GetStr(MESSAGE_Words));
			Database()->ExecuteSQL(szSQL, true);
			pData->DeleteRecord();
			pData->Release();
		}
		m_setMessage.erase(m_setMessage.begin());
	}
	return true;
}

void CMessagePublish::List(CUser* pUser, int nPageNo)
{
	CHECK(nPageNo > 0);

	int nSize = m_setMessage.size();
	int nMax = nPageNo * MESSAGE_PER_PAGE;
	if(nMax - MESSAGE_PER_PAGE > nSize)
		return;

	CMsgMessageList msg0, msg1;
	msg0.Create(nPageNo, 0);
	msg1.Create(nPageNo, 1);
	int nCount = 0;
	LOGDUMP("-------- querylist start -------\n");
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(int i = 0; it != m_setMessage.end() && i < nMax; it++, i++)
	{
		if(nMax - MESSAGE_PER_PAGE > i)
			continue;
		CMessageData* pData = *it;
		if(!pData)
			continue;
		MESSAGELIST_INFO info;	memset(&info, 0, sizeof(info));
		info.idMsg		= pData->GetID();
		info.dwIndex	= i + 1;
		info.idUser		= pData->GetInt(MESSAGE_UserId);
		SafeCopy(info.szName, pData->GetStr(MESSAGE_UserName), _MAX_NAMESIZE);
		info.dwAddition	= pData->GetInt(MESSAGE_Addition);
		SafeCopy(info.szWords, pData->GetStr(MESSAGE_Words), _MAX_MSG_SEND_LEN);
		if(nCount <= MESSAGE_PART0_LAST)
		{
			msg0.Append(&info);
			nCount++;
			LOGDUMP("1: no:%d id%d idUser:%d szWords[%s]\n", i, info.idMsg, info.idUser, info.szWords);
		}
		else
		{
			msg1.Append(&info);
			LOGDUMP("2: no:%d id%d idUser:%d szWords[%s]\n", i, info.idMsg, info.idUser, info.szWords);
		}
	}
	if(nCount > 0 || nPageNo == 1)
	{
		pUser->SendMsg(&msg0);
		pUser->SendMsg(&msg1);
	}
	LOGDUMP("-------- querylist end -------\n");
}

void CMessagePublish::ListMine(CUser* pUser, int nPageNo)
{
	CHECK(nPageNo > 0);

	int nSize = m_setMessage.size();
	int nMax = nPageNo * MESSAGE_PER_PAGE;
	if(nMax - MESSAGE_PER_PAGE > nSize)
		return;

	CMsgMessageList msg0, msg1;
	msg0.Create(nPageNo, 0);
	msg1.Create(nPageNo, 1);
	int nCount = 0;
	OBJID idUser = pUser->GetID();
	typedef std::vector<std::pair<int, CMessageData*> >	MINE_SET;
	MINE_SET setMine;
	int nNo = 1;
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(; it != m_setMessage.end(); it++, nNo++)
	{
		CMessageData* pData = *it;
		if(pData && (OBJID)pData->GetInt(MESSAGE_UserId) == idUser)
			setMine.push_back(MINE_SET::value_type(nNo, pData));
	}
	LOGDUMP("-------- querylist my start -------\n");
	for(int i = 0; i < setMine.size(); i++)
	{
		if(i >= nMax)
			break;
		if(nMax - MESSAGE_PER_PAGE > i)
			continue;
		CMessageData* pData = setMine[i].second;
		int nIndex = setMine[i].first;
		if(!pData)
			continue;
		MESSAGELIST_INFO info;	memset(&info, 0, sizeof(info));
		info.idMsg		= pData->GetID();
		info.dwIndex	= nIndex;
		info.idUser		= pData->GetInt(MESSAGE_UserId);
		SafeCopy(info.szName, pData->GetStr(MESSAGE_UserName), _MAX_NAMESIZE);
		info.dwAddition	= pData->GetInt(MESSAGE_Addition);
		SafeCopy(info.szWords, pData->GetStr(MESSAGE_Words), _MAX_MSG_SEND_LEN);
		if(nCount <= MESSAGE_PART0_LAST)
		{
			msg0.Append(&info);
			nCount++;
			LOGDUMP("1: no:%d id%d idUser:%d szWords[%s]\n", nIndex, info.idMsg, info.idUser, info.szWords);
		}
		else
		{
			msg1.Append(&info);
			LOGDUMP("2: no:%d id%d idUser:%d szWords[%s]\n", nIndex, info.idMsg, info.idUser, info.szWords);
		}
	}
	if(nCount > 0 || nPageNo == 1)
	{
		pUser->SendMsg(&msg0);
		pUser->SendMsg(&msg1);
	}
	LOGDUMP("-------- querylist my end -------\n");
}

void CMessagePublish::ListPageOf(CUser* pUser, OBJID idMsg)
{
	CHECK(pUser);

	int nIdx = 0;
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(; it != m_setMessage.end(); it++, nIdx++)
	{
		CMessageData* pData = *it;
		if(pData && pData->GetID() == idMsg)
		{
			List(pUser, nIdx / MESSAGE_PER_PAGE + 1);
			return;
		}
	}
}

void CMessagePublish::Dump()
{
	LOGDUMP("-------- message start -------\n");
	MESSAGE_SET::iterator it = m_setMessage.begin();
	for(; it != m_setMessage.end(); it++)
	{
		CMessageData* pData = *it;
		if(pData)
			LOGDUMP("id:%d name:%s words:%s nextid:%d\n", pData->GetID(), pData->GetStr(MESSAGE_UserName), pData->GetStr(MESSAGE_Words), pData->GetInt(MESSAGE_NextId));
	}
	LOGDUMP("-------- message end -------\n");
}

BOOL IsMessageLevel(int nLevel)
{
	if(nLevel > 0 && nLevel <= 7)
		return true;
	return false;
}
