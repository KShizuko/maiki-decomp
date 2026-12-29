#include "LeaveWord.h"
#include "AllMsg.h"
#include "I_mydb.h"
#include "MapGroup.h"
#include "TimeOut.h"
#include "UserManager.h"
#include "ContactPerson.h"
#include "VariableSet.h"
MYHEAP_IMPLEMENTATION(CLeaveWord,s_heap)
CLeaveWord::CLeaveWord()
{
	m_idLastMsg		= 0;
}

CLeaveWord::~CLeaveWord()
{
}

void GetTimeStamp(char* pBuf15, time_t tTime = 0)
{
	ASSERT(pBuf15);

	if(!tTime)
		tTime	= time(NULL);
	tm*	pTm		= localtime(&tTime);
	if(pTm)
	{
		sprintf(pBuf15, "%04d%02d%02d%02d%02d%02d",
				pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
	}
}

bool CLeaveWord::Create(PROCESS_ID idProcess)
{
	m_idProcess = idProcess;

	char	szSQL[1024];

	time_t	tDelTime = time(NULL);
	tDelTime -= DELETE_LEAVEWORD_DAYS * 86400;
	char	szDelTime[_MAX_NAMESIZE];
	GetTimeStamp(szDelTime, tDelTime);
	sprintf(szSQL, "DELETE FROM %s WHERE time < %s", _TBL_LEAVEWORD, szDelTime);
	g_db.ExecuteSQL(szSQL);

	m_idLastMsg	= 0;
	sprintf(szSQL, "SELECT MAX(id) as max_id FROM %s", _TBL_LEAVEWORD);
	IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
	if(pRes)
	{
		m_idLastMsg = pRes->GetInt(0);
		pRes->Release();
	}

	return DeleteOldSysWords();
}

bool CLeaveWord::InsertWords(LPCTSTR szSender, LPCTSTR szRecvUser, LPCTSTR szWords, DWORD dwLookface)
{
	if(!szSender || strlen(szSender) == 0)
		return false;
	if(!szRecvUser || strlen(szRecvUser) == 0)
		return false;
	if(!szWords || strlen(szWords) == 0)
		return false;

	CHECKF(!UserManager()->GetUser(szRecvUser));

	char	szTime[_MAX_NAMESIZE] = "00000000000000";
	GetTimeStamp(szTime);

	char	szSQL[1024];
	sprintf(szSQL, "INSERT %s SET user_name='%s', send_name='%s', time='%s', words='%s', lookface='%u'",
			_TBL_LEAVEWORD,
			szRecvUser, szSender, szTime, szWords, dwLookface);
	return g_db.ExecuteSQL(szSQL);
}

int CLeaveWord::InsertUserWords(CUser* pSender, LPCTSTR szRecvUser, LPCTSTR szWords)
{
	CHECKF(pSender);

	bool bOnline = (UserManager()->GetUser(szRecvUser) != NULL);
	CFriend* pFriend = pSender->GetFriend(szRecvUser);
	if(pFriend)
	{
		ASSERT(!bOnline);
		if(!pFriend->IsLeaveWordEnable())
		{
			pSender->SendSysMsg("Messages must be at least %d minutes apart. Failed to leave message.", LEAVEWORD_INTERVAL_MINS);
			return 0;
		}

		InsertWords(pSender->GetName(), szRecvUser, szWords, 0);
		pSender->SendSysMsg(STR_MSG_SENT);
		return 1;
	}

	OBJID idContact = pSender->QueryContactPerson()->FindByName(szRecvUser);
	if(idContact)
	{
		ASSERT(!bOnline);
		if(!pSender->QueryContactPerson()->IsLeaveWordEnable(idContact))
		{
			pSender->SendSysMsg("Messages must be at least %d minutes apart. Failed to leave message.", LEAVEWORD_INTERVAL_MINS);
			return 0;
		}

		InsertWords(pSender->GetName(), szRecvUser, szWords, 0);
		pSender->SendSysMsg(STR_MSG_SENT);
		return 1;
	}

	CPartner* pPartner = NULL;
	CBizPartner* pBizPartner = pSender->QueryBizPartner();
	if(pBizPartner)
		pPartner = pBizPartner->FindPartnerByName(szRecvUser);
	if(pPartner)
	{
		ASSERT(!bOnline);
		if(!pPartner->IsLeaveWordEnable())
		{
			pSender->SendSysMsg("Messages must be at least %d minutes apart. Failed to leave message.", LEAVEWORD_INTERVAL_MINS);
			return 0;
		}

		InsertWords(pSender->GetName(), szRecvUser, szWords, 0);
		pSender->SendSysMsg(STR_MSG_SENT);
		return 1;
	}

	if(bOnline)
		return 2;

	if(pSender->GetLev() < 50)
		return 0;

	int nCount = VariableSet()->GetCoolDown(pSender->GetID(), 3);
	if(pSender->GetVipLevel() < 4 && nCount >= 5)
	{
		pSender->SendSysMsg("You have already left 5 messages today; unable to leave more.");
		return 0;
	}

	if(!pSender->IsLeaveWordEnable())
	{
		pSender->SendSysMsg("Messages must be at least %d minutes apart. Failed to leave message.", LEAVEWORD_INTERVAL_MINS);
		return 0;
	}

	InsertWords(pSender->GetName(), szRecvUser, szWords, pSender->GetLookFace());
	VariableSet()->AddCoolDown(pSender->GetID(), 3, 1);
	pSender->SendSysMsg(STR_MSG_SENT);
	return 1;
}

bool CLeaveWord::ShowWords(CUser* pUser, int nMaxNum )
{
	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE user_name='%s' ORDER BY id LIMIT %d", _TBL_LEAVEWORD, pUser->GetName(), nMaxNum);
	IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
	{
		pUser->SetLeaveWord(false);
		return false;
	}

	for(int i = 0; i < pRes->RecordCount(); i++)
	{
		char	szSender[_MAX_NAMESIZE];
		char	szRecvUser[_MAX_NAMESIZE];
		char	szTime[_MAX_NAMESIZE];
		char	szWords[_MAX_WORDSSIZE];
		SafeCopy(szSender, pRes->GetStr(LEAVEWORDDATA_SENDER), _MAX_NAMESIZE);
		SafeCopy(szRecvUser, pRes->GetStr(LEAVEWORDDATA_USER), _MAX_NAMESIZE);
		SafeCopy(szTime, pRes->GetStr(LEAVEWORDDATA_TIME), _MAX_NAMESIZE);
		SafeCopy(szWords, pRes->GetStr(LEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);
		int		nLookface = pRes->GetInt(LEAVEWORDDATA_LOOKFACE);

		CMsgTalk	msg;
		if(msg.Create(szSender, szRecvUser, szWords, szTime, 0, _TXTATR_LEAVEWORD, _TXT_NORMAL, nLookface))
			pUser->SendMsg(&msg);

		OBJID	idMsg = pRes->GetInt(LEAVEWORDDATA_ID);
		sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_LEAVEWORD, idMsg);
		g_db.ExecuteSQL(szSQL);

		pRes->MoveNext();
	}

	pRes->Release();
	return true;
}

void CLeaveWord::OnTimer(DWORD tCurr)
{
	if(!m_tAutoFlush.ToNextTime(SECS_PER_AUTOFLUSH))
		return ;

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE id>%u ORDER BY id LIMIT %d", _TBL_LEAVEWORD, m_idLastMsg, NEW_WORDS_PER_MINUTE);
	IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			char	szRecvUser[_MAX_NAMESIZE];
			SafeCopy(szRecvUser, pRes->GetStr(LEAVEWORDDATA_USER), _MAX_NAMESIZE);

			CUserPtr pUser = g_UserManager.GetUser(szRecvUser);
			if(pUser && !pUser->IsMoreLeaveWord())
			{
				char	szSender[_MAX_NAMESIZE];
				char	szTime[_MAX_NAMESIZE];
				char	szWords[_MAX_WORDSSIZE];
				SafeCopy(szSender, pRes->GetStr(LEAVEWORDDATA_SENDER), _MAX_NAMESIZE);
				SafeCopy(szTime, pRes->GetStr(LEAVEWORDDATA_TIME), _MAX_NAMESIZE);
				SafeCopy(szWords, pRes->GetStr(LEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);
				int		nLookface = pRes->GetInt(LEAVEWORDDATA_LOOKFACE);

				CMsgTalk	msg;
				if(msg.Create(szSender, pUser->GetName(), szWords, szTime, 0, _TXTATR_LEAVEWORD, _TXT_NORMAL, nLookface))
					pUser->SendMsg(&msg);
				pUser->SetLeaveWord(true);

				OBJID	idMsg = pRes->GetInt(LEAVEWORDDATA_ID);
				sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_LEAVEWORD, idMsg);
				g_db.ExecuteSQL(szSQL);
			}

			pRes->MoveNext();
		}

		pRes->Release();
	}
}

