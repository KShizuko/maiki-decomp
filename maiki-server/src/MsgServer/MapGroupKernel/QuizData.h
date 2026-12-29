#if !defined(MK_QUIZDATA_H)
#define MK_QUIZDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <vector>

enum QUIZDATA
{
	QUIZDATA_ID_=0,
	QUIZDATA_TYPE,
	QUIZDATA_LEVEL,
	QUIZDATA_QUESTION,
	QUIZDATA_ANSWER1,
	QUIZDATA_ANSWER2,
	QUIZDATA_ANSWER3,
	QUIZDATA_ANSWER4,
	QUIZDATA_RESULT,
};
char	szQuizTable[];
typedef	CGameData<QUIZDATA, szQuizTable, szID>	CQuizData;

class IDatabase;
class CQuizDataSet
{
public:
	CQuizDataSet();
	virtual ~CQuizDataSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	bool	BuildQuizTemp	(int nCount, const int* pCond);
	CQuizData*	RandQuizTemp	(int* pIndex);
	bool	DelQuizTemp		(int nIndex);
	void	BuildExpballQuiz();
	CQuizData*	RandExpballQuiz	(int* pIndex);
	bool	DelExpballQuiz	(int nIndex);

protected:
	typedef std::vector<CQuizData*>	QUIZ_SET;
	QUIZ_SET	m_setQuiz;
	QUIZ_SET	m_setQuizTemp;
	QUIZ_SET	m_setExpballQuiz;
};

#endif
