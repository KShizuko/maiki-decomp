#include "QuizManager.h"
#include "MapGroup.h"
#include "QuizData.h"
#include "GameConfig.h"
#include "User.h"
#include "UserManager.h"
#include "GameAction.h"
#include "Network/MsgQuiz.h"
#include "ClusterMsg.h"
CQuizManager::CQuizManager()
{
	m_nState = m_nQuestionAmount = m_nPointPerAnswer = m_nQuestionCount = 0;	m_idQuestion = ID_NONE;	m_nRightAnswer = 0;
	m_tAdvert = 0;	m_nAdvertSec = 0;	m_usQuestionNo = 0;
	memset(&m_infoTopRecord, 0, sizeof(m_infoTopRecord));
}

CQuizManager::~CQuizManager()
{}

bool CQuizManager::Create()
{ return true; }

bool CQuizManager::StartQuiz(int nAdvertSec, int nAmount, int nPoint, int nCount, const int* pCond)
{
	m_nState			= 0;
	m_nQuestionAmount	= 0;
	m_nPointPerAnswer	= 0;
	m_nQuestionCount	= 0;
	m_idQuestion		= ID_NONE;
	m_nRightAnswer		= 0;
	ClearUserInfo();
	ClearAnswered();
	ClearSort();
	ClearExclude();

	if(nAmount <= 0 || nCount == 0 || nCount % 3 != 0)
		return false;
	if(!QuizDataSet()->BuildQuizTemp(nCount, pCond))
		return false;

	m_nQuestionAmount	= nAmount;
	m_nPointPerAnswer	= nPoint;

	CConfigData* pConfig = ConfigSet()->QueryConfig(QUIZ_TOPRECORD_CONFIG);
	if(pConfig)
	{
		m_infoTopRecord.idUser	= pConfig->GetInt(CONFIGDATA_DATA1);
		m_infoTopRecord.nPoint	= pConfig->GetInt(CONFIGDATA_DATA2);
		m_infoTopRecord.nSec	= pConfig->GetInt(CONFIGDATA_DATA3);
		LPCTSTR pszName = pConfig->GetStr(CONFIGDATA_STR);
		if(pszName)
			SafeCopy(m_infoTopRecord.szName, pszName, sizeof(m_infoTopRecord.szName));
	}

	if(nAdvertSec > 0)
	{
		CMsgQuiz	msgQuestion;
		IF_OK(msgQuestion.CreateHead(MSGQUIZ_AdvertStart))
		{
			char	szMsg[512];
			int ret = _snprintf(szMsg, 511, "%d %d %d", nAdvertSec, nAmount*30, m_nQuestionAmount);
			IF_OK(ret > 0)
			{
				CHECKF(msgQuestion.AppendStr(szMsg, 1));
				Broadcast(&msgQuestion, false);
			}
		}
		m_nAdvertSec	= nAdvertSec;	m_nState	= 1;
		m_tAdvert		= ::TimeGet(TIME_SECOND);
		m_usQuestionNo	= 0;
		return true;
	}

	m_nState		= 2;
	char	szHistory[1024];
	sprintf(szHistory, "%s %d %d", m_infoTopRecord.szName, m_infoTopRecord.nPoint, m_infoTopRecord.nSec);
	CMsgQuiz	msgStart;
	IF_OK(msgStart.CreateHead(MSGQUIZ_START))
	{
		IF_OK(msgStart.AppendStr(szHistory, 1))
			UserManager()->BroadcastMsg(&msgStart);
	}
	m_usQuestionNo	= 0;
	return true;
}

void CQuizManager::SendScoreToAll()
{
	CMsgQuiz	msgScore;
	int nLoop = 0;
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		DEAD_LOOP_BREAK(nLoop, 10000)
		OBJID idUser = pUser->GetID();
		if(!pUser || IsExcluded(idUser))
			continue;
		QUIZ_INFO* pInfo = QueryUserInfo(idUser);
		if(!pInfo)		continue;
		CHECK(msgScore.CreateHead(MSGQUIZ_SCORE, pInfo->nPoint, pInfo->nSec, GetUserSort(idUser)));
		pUser->SendMsg(&msgScore);
	}
}

