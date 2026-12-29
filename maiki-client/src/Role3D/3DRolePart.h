#if !defined(AFX_3DROLEPART_H__709EC8A9_1A3B_4C9A_898F_380DC5124782__INCLUDED_)
#define AFX_3DROLEPART_H__709EC8A9_1A3B_4C9A_898F_380DC5124782__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "ND_Bitmap.h"
#include "GameDataSet.h"
#include "Game3DEffectEx.h"

class C3DRolePart
{
public:
	C3DRolePart();
	virtual ~C3DRolePart();

public:
	BOOL		Create			(const char* pszKind, OBJID id, const D3DXMATRIXA16* pMatrix);
	BOOL		AddPart			(const char* pszKind, OBJID id);
	BOOL		ReplacePart		(const char* pszKind, OBJID id);
	void		Destroy			(void);
	void		Move			(float x, float y, float z);
	void		Rotate			(float x, float y, float z);
	void		Scale			(float x, float y, float z);
	void		SetARGB			(float alpha, float red, float green, float blue);
	void		SetFrame		(DWORD dwFrame);
	void		SetBlendFrame	(DWORD dwFrame);
	BOOL		IsLoaded		(void);
	void		Draw			(int type, D3DXVECTOR3* pLightOffset, float sa, int nAsb, int nAdb);
	RolePartInfo*	GetInfo		(void){return &this->m_infoPart;}
	void		Clear3DEffect	(const char* szIndex = NULL);
	void		AddEffect		(const char* pszIndex, BOOL bForce);
	void		SetMotion		(I3DMotion* pMotion);
	void		SetBlendMotion	(I3DMotion* pMotion, float fWeight);
	bool		HitTest			(const D3DXVECTOR3* pvFrom, const D3DXVECTOR3* pvDir);
	void		TransformCoordforSimpleObj(D3DXVECTOR3* pobjMin, D3DXVECTOR3* pobjMax, D3DXMATRIXA16* pobjMatrix);
	C3MotionTracker	GetVirtualMotion	(const char* pszName);
	void		GetMatrix		(D3DXMATRIXA16* pobjOut);
	void		SetPhyMatrix	(D3DXMATRIXA16* pobjLocal, D3DXMATRIXA16* pobjWorld);
	void		ClearMatrix		(void);
	void		SetTexture		(I3DTexture* pTexture = NULL, I3DTexture* pMixTexture = NULL);
	void		SetDrawType		(int nType);
	void		SetDefaultMotion	(void);
	bool		TestEffect		(const char* pszIndex);
	CGame3DEffectEx2* QueryGame3DEffectEx(){return &this->m_objGame3DEffectEx;}

	OBJID		GetTypeID(void)	{return m_idType;}
protected:
	OBJID	m_idType;
	int		m_nAction;
	D3DXMATRIXA16	m_matrixFinal;
	D3DXMATRIXA16	m_matrixOwn;
	CGame3DEffectEx2	m_objGame3DEffectEx;
	bool	m_bTextureSet[_MAXPART_ROLEPART];
	bool	m_bDrawTypeSet[_MAXPART_ROLEPART];

public:
	RolePartInfo m_infoPart;
};

#endif
