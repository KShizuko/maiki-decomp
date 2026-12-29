#if !defined(AFX_PATH_H__B9591737_CA9C_42CD_AE06_A0F3D5BD89D5__INCLUDED_)
#define AFX_PATH_H__B9591737_CA9C_42CD_AE06_A0F3D5BD89D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MapObj.h"

#include <deque>
using namespace std;
typedef struct 
{
	char cStepDir;
	CMyPos posStep;
}StepInfo;
typedef deque<StepInfo>  DEQUE_STEP;

enum{_ASTAR_NONE=0, _ASTAR_CLOSE, _ASTAR_LEAVE};
class CPath  
{
public:
	CPath();
	virtual ~CPath();
	
private:
	DEQUE_STEP m_setStep;
	CMapObj* m_pMapObj;
	int		 m_nSearchMethod;
	int		 m_nData;
	bool     m_bFound;
public:
	void ClearStep();
	BOOL GetNextStep(StepInfo& infoStep, BOOL bKeep = FALSE);
	void AddStep(CMyPos posStep, char cStep);
	void CopyStep(DEQUE_STEP& setStep);

	int TestNextStep();
	char GetStepDir(int nIndex);

	int  GetStepAmount();
	void SetPlayer(CMapObj* pMapObj);
	void SetSearchMethod(int nMethod);
	int  GetSearchMethod();
	bool IsReachable(){return m_bFound;}
	void SetReachable(bool bReachable){m_bFound = bReachable;}
};

#endif