void CQuizManager::Broadcast(CNetMsg* pMsg, bool bReset)
{
	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));
	int nLoop = 0;
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		DEAD_LOOP_BREAK(nLoop, 10000)
		if(!pUser || IsExcluded(pUser->GetID()))
			continue;
		msgCluster.AddSocket(pUser->GetSocketID());
		if(bReset)
		{
			pUser->SetQuizAward(0, false);
			pUser->ResetQuizNotice();
			pUser->SetQuizAnswered(0);
		}
	}
	msgCluster.Send();
}

int CQuizManager::RandPopAnswer(std::vector<ANSWER>* pSet, int* pbRight)
{
	int idx = ::RandGet(pSet->size(), false);
	*pbRight = 0;
	ANSWER& answer = (*pSet)[idx];
	if(answer.bRight)
		*pbRight = 1;
	int nColumn = answer.nColumn;

	int i = 0;
	for(std::vector<ANSWER>::iterator iter = pSet->begin(); iter != pSet->end(); iter++, i++)
	{
		if(i == idx)
		{
			pSet->erase(iter);
			return nColumn;
		}
	}
	return 0;
}

void CQuizManager::NextQuestion(OBJID* pidQuestion, int* pnRight)
{
	SendSortList();

	*pidQuestion	= ID_NONE;
	*pnRight		= 0;

	int nIndex = 0;
	CQuizData* pData = QuizDataSet()->RandQuizTemp(&nIndex);
	if(!pData)
		return;

	*pidQuestion	= pData->GetInt(QUIZDATA_ID_);
	*pnRight		= pData->GetInt(QUIZDATA_RESULT);
	QuizDataSet()->DelQuizTemp(nIndex);

	int setColumn[4] = { QUIZDATA_ANSWER1, QUIZDATA_ANSWER2, QUIZDATA_ANSWER3, QUIZDATA_ANSWER4 };
	std::vector<ANSWER> setAnswer;
	for(int i = 0; i < 4; i++)
	{
		ANSWER	answer;
		answer.nColumn	= setColumn[i];
		answer.bRight	= (*pnRight == i+1);
		setAnswer.push_back(answer);
	}

	int bRight = 0;
	int nAnswer1 = RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		*pnRight = 1;
	int nAnswer2 = RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		*pnRight = 2;
	int nAnswer3 = RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		*pnRight = 3;
	int nAnswer4 = RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		*pnRight = 4;

	m_usQuestionNo++;

	CMsgQuiz	msg;
	if(msg.CreateHead(MSGQUIZ_QUESTION, *pidQuestion))
	{
		char	szQuestion[512];
		char	szAnswer[256];
		int ret = _snprintf(szQuestion, 511, "%d %d %d %s", m_nQuestionAmount, QUIZ_QUESTION_SECS, m_usQuestionNo, pData->GetStr(QUIZDATA_QUESTION));
		int ret2 = _snprintf(szAnswer, 255, "%s %s %s %s", pData->GetStr((QUIZDATA)nAnswer1), pData->GetStr((QUIZDATA)nAnswer2), pData->GetStr((QUIZDATA)nAnswer3), pData->GetStr((QUIZDATA)nAnswer4));
		IF_OK(ret > 0 && ret2 > 0)
		{
			int nLen	= strlen(szQuestion);
			int nLen2	= strlen(szAnswer);
			QuizCodeQuestion(szQuestion, nLen);
			QuizCodeAnswer(szAnswer, nLen2);
			bool bOk = msg.AppendBuf(szQuestion, nLen);
			bool bOk2 = msg.AppendBuf2(szAnswer, nLen2);
			CHECK(bOk && bOk2);
			Broadcast(&msg, true);
		}
	}
}

bool CQuizManager::Quit(CUser* pUser)
{
	AddExclude(pUser->GetID());
	return true;
}

