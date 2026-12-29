#include "Path.h"

CPath::CPath()
{
	m_setStep.clear();
	m_nSearchMethod = _ASTAR_CLOSE;
	m_nData = 15;
	m_pMapObj = NULL;
	m_bFound = false;
}

CPath::~CPath()
{
	m_setStep.clear();
}

int CPath::TestNextStep()
{
	if(m_setStep.size() <= 0)
		return -1;
	return m_setStep[0].cStepDir % 8;
}
char CPath::GetStepDir(int nIndex)
{
	if(m_setStep.size() <= 0)
		return -1;
	if(m_setStep.size() < (unsigned int)nIndex)
		return -1;
	if(nIndex < 0)
		return -1;
	return m_setStep[nIndex].cStepDir;
}
BOOL  CPath::GetNextStep(StepInfo& infoStep, BOOL bKeep)
{
	if(m_setStep.size() <= 0)
		return false;
	infoStep =  (StepInfo)m_setStep[0];
	if(!bKeep)
		m_setStep.pop_front();
	return true;
}
void CPath::CopyStep(DEQUE_STEP& setStep)
{
	setStep.insert(setStep.begin(), m_setStep.begin(), m_setStep.end());
}
void CPath::ClearStep()
{
	m_setStep.clear();
}
void CPath::AddStep(CMyPos posStep, char cStep)
{
	StepInfo infoStep;
	infoStep.cStepDir = cStep;
	infoStep.posStep = posStep;
	m_setStep.push_back(infoStep);
}
int  CPath::GetStepAmount()
{
	return m_setStep.size();
}
void CPath::SetPlayer(CMapObj* pMapObj)
{
	m_pMapObj = pMapObj; 
}
void CPath::SetSearchMethod(int nMethod)
{
	m_nSearchMethod = nMethod;
}
int  CPath::GetSearchMethod()
{
	return m_nSearchMethod;
}