bool CLeaveWord::DeleteOldSysWords()
{
	char	szSQL[1024];
	sprintf(szSQL, "DELETE FROM %s WHERE time < %u", "cq_sys_leaveword", ::TimeGet(TIME_MINUTE, -DELETE_LEAVEWORD_DAYS * 86400));
	g_db.ExecuteSQL(szSQL);
	return true;
}

bool CLeaveWord::InsertSysWords(LPCTSTR szSender, LPCTSTR szRecvUser, OBJID idRecvUser, LPCTSTR szWords, int nType, OBJID idItem)
{
	if(!szSender || strlen(szSender) == 0)
		return false;
	if(idRecvUser == ID_NONE && (!szRecvUser || strlen(szRecvUser) == 0))
		return false;
	if(!szWords || strlen(szWords) == 0)
		return false;

	char	szSQL[1024];
	sprintf(szSQL, "INSERT INTO %s SET type=%d, user_name='%s', user_id=%u, send_name='%s', time=%u, words='%s', item_id=%u",
			"cq_sys_leaveword",
			nType, szRecvUser, idRecvUser, szSender, ::TimeGet(TIME_MINUTE), szWords, idItem);
	return g_db.ExecuteSQL(szSQL);
}

void CLeaveWord::ShowSysWords(CUser* pUser)
{
	CHECK(pUser);

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE (user_name='%s' OR user_id=%u) AND type<>%d ORDER BY id LIMIT 1", "cq_sys_leaveword", pUser->GetName(), pUser->GetID(), SYSLEAVEWORD_TYPE_GETBACK);
	IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return;

	for(int i = 0; i < pRes->RecordCount(); i++)
	{
		char	szSender[_MAX_NAMESIZE];
		char	szTime[_MAX_NAMESIZE];
		char	szWords[_MAX_WORDSSIZE];
		SafeCopy(szSender, pRes->GetStr(SYSLEAVEWORDDATA_SENDER), _MAX_NAMESIZE);
		sprintf(szTime, "%u", pRes->GetInt(SYSLEAVEWORDDATA_TIME));
		SafeCopy(szWords, pRes->GetStr(SYSLEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);
		int		nType = pRes->GetInt(SYSLEAVEWORDDATA_TYPE);

		CMsgTalk	msg;
		IF_OK(msg.Create(szSender, pUser->GetName(), szWords, szTime, 0, _TXTATR_SYS_LEAVEWORD, _TXT_NORMAL, nType))
			pUser->SendMsg(&msg);

		OBJID	idMsg = pRes->GetInt(SYSLEAVEWORDDATA_ID);
		sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", "cq_sys_leaveword", idMsg);
		g_db.ExecuteSQL(szSQL);

		pRes->MoveNext();
	}

	pRes->Release();
}
void CLeaveWord::ShowGetBackWords(CUser* pUser, OBJID idItem)
{
	CHECK(pUser);

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE (user_name='%s' OR user_id=%u) AND type=%d AND item_id=%u ORDER BY id LIMIT 1", "cq_sys_leaveword", pUser->GetName(), pUser->GetID(), SYSLEAVEWORD_TYPE_GETBACK, idItem);
	IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return;

	for(int i = 0; i < pRes->RecordCount(); i++)
	{
		char	szSender[_MAX_NAMESIZE];
		char	szTime[_MAX_NAMESIZE];
		char	szWords[_MAX_WORDSSIZE];
		SafeCopy(szSender, pRes->GetStr(SYSLEAVEWORDDATA_SENDER), _MAX_NAMESIZE);
		sprintf(szTime, "%u", pRes->GetInt(SYSLEAVEWORDDATA_TIME));
		SafeCopy(szWords, pRes->GetStr(SYSLEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);

		CMsgTalk	msg;
		IF_OK(msg.Create(szSender, pUser->GetName(), szWords, szTime, 0, _TXTATR_SYS_LEAVEWORD, _TXT_NORMAL, SYSLEAVEWORD_TYPE_GETBACK))
			pUser->SendMsg(&msg);

		OBJID	idMsg = pRes->GetInt(SYSLEAVEWORDDATA_ID);
		sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", "cq_sys_leaveword", idMsg);
		g_db.ExecuteSQL(szSQL);

		pRes->MoveNext();
	}

	pRes->Release();
}