bool CQuizManager::Answer(CUser* pUser, OBJID idQuestion, int nQuestionResult)
{
	CHECKF(pUser && idQuestion != ID_NONE && nQuestionResult > 0 && nQuestionResult <= 4);

	int nTotalScore	= 0;
	int nSec		= 0;
	QUIZ_INFO* pInfo = QueryUserInfo(pUser->GetID());
	if(pInfo)
	{
		nTotalScore	= pInfo->nPoint;
		nSec		= pInfo->nSec;
	}
	if(idQuestion != m_idQuestion)
	{
		SendAnswerResult(pUser, MSGQUIZ_ANSWER_RESULT, nTotalScore, nSec, GetUserSort(pUser->GetID()));
		pUser->SetQuizResult(0, nTotalScore, nSec, GetUserSort(pUser->GetID()));
		return false;
	}
	if(pUser->GetQuizAnswered())
	{
		::MyLogSave("gmlog/quizcheat", "quizcheat [userid:%u] [username:%s]", pUser->GetID(), pUser->GetName());
		return false;
	}

	QUIZ_INFO	info;
	if(nQuestionResult == m_nRightAnswer)
	{
		::TimeGet(TIME_SECOND);
		int nUseSec = ::TimeGet(TIME_SECOND) - m_tQuestion;
		memset(&info, 0, sizeof(info));
		info.idUser		= pUser->GetID();
		SafeCopy(info.szName, pUser->GetName(), sizeof(info.szName));
		info.nPoint		= m_nPointPerAnswer;
		info.nSec		= nUseSec;
		info.usRight	= 1;
		if(!pInfo)
			AddUserInfo(pUser->GetID(), info);
		else
		{
			info.nPoint		= m_nPointPerAnswer + pInfo->nPoint;
			info.nSec		= pInfo->nSec + nUseSec;
			info.usRight	= pInfo->usRight + 1;
			SetUserInfo(pUser->GetID(), info.nPoint, info.nSec, info.usRight, true);
		}
		AddSort(info);
		pUser->SetQuizResult(1, info.nPoint, info.nSec, GetUserSort(pUser->GetID()));
		pUser->SetQuizAward(pUser->GetLev() < QUIZ_AWARD_LEV ? 40 : 80, true);
		if(m_usQuestionNo == m_nQuestionAmount)
		{
			pUser->SetQuizAward(0, true);
			pUser->ResetQuizNotice();
		}
		pUser->SetQuizPoint(pUser->GetQuizPoint() + m_nPointPerAnswer, false);
		pUser->SetQuizAnswered(1);
		return true;
	}

	if(!pInfo)
	{
		memset(&info, 0, sizeof(info));
		info.idUser		= pUser->GetID();
		SafeCopy(info.szName, pUser->GetName(), sizeof(info.szName));
		info.usError	= 1;
		AddUserInfo(pUser->GetID(), info);
	}
	else
		SetUserInfo(pUser->GetID(), pInfo->nPoint, pInfo->nSec, pInfo->usError+1, false);
	pUser->SetQuizResult(2, nTotalScore, nSec, GetUserSort(pUser->GetID()));
	pUser->SetQuizAward(pUser->GetLev() < QUIZ_AWARD_LEV ? 20 : 40, false);
	if(m_usQuestionNo == m_nQuestionAmount)
	{
		pUser->SetQuizAward(0, false);
		pUser->ResetQuizNotice();
	}
	pUser->SetQuizAnswered(1);
	return true;
}

void CQuizManager::SendAnswerNum(CUser* pUser)
{
	if(pUser && m_nState != 0 && !IsExcluded(pUser->GetID()))
	{
		QUIZ_INFO* pInfo = QueryUserInfo(pUser->GetID());
		if(pInfo)
		{
			CMsgQuiz	msg;
			IF_OK(msg.CreateHead(MSGQUIZ_QUIZ_ANSWER_NUM, pInfo->usError, pInfo->usRight, 0))
				pUser->SendMsg(&msg);
		}
	}
}
void CQuizManager::SendAnswerResult(CUser* pUser, int nMsgType, int nTotalScore, int nSec, int nSort)
{
	if(!pUser)
		return;
	char	szBuf[1024];
	sprintf(szBuf, "%d %d", nSec, nSort);
	CMsgQuiz	msg;
	IF_OK(msg.CreateHead(nMsgType, nTotalScore))
	{
		IF_OK(msg.AppendStr(szBuf, 1))
			pUser->SendMsg(&msg);
	}
}

int CQuizManager::GetUserSort(OBJID idUser)
{
	if(idUser == ID_NONE)
		return 0;

	for(int i = 0; i < m_setSort.size(); i++)
	{
		QUIZ_INFO* pInfo = GetSortInfo(i);
		if(pInfo && pInfo->idUser == idUser)
			return i+1;
	}
	return 0;
}

