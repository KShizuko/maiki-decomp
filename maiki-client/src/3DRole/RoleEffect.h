#ifndef _ROLEEFFECT_H
#define _ROLEEFFECT_H

#include "Game3DEffectEx.h"
#include "IRoleView.h"

extern IGame3DEffect*	g_pScreenEffect;

class CRoleEffect
{
public:
	CRoleEffect();
	virtual ~CRoleEffect();

public:
	BOOL	Process		(void)					{return m_pEffect->Process();}
	void	Clear		(void)					{m_pEffect->Clear();}
	BOOL	Show		(int nX, int nY, const char* pszIndex);
	void	DeleteByName(const char* pszIndex)	{m_pEffect->DeleteByName(pszIndex);}
	void	SetFrameInterval(DWORD dwInterval, int nId)	{if(m_pEffect) m_pEffect->SetFrameInterval(dwInterval, nId);}
	void	SkipFrames	(int nFrames, int nId)	{m_pEffect->SkipFrames(nFrames, nId);}
	void	Scale		(float x, float y, float z, int nIndex)	{m_pEffect->Scale(x, y, z, nIndex, false);}
	BOOL	TestEffect	(const char* pszIndex);
	void	EverPlay	(void)					{m_pEffect->EverPlay(-1);}
	int		Add			(const char* pszIndex, BOOL bDir = false, int nDir = 0, int nLook = 0, bool bEverPlay = false);
	void	SetView		(IRoleView* pView)		{m_pView = pView;}
	void	SetHeight	(float fHeight)			{m_pEffect->SetHeight(fHeight);}


private:
	IGame3DEffect*	m_pEffect;
	IRoleView*		m_pView;
	BOOL			m_bDir;
	float			m_fDir;
};

#endif
