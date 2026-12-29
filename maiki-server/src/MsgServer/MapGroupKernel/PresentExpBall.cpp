#include "AllMsg.h"
#include "MsgQuiz.h"
#include "PresentExpBall.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "GameMap.h"
#include "QuizData.h"
#include "QuizManager.h"
#include "VariableSet.h"
#include "GameAction.h"
#include "BaseFunc.h"

CPresentExpBall::CPresentExpBall()
{
	m_nInterval	= EXPBALL_INTERVAL_SECS;
	m_tLast		= clock()/1000;
	m_nState	= EXPBALL_IDLE;
}
CPresentExpBall::~CPresentExpBall()		{}
int CPresentExpBall::GetBallAmount()
{
	DWORD tTime = ::TimeGet(TIME_DAYTIME, 0);
	float fRate;
	if(tTime >= 20000 && tTime < 70000)		fRate = 1.0f;
	else if(tTime >= 70000 && tTime < 73000)		fRate = 0.0f;
	else if(tTime >= 73000 && tTime < 120000)		fRate = 1.0f;
	else if(tTime >= 120000 && tTime < 130000)		fRate = 2.0f;
	else if(tTime >= 130000 && tTime < 140000)		fRate = 1.5f;
	else if(tTime >= 140000 && tTime < 170000)		fRate = 1.0f;
	else if(tTime >= 170000 && tTime < 190000)		fRate = 1.5f;
	else if(tTime >= 190000 && tTime < 210000)		fRate = 2.0f;
	else		fRate = 1.5f;
	return (int)((double)UserManager()->GetUserAmount() * fRate * 0.0048);
}
bool CPresentExpBall::SelectUsers()
{
	m_setInfo.clear();
	m_setUser.clear();

	int nAmount = GetBallAmount();
	if(nAmount == 0)
		return false;

	std::vector<OBJID>	setCandidate;
	setCandidate.resize(EXPBALL_CANDIDATE_MAX, 0);
	int nCount = 0;
	int nLoop = 0;
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		DEAD_LOOP_BREAK(nLoop, 10000)
		if(!pUser)
			continue;
		if(!pUser->GetMap())
			continue;
		if(pUser->GetMap()->GetType() & 0x8000)
			continue;
		if(pUser->GetMap()->GetType() & MAPTYPE_WING_DISABLE)
			continue;
		if(pUser->GetMap()->GetType() & MAPTYPE_BOOTH_ENABLE)
			continue;
		if(pUser->GetMap()->GetID() == EXPBALL_MAP_EXCLUDE1)
			continue;
		if(pUser->GetMap()->GetID() == EXPBALL_MAP_EXCLUDE2)
			continue;
		if(pUser->GetMap()->IsInRegionType(0x80, pUser->GetPosX(), pUser->GetPosY()))
			continue;
		OBJID idUser = pUser->GetID();
		if(VariableSet()->GetCoolDown(idUser, EXPBALL_COOLDOWN_TYPE))
			continue;
		setCandidate[nCount++] = idUser;
	}

	if(nCount == 0)
		return false;

	if(nAmount >= nCount)
		nAmount = nCount;
	m_setUser.resize(nAmount, 0);
	for(int i = 0; i < nAmount; i++)
	{
		int idx = ::RandGet(nCount, false);
		m_setUser[i] = setCandidate[idx];
		std::vector<OBJID>::iterator iter = setCandidate.begin() + idx;
		if(iter != setCandidate.end())
			setCandidate.erase(iter);
		EXPBALL_INFO info;
		memset(&info, 0, sizeof(info));
		m_setInfo.insert(INFO_SET::value_type(m_setUser[i], info));
	}
	return true;
}
void CPresentExpBall::OnTimer(time_t tCurr)
{
	if(clock()/1000 >= m_tLast + m_nInterval)
	{
		m_tLast	= clock()/1000;
		if(QuizManager()->GetState() == 0)
		{
			if(!SelectUsers())
				return;
			m_nState	= EXPBALL_SEND;
		}
	}

	switch(m_nState)
	{
	case EXPBALL_SEND:
		{
			m_tStart	= ::TimeGet(TIME_SECOND, 0);
			QuizDataSet()->BuildExpballQuiz();
			int nSize = m_setUser.size();
			for(int i = 0; i < nSize; i++)
			{
				if(m_setUser[i])
				{
					CUser* pUser = UserManager()->GetUser(m_setUser[i]);
					if(pUser)
						SendQuestion(pUser, 1);
				}
			}
			m_nState	= EXPBALL_WAIT;
		}
		break;
	case EXPBALL_WAIT:
		CheckEnd();
		if(::TimeGet(TIME_SECOND, 0) - m_tStart > EXPBALL_ROUND_SECS)
			m_nState	= EXPBALL_END;
		break;
	case EXPBALL_END:
		m_nState	= EXPBALL_IDLE;
		CheckEnd();
		m_setUser.clear();
		m_setInfo.clear();
		break;
	}
}
void CPresentExpBall::CheckEnd()
{
	int nSize = m_setUser.size();
	for(int i = 0; i < nSize; i++)
	{
		if(!m_setUser[i])
			continue;
		CUser* pUser = UserManager()->GetUser(m_setUser[i]);
		if(!pUser)
		{
			m_setUser[i]	= 0;
			continue;
		}
		int nTimes = 0;
		DWORD tSend = 0;
		GetInfo(pUser->GetID(), &nTimes, &tSend);
		if(::TimeGet(TIME_SECOND, 0) - tSend > EXPBALL_ANSWER_SECS)
		{
			CMsgQuiz msgRet;
			IF_OK(msgRet.CreateHead(MSGQUIZ_EXPBALL_END))
				pUser->SendMsg(&msgRet);
			m_setUser[i]	= 0;
		}
	}
}
void CPresentExpBall::SetInfo(OBJID idUser, int nTimes, OBJID idQuiz, int nAnswer)
{
	INFO_SET::iterator iter = m_setInfo.find(idUser);
	if(iter != m_setInfo.end())
	{
		iter->second.nTimes		= nTimes;
		iter->second.idQuiz		= idQuiz;
		iter->second.nAnswer	= nAnswer;
		iter->second.tSend		= ::TimeGet(TIME_SECOND, 0);
	}
}
bool CPresentExpBall::SendQuestion(CUser* pUser, int nTimes)
{
	if(!pUser)
		return false;

	int nIndex = 0;
	CQuizData* pQuiz = QuizDataSet()->RandExpballQuiz(&nIndex);
	if(!pQuiz)
		return false;

	OBJID idQuiz = pQuiz->GetInt(QUIZDATA_ID_);
	int nAnswer = pQuiz->GetInt(QUIZDATA_RESULT);

	int setColumn[4] = { QUIZDATA_ANSWER1, QUIZDATA_ANSWER2, QUIZDATA_ANSWER3, QUIZDATA_ANSWER4 };
	std::vector<ANSWER> setAnswer;
	for(int i = 0; i < 4; i++)
	{
		ANSWER	answer;
		answer.nColumn	= setColumn[i];
		answer.bRight	= (nAnswer == i+1);
		setAnswer.push_back(answer);
	}

	int bRight = 0;
	int nCol1 = QuizManager()->RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		nAnswer = 1;
	int nCol2 = QuizManager()->RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		nAnswer = 2;
	int nCol3 = QuizManager()->RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		nAnswer = 3;
	int nCol4 = QuizManager()->RandPopAnswer(&setAnswer, &bRight);
	if(bRight == 1)
		nAnswer = 4;

	char szQuestion[512];
	strcpy(szQuestion, "");
	_snprintf(szQuestion, 511, "%s", pQuiz->GetStr(QUIZDATA_QUESTION));
	char szAnswer[256] = "";
	_snprintf(szAnswer, 255, "%s %s %s %s", pQuiz->GetStr((QUIZDATA)nCol1), pQuiz->GetStr((QUIZDATA)nCol2), pQuiz->GetStr((QUIZDATA)nCol3), pQuiz->GetStr((QUIZDATA)nCol4));

	QuizDataSet()->DelExpballQuiz(nIndex);

	SetInfo(pUser->GetID(), nTimes, idQuiz, nAnswer);

	CMsgQuiz msgQuestion;
	if(msgQuestion.CreateHead(MSGQUIZ_EXPBALL_QUESTION, nTimes))
	{
		int nLen	= strlen(szQuestion);
		int nLen2	= strlen(szAnswer);
		QuizCodeQuestion(szQuestion, nLen);
		QuizCodeAnswer(szAnswer, nLen2);
		CHECKF(msgQuestion.AppendBuf(szQuestion, nLen));
		CHECKF(msgQuestion.AppendBuf2(szAnswer, nLen2));
		pUser->SendMsg(&msgQuestion);
	}
	return true;
}
void CPresentExpBall::EraseUser(OBJID idUser)
{
	INFO_SET::iterator iter = m_setInfo.find(idUser);
	if(iter != m_setInfo.end())
		m_setInfo.erase(iter);

	for(int i = 0; i < m_setUser.size(); i++)
	{
		if(m_setUser[i] == idUser)
			m_setUser[i]	= 0;
	}
}
void CPresentExpBall::Answer(CUser* pUser, int nAnswer)
{
	if(!pUser || m_nState != EXPBALL_WAIT)
		return;

	DWORD tNow = ::TimeGet(TIME_SECOND, 0);
	int nTimes = 0;
	DWORD tSend = 0;
	if(!GetInfo(pUser->GetID(), &nTimes, &tSend))
		return;
	if(nTimes > EXPBALL_TRIES)
		return;

	if(tNow - tSend > EXPBALL_ANSWER_SECS)
	{
		CMsgQuiz msgRet;
		IF_OK(msgRet.CreateHead(MSGQUIZ_EXPBALL_END))
			pUser->SendMsg(&msgRet);
		EraseUser(pUser->GetID());
		return;
	}

	INFO_SET::iterator iter = m_setInfo.find(pUser->GetID());
	if(iter == m_setInfo.end())
		return;

	if(iter->second.nAnswer == nAnswer)
	{
		CMsgQuiz msgRet;
		IF_OK(msgRet.CreateHead(MSGQUIZ_ANSWER_EXPBALL_RESULT, 1, nTimes, 0))
			pUser->SendMsg(&msgRet);
		VariableSet()->SetCoolDown(pUser->GetID(), EXPBALL_COOLDOWN_TYPE, 1);
		GameAction()->ProcessAction(EXPBALL_PRIZE_ACTION, pUser, NULL, NULL, NULL, 0);
		EraseUser(pUser->GetID());
	}
	else
	{
		CMsgQuiz msgRet;
		IF_OK(msgRet.CreateHead(MSGQUIZ_ANSWER_EXPBALL_RESULT, 0, nTimes, 0))
			pUser->SendMsg(&msgRet);
		if(++nTimes > EXPBALL_TRIES)
			EraseUser(pUser->GetID());
		else
			SendQuestion(pUser, nTimes);
	}
}
bool CPresentExpBall::GetInfo(OBJID idUser, int* pTimes, DWORD* pSend)
{
	*pTimes	= 0;
	*pSend	= 0;
	INFO_SET::iterator iter = m_setInfo.find(idUser);
	if(iter == m_setInfo.end())
		return false;
	*pTimes	= iter->second.nTimes;
	*pSend	= iter->second.tSend;
	return true;
}
void CPresentExpBall::QuitUser(CUser* pUser)
{
	EraseUser(pUser->GetID());
}