void CQuizManager::SendSortList()
{
	CMsgQuiz	msgSort;
	IF_OK(msgSort.CreateHead(MSGQUIZ_SORT_ONE))
	{
		for(int i = 0; i < m_setSort.size() && i < QUIZ_SORT_SHOW; i++)
		{
			QUIZ_INFO* pInfo = GetSortInfo(i);
			if(pInfo)
			{
				char	szMsg[256];
				sprintf(szMsg, "%s %d %d %d", pInfo->szName, pInfo->nPoint, pInfo->nSec, i+1);
				CHECK(msgSort.AppendStr(szMsg, i+1));
			}
		}
		Broadcast(&msgSort, false);
	}
}

void CQuizManager::EndQuiz()
{
	CMsgQuiz	msg;
	BOOL	bOk = msg.CreateHead(MSGQUIZ_SORT_END);
	for(int i = 0; i < m_setSort.size() && i < QUIZ_SORT_SHOW; i++)
	{
		QUIZ_INFO* pInfo = GetSortInfo(i);
		if(!pInfo)
			continue;
		CUser* pUser = UserManager()->GetUser(pInfo->idUser);
		if(!pUser)
			continue;

		char szMsg[1024]; sprintf(szMsg, "%s %d %d %d", pInfo->szName, pInfo->nPoint, pInfo->nSec, i+1);
		switch(i)
		{
		case 0:
			{
				GameAction()->ProcessAction(QUIZ_PRIZE_ACTION1, pUser, NULL, NULL, NULL, 0);
				bOk &= msg.AppendStr(szMsg, 3);
				if(pInfo->nPoint > m_infoTopRecord.nPoint
						|| pInfo->nPoint == m_infoTopRecord.nPoint && pInfo->nSec < m_infoTopRecord.nSec)
				{
					CConfigData* pConfig = ConfigSet()->QueryConfig(QUIZ_TOPRECORD_CONFIG);
					if(pConfig)
					{
						if(pInfo->idUser != ID_NONE)
						{
							char	szText[1024];
							sprintf(szText, "%s, in %d min %d s, scored %d points and broke the quiz record held by %s.", pInfo->szName, pInfo->nSec/60, pInfo->nSec%60, pInfo->nPoint, pConfig->GetStr(CONFIGDATA_STR));
							UserManager()->BroadcastMsg(szText, NULL, NULL, 0xFFFFFF, _TXTATR_GM);
						}
						pConfig->SetInt(CONFIGDATA_DATA1, pInfo->idUser);
						pConfig->SetInt(CONFIGDATA_DATA2, pInfo->nPoint);
						pConfig->SetInt(CONFIGDATA_DATA3, pInfo->nSec);
						pConfig->SetStr(CONFIGDATA_STR, pInfo->szName, _MAX_NAMESIZE);
						pConfig->Update();
					}
				}
			}
			break;
		case 1:
			GameAction()->ProcessAction(QUIZ_PRIZE_ACTION2, pUser, NULL, NULL, NULL, 0);
			bOk &= msg.AppendStr(szMsg, 3);
			break;
		case 2:
			GameAction()->ProcessAction(QUIZ_PRIZE_ACTION3, pUser, NULL, NULL, NULL, 0);
			bOk &= msg.AppendStr(szMsg, 3);
			break;
		}
	}
	if(bOk) Broadcast(&msg, false);

	SendScoreToAll();

	CMsgQuiz	msgEnd;
	IF_OK(msgEnd.CreateHead(MSGQUIZ_END))
		UserManager()->BroadcastMsg(&msgEnd);
}

void CQuizManager::SendHistoryScore(CUser* pUser)
{
	if(!pUser)
		return;

	char	szHistory[1024];
	sprintf(szHistory, "%s", m_infoTopRecord.szName);
	CMsgQuiz	msg;
	IF_OK(msg.CreateHead(MSGQUIZ_HISTORYSCORE, m_infoTopRecord.nPoint, m_infoTopRecord.nSec, 0))
	{
		IF_OK(msg.AppendStr(szHistory, m_infoTopRecord.nSec))
			pUser->SendMsg(&msg);
	}
}

