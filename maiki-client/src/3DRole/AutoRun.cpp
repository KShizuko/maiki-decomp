#include "AutoRun.h"
#include "AStar.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include <process.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

CAutoRun* AutoRunQuery()
{
	return CAutoRun::GetInstance();
}

CAutoRun* CAutoRun::GetInstance()
{
	static CAutoRun s_objAutoRun;
	return &s_objAutoRun;
}

CAutoRun::CAutoRun()
{
	m_pAStar	=new (std::nothrow) CAStar;
	m_hThread	=INVALID_HANDLE_VALUE;
	m_nArriveData	=0;
	this->Init();
}

CAutoRun::~CAutoRun()
{
	if (m_pAStar)
		delete m_pAStar;
	m_pAStar	=NULL;
}

void CAutoRun::Init()
{
	m_posStart.x	=0;
	m_posStart.y	=0;
	m_posTarget.x	=0;
	m_posTarget.y	=0;
	m_bRunning		=FALSE;
	m_bMoving		=FALSE;
	m_nRetry		=0;
	m_nData30		=0;

	m_strDest	="";
	m_setStep.clear();
	this->StopSearch();
}

static unsigned int __stdcall AutoRunThread(void* pParam)
{
	try
	{
		if (AutoRunQuery()->FindPath())
			::PostCmd(CMD_NORMAL + 607, 1);
		_endthreadex(0);
	}
	catch (_EXCEPTION_POINTERS e)
	{
		::DumpError(e.ExceptionRecord, e.ContextRecord, NULL);
	}
	return 0;
}

BOOL CAutoRun::FindPath()
{
	CPath& objPath = g_objHero.m_Info.objPath;
	g_objGameMap.FindPath(objPath, m_posStart, m_posTarget, 180000, m_pAStar);
	return objPath.GetStepAmount() > 0;
}

void CAutoRun::StopSearch()
{
	if (m_hThread != INVALID_HANDLE_VALUE)
	{
		m_pAStar->Stop();
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread	=INVALID_HANDLE_VALUE;
	}
}

void CAutoRun::StartSearch()
{
	this->StopSearch();
	g_objHero.m_Info.objPath.ClearStep();
	unsigned int uThreadID = 0;
	m_hThread	=(HANDLE)_beginthreadex(NULL, 0, AutoRunThread, this, 0, &uThreadID);
}

BOOL CAutoRun::Interrupt()
{
	if (m_bRunning)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142507));
		this->Stop();
		return TRUE;
	}
	return FALSE;
}

void CAutoRun::Go()
{
	if (g_objHero.m_Info.objPath.GetStepAmount() > 0)
	{
		m_bMoving	=TRUE;
		g_objHero.Run(m_posTarget.x, m_posTarget.y, false);
	}
}

int CAutoRun::Start(int nPosX, int nPosY, const char* pszDest, BOOL bRandom)
{
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142504));
		return 0;
	}

	if (m_posTarget.x > 0 && m_posTarget.y > 0)
	{
		if (pszDest)
		{
			if (strcmp(pszDest, m_strDest.c_str()) != 0)
			{
				char szMsg[255] = "";
				sprintf(szMsg, GameDataSetQuery()->GetStr(142501), pszDest);
				g_objGameMsg.AddMsg(szMsg);
				m_nArriveData	=0;
				m_nRetry		=0;
			}
		}
		else
			m_nRetry	=0;
	}

	if (bRandom)
	{
		int nRandX = RandBetween(0, 2);
		int nRandY = RandBetween(0, 2);
		int nOffset[3] = {-1, 0, 1};
		m_posTarget.x	=nOffset[nRandX] + nPosX;
		m_posTarget.y	=nOffset[nRandY] + nPosY;
	}
	else
	{
		m_posTarget.x	=nPosX;
		m_posTarget.y	=nPosY;
	}

	if (pszDest)
		m_strDest	=pszDest;
	else
		m_strDest	="";

	int nWorldX, nWorldY;
	g_objHero.GetActionEndPos(nWorldX, nWorldY);
	CMyPos posCell;
	g_objGameMap.World2Cell(nWorldX, nWorldY, posCell.x, posCell.y);
	m_posStart	=posCell;
	if (m_posTarget.x == m_posStart.x && m_posTarget.y == m_posStart.y)
	{
		if (m_nArriveData)
		{
			::PostCmd(CMD_NORMAL + 1004, m_nArriveData);
			m_nArriveData	=0;
		}
		return 2;
	}
	m_bRunning	=TRUE;
	m_bMoving	=FALSE;
	this->StartSearch();
	return 1;
}

