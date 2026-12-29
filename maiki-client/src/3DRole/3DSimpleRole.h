#if !defined(AFX_3DSIMPLEROLE_H__A5F50D6D_99F0_418C_8C83_B00F713AC6B8__INCLUDED_)
#define AFX_3DSIMPLEROLE_H__A5F50D6D_99F0_418C_8C83_B00F713AC6B8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "3DSimpleObj.h"
#include "Game3DEffectEx.h"
#include "NDsound.h"
#include "IRoleView.h"
#include "RoleEffect.h"

const int _SIMPLEROLE_ROLE_FIRST = 8;
const int _SIMPLEROLE_ROLE_LAST = 11;

class C3DSimpleRole
{
	friend struct SimpleRoleProbe;
public:
	C3DSimpleRole();
	virtual ~C3DSimpleRole();
private:
	int		m_nIndex;
	int		m_nLook;
	DWORD	m_dwBegin;
	DWORD   m_dwFlashDelayTime;
	OBJID	m_idSimpleObj;
	int		m_nZoomPercent;
	int		m_XPos;
	int		m_YPos;
	BOOL    m_bSetFlash;
	OBJID	m_idMotionStandBy;
	OBJID	m_idMotionBlaze;
	BOOL	m_bBlaze;
	BOOL	m_bSalute;
	CSound* m_pSound;
	I3DSimpleObj*	m_obj3DSimpleObj;
	CRoleEffect		m_objEffectF;
	CRoleEffect		m_objEffectB;
	IRoleView*		m_obj3DRole;
	DWORD			m_dwFrameAmount;
	DWORD			m_nSimpRoleAction;
	int				m_nSimpRoleZoom;
	int				m_nSimpRoleRotate;
	BOOL			m_bResetSalute;
	CMyPos			m_SimpleRolePos;
public:
	BOOL  ShowPet(int nLook, CMyPos posScr,  int nRotateX = 0, int  bFocus=0, int nZoomPercent = 0, float fAlpha = 1.0f);
	BOOL  ShowNpc(int nLook, CMyPos posScr,  int nRotateX = 0, int  bFocus=0, int nZoomPercent = 0, float fAlpha = 1.0f);
	void  SetIndex(int nIndex)	{ m_nIndex = nIndex; }
	void SetFlashEffect();
	void Reset(){m_nIndex = -1;	}
};

#endif