void CQuizManager::OnTimer(time_t tCurr)
{
	switch(m_nState)
	{
	case 1:
		{
			if(::TimeGet(TIME_SECOND) - m_tAdvert >= (DWORD)m_nAdvertSec)
			{
				m_nState = 2;
				char	szHistory[1024];
				sprintf(szHistory, "%s %d %d", m_infoTopRecord.szName, m_infoTopRecord.nPoint, m_infoTopRecord.nSec);
				CMsgQuiz	msgStart;
				IF_OK(msgStart.CreateHead(MSGQUIZ_START))
				{
					IF_OK(msgStart.AppendStr(szHistory, 1))
						UserManager()->BroadcastMsg(&msgStart);
				}
			}
		}
		break;
	case 2:
		{
			ClearAnswered();
			NextQuestion(&m_idQuestion, &m_nRightAnswer);
			if(m_idQuestion == ID_NONE)
			{
				m_nState = 4;
				return;
			}
			m_tQuestion = ::TimeGet(TIME_SECOND);
			m_nState = 3;
			m_nQuestionCount++;
		}
		break;
	case 3:
		{
			if(m_nQuestionCount >= m_nQuestionAmount && ::TimeGet(TIME_SECOND) >= m_tQuestion + QUIZ_QUESTION_SECS)
			{
				m_nState = 4;
				return;
			}
			if(::TimeGet(TIME_SECOND) >= m_tQuestion + QUIZ_QUESTION_SECS)
			{
				ClearAnswered();
				NextQuestion(&m_idQuestion, &m_nRightAnswer);
				if(m_idQuestion == ID_NONE)
				{
					m_nState = 4;
					return;
				}
				m_tQuestion = ::TimeGet(TIME_SECOND);
				m_nQuestionCount++;
			}
		}
		break;
	case 4:
		{
			m_nState = 0;
			EndQuiz();
		}
		break;
	}
}

QUIZ_INFO* CQuizManager::QueryUserInfo(OBJID idUser)
{
	USERINFO_MAP::iterator iter = m_mapUserInfo.find(idUser);
	if(iter != m_mapUserInfo.end())
		return &iter->second;
	return NULL;
}

void CQuizManager::AddUserInfo(OBJID idUser, QUIZ_INFO info)
{
	m_mapUserInfo.insert(USERINFO_MAP::value_type(idUser, info));
}

bool CQuizManager::SetUserInfo(OBJID idUser, int nPoint, int nSec, USHORT usCount, bool bRight)
{
	USERINFO_MAP::iterator iter = m_mapUserInfo.find(idUser);
	if(iter == m_mapUserInfo.end())
		return false;
	iter->second.nPoint	= nPoint;
	iter->second.nSec	= nSec;
	if(bRight)
		iter->second.usRight	= usCount;
	else
		iter->second.usError	= usCount;
	return true;
}

void CQuizManager::ClearUserInfo()
{
	m_mapUserInfo.clear();
}

void CQuizManager::ClearAnswered()
{
	m_setAnswered.clear();
}

void CQuizManager::AddSort(QUIZ_INFO info)
{
	DelSort(info.idUser);

	int nSize = m_setSort.size();
	if(nSize == 0)
	{
		m_setSort.push_back(info);
		return;
	}

	int nPos = -1;
	for(int i = nSize-1; i >= 0; i--)
	{
		QUIZ_INFO& infoSort = m_setSort[i];
		if(infoSort.nPoint < info.nPoint
				|| infoSort.nPoint == info.nPoint && infoSort.nSec > info.nSec)
			nPos = i;
		else
			break;
	}
	if(nPos >= 0)
	{
		m_setSort.insert(m_setSort.begin() + nPos, info);
		if(nSize >= QUIZ_SORT_MAX)
			m_setSort.pop_back();
	}
	else if(nSize < QUIZ_SORT_MAX)
		m_setSort.push_back(info);
}

QUIZ_INFO* CQuizManager::GetSortInfo(int idx)
{
	if(idx >= 0 && idx < m_setSort.size())
		return &m_setSort[idx];
	return NULL;
}

void CQuizManager::DelSort(OBJID idUser)
{
	for(std::vector<QUIZ_INFO>::iterator iter = m_setSort.begin(); iter != m_setSort.end(); iter++)
	{
		if(iter->idUser == idUser)
		{
			m_setSort.erase(iter);
			return;
		}
	}
}

void CQuizManager::ClearSort()
{
	m_setSort.clear();
}

void CQuizManager::AddExclude(OBJID idUser)
{
	if(idUser == ID_NONE)
		return;
	if(m_mapExclude.find(idUser) == m_mapExclude.end())
		m_mapExclude.insert(std::map<OBJID, DWORD>::value_type(idUser, idUser));
}

bool CQuizManager::IsExcluded(OBJID idUser)
{
	return m_mapExclude.find(idUser) != m_mapExclude.end();
}

