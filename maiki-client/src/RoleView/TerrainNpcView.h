#if !defined(AFX_TERRAINNPCVIEW_H__D0E4FF55_742F_4CB2_9F98_42B48A6BCECA__INCLUDED_)
#define AFX_TERRAINNPCVIEW_H__D0E4FF55_742F_4CB2_9F98_42B48A6BCECA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "IRoleView.h"

class CTerrainNpcView  : public IRoleView
{
public:
	CTerrainNpcView();
	virtual ~CTerrainNpcView();
private:
	OBJID m_idNpc;
	CMyPos m_posCell;

public:
	virtual void	SetPos ( float fX, float fY, float fHeight, int nRotate, float fScale );
	virtual void	SetLightOffset( int type, float x, float y, float z, float a, float r, float g, float b );
	virtual void	SetRGBA ( float alpha, float red, float green, float blue );
	virtual void	AddKindEffect ( const char* pszKind, const char* pszEffect ) {}
	virtual void	AddPartEffect ( int nPart, const char* pszEffect ) {}
	virtual BOOL	HitTest ( int nHitScreenX, int nHitScreenY, int nMapX, int nMapY );
	virtual BOOL	Draw ( int nMapX, int nMapY );
	virtual __int64	GetVariable(int nVariableType);
	virtual BOOL	PrepareAction ( int nActionType ) { return false; }
	virtual int		SetAction(int nActionType, BOOL bResetMotion= true, BOOL bPlayerSound = false, int nWorldX=0, int nWorldY=0, BOOL bSetEffect = false, DWORD dwTerrain=0);

	virtual BOOL	SetVariable(int nVariableType, DWORD dwData);
	friend struct TerrainNpcViewProbe;
};

#endif
