#if !defined(AFX_3DTARGET_H__023C125F_48AC_4336_8992_A0DB85BA852B__INCLUDED_)
#define AFX_3DTARGET_H__023C125F_48AC_4336_8992_A0DB85BA852B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "IRoleView.h"
#include "3DSimpleObj.h"

class C3DTarget  : public IRoleView
{
	friend struct TargetProbe;
public:
	C3DTarget();
	virtual ~C3DTarget();
protected:
	int m_nLook;
	int m_nDir;
	OBJID m_idStandByMotion;
	OBJID m_idWoundMotion;
	OBJID m_idSimpleObj;
	OBJID m_idCurrentMotion;
	char  m_szName[16];
	I3DSimpleObj* m_p3DSimpleObj;
	BOOL  m_bHit;
	DWORD m_dwTimer;
	int	  m_nFrameAmount;
protected:
	void SetLook(int nLook);
	I3DSimpleObj* GetSimpleObj(void);
public:
	virtual BOOL	SetVariable(int nVariableType, DWORD dwData);
	virtual BOOL	PrepareAction ( int nActionType ) { return false; }
	virtual int		SetAction(int nActionType, BOOL bResetMotion= true, BOOL bPlayerSound = false, int nWorldX=0, int nWorldY=0, BOOL bSetEffect = false, DWORD dwTerrain=0);
	virtual void	SetPos ( float fX, float fY, float fHeight, int nRotate, float fScale );
	virtual void	SetLightOffset( int type, float x, float y, float z, float a, float r, float g, float b );
	virtual void	SetRGBA ( float alpha, float red, float green, float blue );
	virtual void	AddKindEffect ( const char* pszKind, const char* pszEffect ) {}
	virtual void	AddPartEffect ( int nPart, const char* pszEffect ) {}
	virtual BOOL	HitTest ( int nHitScreenX, int nHitScreenY, int nMapX, int nMapY );
	virtual BOOL	Draw ( int nMapX, int nMapY );
	virtual __int64	GetVariable(int nVariableType);
};

#endif