void CQuizManager::ClearExclude()
{
	m_mapExclude.clear();
}

static const unsigned char	s_setQuizKey1[256] =
{
	0x44, 0x5A, 0xA7, 0x97, 0xC7, 0xF0, 0x47, 0x19, 0x88, 0xA4, 0x3F, 0xBE, 0x57, 0x95, 0x06, 0x84,
	0x4C, 0x8C, 0x3A, 0x4A, 0x1E, 0x39, 0x25, 0x5C, 0x48, 0xCD, 0xA8, 0xBD, 0x78, 0xEC, 0x55, 0xF6,
	0xD4, 0x79, 0x72, 0xBB, 0xE0, 0x97, 0xC8, 0xC2, 0x5D, 0xD9, 0x36, 0x2A, 0x70, 0x21, 0xB5, 0xE1,
	0x70, 0x46, 0xF3, 0x21, 0x1C, 0x9B, 0xCF, 0x40, 0xA4, 0x88, 0x40, 0x45, 0xFC, 0xD9, 0x5F, 0x54,
	0x35, 0x2D, 0xE4, 0x40, 0x3A, 0x19, 0xB4, 0x8D, 0xCE, 0xB7, 0xE9, 0x12, 0x8B, 0xBD, 0x51, 0x22,
	0x41, 0xBE, 0x44, 0xF5, 0x98, 0x12, 0xB4, 0x51, 0xFC, 0x0F, 0xBA, 0xA9, 0x96, 0x98, 0x3A, 0x06,
	0x0B, 0xBF, 0x20, 0x0C, 0x4A, 0x7E, 0xF0, 0xCA, 0xE6, 0x9F, 0x1B, 0x7B, 0x36, 0xF2, 0x82, 0x28,
	0x34, 0x09, 0xF5, 0x47, 0x2A, 0x46, 0x17, 0x28, 0xD2, 0x7F, 0x19, 0xC8, 0x91, 0x93, 0x86, 0x0A,
	0x44, 0x5E, 0x9B, 0x0E, 0xD1, 0x5A, 0xC9, 0x7E, 0x51, 0xBD, 0x66, 0xC2, 0xEB, 0xD5, 0xA1, 0x0F,
	0x0A, 0xB1, 0x71, 0xD9, 0x2E, 0x42, 0xA2, 0x64, 0x16, 0x53, 0x84, 0xEF, 0x5C, 0xE1, 0x9A, 0x20,
	0xC8, 0xCD, 0x1D, 0x63, 0xDF, 0xA1, 0x1C, 0x8B, 0x99, 0x17, 0x95, 0xE2, 0xA6, 0x05, 0x5F, 0xAF,
	0x91, 0xD2, 0x93, 0x4F, 0xAA, 0xC3, 0xEE, 0xAD, 0x2A, 0xFB, 0x03, 0x5B, 0xAA, 0xA2, 0xC2, 0x0A,
	0x71, 0x1C, 0xEB, 0xDD, 0xF2, 0x1B, 0x87, 0x94, 0x77, 0x69, 0x0A, 0x5B, 0xC8, 0x6E, 0x46, 0x8F,
	0x56, 0x7F, 0x76, 0x12, 0x6C, 0x25, 0xC7, 0x77, 0xD0, 0x86, 0x8D, 0x61, 0x2A, 0xA0, 0x9B, 0x26,
	0xD2, 0xED, 0x90, 0xDC, 0x2F, 0xCB, 0x1F, 0xD2, 0x54, 0x4C, 0xDD, 0x41, 0xDB, 0x6D, 0x2B, 0xCD,
	0x49, 0x85, 0xFE, 0xC7, 0xA8, 0xED, 0x4E, 0x2C, 0x3A, 0x5D, 0x5D, 0x93, 0xC3, 0xEA, 0x6E, 0xD3,
};
static const unsigned char	s_setQuizKey2[256] =
{
	0x21, 0xAB, 0xB8, 0x4D, 0x43, 0x71, 0x65, 0xE4, 0x7A, 0xD7, 0x8B, 0x57, 0x10, 0x61, 0xB2, 0x63,
	0x48, 0x3E, 0xF7, 0x87, 0xF0, 0x28, 0x00, 0xF6, 0xA5, 0xC9, 0x4B, 0x6F, 0x04, 0x20, 0xB4, 0x2A,
	0xDA, 0x02, 0x73, 0x1E, 0x66, 0xDC, 0x46, 0x90, 0x63, 0xF0, 0x69, 0x82, 0xD3, 0x71, 0xC4, 0xBF,
	0x47, 0x00, 0x4D, 0x61, 0xDF, 0x25, 0x3F, 0x41, 0x70, 0x8E, 0x5A, 0x1B, 0xCD, 0x6E, 0x62, 0x11,
	0xBE, 0x2B, 0x6B, 0xE0, 0x39, 0x01, 0x36, 0xC7, 0x83, 0xDF, 0x89, 0xB9, 0xEF, 0xF8, 0x1D, 0xDE,
	0xB0, 0xB5, 0x7B, 0xE3, 0x37, 0x2D, 0x55, 0xF9, 0xB2, 0x66, 0xB1, 0xA4, 0x9A, 0xFF, 0x17, 0x5C,
	0xB0, 0x24, 0xEB, 0x66, 0xD6, 0xEE, 0xBB, 0x45, 0xD0, 0x68, 0xDF, 0x78, 0x7A, 0xBD, 0xD1, 0xEE,
	0x4D, 0xE3, 0xF2, 0x4E, 0x92, 0xB2, 0x56, 0x3D, 0x8F, 0x27, 0x9D, 0x1D, 0x1F, 0x4B, 0x2E, 0x13,
	0x80, 0xE0, 0xE4, 0xFE, 0xA6, 0xA7, 0x01, 0x30, 0x82, 0xE8, 0x35, 0xD4, 0x52, 0x7A, 0x92, 0xF4,
	0x83, 0x1B, 0x54, 0x07, 0xA6, 0xAF, 0xF8, 0x29, 0x45, 0x83, 0x67, 0xDA, 0x24, 0x98, 0xC8, 0xFC,
	0xBF, 0xBF, 0x7A, 0x34, 0xF4, 0x51, 0xFF, 0x9F, 0x2B, 0x54, 0x62, 0xFE, 0x91, 0xC4, 0x5E, 0x77,
	0x60, 0x23, 0xA5, 0x6F, 0xBB, 0x63, 0xE5, 0x56, 0x11, 0xC9, 0xD3, 0xB6, 0xDD, 0x1C, 0x56, 0xE5,
	0x72, 0xCD, 0xAE, 0x56, 0x52, 0x17, 0x8A, 0x9F, 0x49, 0x9E, 0x7B, 0xE1, 0x63, 0xBB, 0x2B, 0x24,
	0xA9, 0x97, 0x41, 0x59, 0x36, 0x59, 0x19, 0xBF, 0x43, 0x67, 0x6E, 0xFB, 0xA8, 0x42, 0xD5, 0xA6,
	0x45, 0x1E, 0x7B, 0x5C, 0xC4, 0x22, 0x86, 0x63, 0xAC, 0x0E, 0x4D, 0x3B, 0x74, 0xDE, 0x01, 0x33,
	0xE4, 0xB5, 0x51, 0x74, 0x37, 0x58, 0xCC, 0x0B, 0x24, 0x90, 0xB1, 0xB4, 0x3F, 0x32, 0x71, 0xCA,
};
static const DWORD	s_setQuizMask[8] = { 0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F };

static unsigned char QuizKey1(int idx)
{ return s_setQuizKey1[idx % 256]; }
static unsigned char QuizKey2(int idx)
{ return s_setQuizKey2[idx % 256]; }
static unsigned char QuizRor(unsigned char uc, int n)
{
	if(n <= 0 || n >= 8)
		return uc;
	return (unsigned char)(((uc & s_setQuizMask[n]) << (8-n)) | (uc >> n));
}
static unsigned char QuizRol(unsigned char uc, int n)
{
	if(n <= 0 || n >= 8)
		return uc;
	return (unsigned char)(((int)(~s_setQuizMask[8-n] & uc) >> (8-n)) | (unsigned char)(uc << n));
}

void QuizCodeQuestion(char* pBuf, int nLen)
{
	for(int i = 0; i < nLen; i++)
	{
		pBuf[i] ^= QuizKey1(i);
		pBuf[i] = QuizRor(pBuf[i], i % 8);
	}
}

void QuizCodeAnswer(char* pBuf, int nLen)
{
	for(int i = 0; i < nLen; i++)
	{
		pBuf[i] ^= QuizKey2(i);
		pBuf[i] = QuizRol(pBuf[i], 3);
	}
}
