#if !defined(MK_QUIZMANAGER_H)
#define MK_QUIZMANAGER_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include <time.h>
#include "define.h"
#include "TimeOut.h"
#include <map>
#include <vector>

struct QUIZ_INFO
{
	OBJID	idUser;
	char	szName[16];
	int		nPoint;
	int		nSec;
	USHORT	usRight;
	USHORT	usError;
};

struct ANSWER
{
	int		nColumn;
	bool	bRight;
};

const int	QUIZ_QUESTION_SECS			= 30;
const OBJID	QUIZ_TOPRECORD_CONFIG		= 7030;
const OBJID	QUIZ_PRIZE_ACTION1			= 1000101;
const OBJID	QUIZ_PRIZE_ACTION2			= 1000102;
const OBJID	QUIZ_PRIZE_ACTION3			= 1000103;
const int	QUIZ_SORT_SHOW				= 3;
const int	QUIZ_SORT_MAX				= 50;
const DWORD	QUIZ_AWARD_LEV				= 120;

void	QuizCodeQuestion	(char* pBuf, int nLen);
void	QuizCodeAnswer		(char* pBuf, int nLen);

class CUser;
class CNetMsg;
class CQuizManager
{
public:
	CQuizManager();
	virtual ~CQuizManager();	void	Release()	{ delete this; }

public:
	bool StartQuiz(int nAdvertSec, int nAmount, int nPoint, int nCount, const int* pCond);	bool	Create		();
	void	OnTimer		(time_t tCurr);
	int		GetPointPerAnswer()		{ return m_nPointPerAnswer; }
	int		GetState	()			{ return m_nState; }
	static int	RandPopAnswer	(std::vector<ANSWER>* pSet, int* pbRight);
	bool	Quit				(CUser* pUser);
	bool	Answer				(CUser* pUser, OBJID idQuestion, int nQuestionResult);
	void	SendAnswerNum		(CUser* pUser);
	void	SendHistoryScore	(CUser* pUser);
	int		GetUserSort			(OBJID idUser);
	QUIZ_INFO*	GetSortInfo		(int idx);

protected:
	void	SendScoreToAll		();
	void	Broadcast			(CNetMsg* pMsg, bool bReset);
	void	NextQuestion		(OBJID* pidQuestion, int* pnRight);
	void	SendAnswerResult	(CUser* pUser, int nMsgType, int nTotalScore, int nSec, int nSort);
	void	SendSortList		();
	void	EndQuiz				();
	QUIZ_INFO*	QueryUserInfo	(OBJID idUser);
	void	AddUserInfo			(OBJID idUser, QUIZ_INFO info);
	bool	SetUserInfo			(OBJID idUser, int nPoint, int nSec, USHORT usCount, bool bRight);
	void	ClearUserInfo		();
	void	ClearAnswered		();
	void	AddSort				(QUIZ_INFO info);
	void	DelSort				(OBJID idUser);
	void	ClearSort			();
	void	AddExclude			(OBJID idUser);
	bool	IsExcluded			(OBJID idUser);
	void	ClearExclude		();

protected:
	int				m_nState;
	int				m_nQuestionAmount;
	int				m_nQuestionCount;
	int				m_nPointPerAnswer;
	int				m_nRightAnswer;
	OBJID			m_idQuestion;
	DWORD			m_tQuestion;
	typedef std::map<OBJID, QUIZ_INFO>	USERINFO_MAP;
	USERINFO_MAP	m_mapUserInfo;
	std::vector<QUIZ_INFO>	m_setAnswered;
	std::vector<QUIZ_INFO>	m_setSort;
	std::map<OBJID, DWORD>	m_mapExclude;
	USHORT			m_usQuestionNo;
	DWORD			m_tAdvert;
	int				m_nAdvertSec;
	QUIZ_INFO		m_infoTopRecord;
};

#endif
