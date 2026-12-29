#include "QuizData.h"
#include "MapGroup.h"

char	szQuizTable[] = "cq_quiz";
CQuizDataSet::CQuizDataSet()
{
}

CQuizDataSet::~CQuizDataSet()
{
	for(UINT i = 0; i < m_setQuiz.size(); i++)
		if(m_setQuiz[i])
			m_setQuiz[i]->Release();
	m_setQuiz.clear();
	m_setQuizTemp.clear();
}

bool CQuizDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_quiz");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CQuizData* pData = CQuizData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;
			m_setQuiz.push_back(pData);
			pRes->MoveNext();
		}
	}
	return true;
}

bool CQuizDataSet::BuildQuizTemp(int nCount, const int* pCond)
{
	DWORD dwTime = timeGetTime();
	if(nCount == 0 || nCount % 3 != 0)
		return false;
	m_setQuizTemp.clear();
	int nConds = nCount / 3;
	for(int j = 0; j < nConds; j++)
		if(pCond[j*3] == 0)
		{
			m_setQuizTemp = m_setQuiz;
			return true;
		}

	for(UINT i = 0; i < m_setQuiz.size(); i++)
	{
		CQuizData* pData = m_setQuiz[i];
		if(!pData)
			continue;
		for(int j = 0; j < nConds; j++)
		{
			if(pCond[j*3] == 255)
				continue;
			if(pData->GetInt(QUIZDATA_TYPE) == pCond[j*3] && pData->GetInt(QUIZDATA_LEVEL) >= pCond[j*3+1] && pData->GetInt(QUIZDATA_LEVEL) <= pCond[j*3+2])
			{
				m_setQuizTemp.push_back(pData);
				break;
			}
		}
	}

	if(m_setQuizTemp.size())
	{
		LOGMSG("Quiz load cost %u ms.", timeGetTime() - dwTime);
		return true;
	}
	return false;
}

CQuizData* CQuizDataSet::RandQuizTemp(int* pIndex)
{
	if(m_setQuizTemp.size() == 0)
		return NULL;

	int nIndex = ::RandGet(m_setQuizTemp.size());
	*pIndex = nIndex;
	return m_setQuizTemp[nIndex];
}

bool CQuizDataSet::DelQuizTemp(int nIndex)
{
	CHECKF(nIndex >= 0 && nIndex < m_setQuizTemp.size());
	m_setQuizTemp.erase(m_setQuizTemp.begin() + nIndex);
	return true;
}

void CQuizDataSet::BuildExpballQuiz()
{
	m_setExpballQuiz = m_setQuiz;
}
CQuizData* CQuizDataSet::RandExpballQuiz(int* pIndex)
{
	if(m_setExpballQuiz.size() == 0)
		return NULL;
	int nIndex = ::RandGet(m_setExpballQuiz.size());
	*pIndex = nIndex;
	return m_setExpballQuiz[nIndex];
}

bool CQuizDataSet::DelExpballQuiz(int nIndex)
{
	CHECKF(nIndex >= 0 && nIndex < m_setExpballQuiz.size());

	m_setExpballQuiz.erase(m_setExpballQuiz.begin() + nIndex);
	return true;
}
