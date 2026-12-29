#include "WanderNpc.h"
#include "3DGameMap.h"
#include "BaseFunc.h"
#include <stdlib.h>
#include <string.h>

CWanderNpc::CWanderNpc()
{
	m_dwWanderTime	= 0;
	m_bWanderReady	= true;
	m_posCenter.x	= 0;
	m_posCenter.y	= 0;
	m_nRangeX		= 5;
	m_nRangeY		= 5;
	m_bPause		= false;

	m_dwWanderTime	= ::TimeGet();
}

CWanderNpc::~CWanderNpc()
{
}

void CWanderNpc::WalkTo(int nPosX, int nPosY)
{
	CCommand cmd;
	cmd.iType		= _COMMAND_WALK;
	cmd.iStatus		= _CMDSTATUS_BEGIN;
	cmd.posTarget.x	= nPosX;
	cmd.posTarget.y	= nPosY;
	this->SetCommand(&cmd);
}

void CWanderNpc::SetCenter(int nPosX, int nPosY)
{
	m_posCenter.x	= nPosX;
	m_posCenter.y	= nPosY;
}

void CWanderNpc::Process(void* pInfo)
{
	if (!this->IsMoving() && m_bWanderReady && !m_bPause)
	{
		DWORD dwSeconds = (::TimeGet() - m_dwWanderTime) / 1000;
		if (dwSeconds > (DWORD)RandBetween(1, 10))
		{
			int nOffsetX	= RandBetween(1, m_nRangeX);
			int nOffsetY	= RandBetween(1, m_nRangeY);
			int nSignX		= RandBetween(0, 1);
			int nSignY		= RandBetween(0, 1);

			int nPosX = m_posCenter.x;
			if (nSignX)
				nPosX += nOffsetX;
			else
				nPosX -= nOffsetX;
			int nPosY = m_posCenter.y;
			if (nSignY)
				nPosY += nOffsetY;
			else
				nPosY -= nOffsetY;

			CMyPos posCell;
			this->GetPos(posCell);
			if (nPosX != posCell.x || nPosY != posCell.y)
			{
				CMyPos posTarget;
				posTarget.x = nPosX;
				posTarget.y = nPosY;
				g_objGameMap.FindPath(m_Info.objPath, posCell, posTarget, 50, NULL);
				if (m_Info.objPath.GetStepAmount() > 0)
				{
					this->WalkTo(nPosX, nPosY);
					m_bWanderReady = false;
				}
			}
		}
	}
	CPlayer::Process(pInfo);
}

BOOL CWanderNpc::ProcessCommand(void)
{
	if (m_Info.cmdProc.iStatus == _CMDSTATUS_ACCOMPLISH && m_Info.cmdProc.iType == _COMMAND_WALK)
	{
		m_bWanderReady	= true;
		m_dwWanderTime	= ::TimeGet();
	}
	return CPlayer::ProcessCommand();
}

void CWanderNpc::SetRange(int nRangeX, int nRangeY)
{
	m_nRangeX	= nRangeX;
	m_nRangeY	= nRangeY;
}

void CWanderNpc::Pause(void)
{
	m_Info.objPath.ClearStep();
	m_bPause = true;
}

void CWanderNpc::Resume(void)
{
	m_bPause		= false;
	m_bWanderReady	= true;
	m_dwWanderTime	= ::TimeGet();
}