void CAutoRun::Stop()
{
	m_posTarget.x	=0;
	m_posTarget.y	=0;
	m_nRetry		=0;
	m_bRunning		=FALSE;
	m_bMoving		=FALSE;
	m_strDest		="";
	m_nArriveData	=0;
	this->StopSearch();
	g_objHero.m_Info.objPath.ClearStep();
	::PostCmd(CMD_NORMAL + 607, 2);
}

DEQUE_STEP& CAutoRun::ResetStep()
{
	m_setStep.clear();
	return m_setStep;
}

void CAutoRun::GetNextPos(CMyPos& posNext)
{
	DEQUE_STEP::iterator it = m_setStep.begin();
	while (it != m_setStep.end())
	{
		if (g_objGameMap.GetGroundMask(it->posStep.x, it->posStep.y) != 1)
		{
			posNext	=it->posStep;
			return;
		}
		it = m_setStep.erase(m_setStep.begin(), m_setStep.begin() + 1);
	}

	int nWorldX, nWorldY;
	g_objHero.GetActionEndPos(nWorldX, nWorldY);
	CMyPos posCell;
	g_objGameMap.World2Cell(nWorldX, nWorldY, posCell.x, posCell.y);
	posNext	=posCell;
}

void CAutoRun::InsertPath(int nPosX, int nPosY, CPath& objPath)
{
	DEQUE_STEP setStep;
	objPath.CopyStep(setStep);
	MYASSERT(!setStep.empty());
	setStep.pop_back();
	m_setStep.insert(m_setStep.begin(), setStep.begin(), setStep.end());

	StepInfo info;
	info.posStep.x	=nPosX;
	info.posStep.y	=nPosY;
	m_setStep.push_front(info);

	for (int i = 0; i < m_setStep.size() - 1; i++)
	{
		StepInfo& infoFrom	=m_setStep[i];
		StepInfo& infoTo	=m_setStep[i + 1];
		infoTo.cStepDir	=(char)CGameMap::GetDirection(infoFrom.posStep.x, infoFrom.posStep.y, infoTo.posStep.x, infoTo.posStep.y);
		infoTo.cStepDir	=(infoTo.cStepDir + 1) % 8;
	}
	m_setStep.pop_front();
}

void CAutoRun::FillPath(CPath& objPath)
{
	for (DEQUE_STEP::iterator it = m_setStep.begin(); it != m_setStep.end(); it++)
		objPath.AddStep(it->posStep, it->cStepDir);
}

BOOL CAutoRun::CheckArrive()
{
	int nWorldX, nWorldY;
	g_objHero.GetActionEndPos(nWorldX, nWorldY);
	CMyPos posCell;
	g_objGameMap.World2Cell(nWorldX, nWorldY, posCell.x, posCell.y);
	if (m_posTarget.x == posCell.x && m_posTarget.y == posCell.y)
	{
		if (m_nArriveData)
		{
			::PostCmd(CMD_NORMAL + 1004, m_nArriveData);
			m_nArriveData	=0;
		}
		::PostCmd(CMD_NORMAL + 607, 3);
		return TRUE;
	}
	if (!m_bMoving)
		return FALSE;
	if (m_posStart.x != posCell.x || m_posStart.y != posCell.y)
	{
		if (m_posTarget.x == posCell.x && m_posTarget.y == posCell.y)
			return FALSE;
		if (m_nRetry < 30)
		{
			m_posStart	=posCell;
			this->StartSearch();
			m_nRetry++;
			return FALSE;
		}
	}
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142502));
	return TRUE;
}

BOOL CAutoRun::IsRunning()
{
	return m_bRunning;
}

BOOL CAutoRun::IsMoving()
{
	return m_bMoving;
}

void CAutoRun::SetArriveData(int nData)
{
	m_nArriveData	=nData;
}
