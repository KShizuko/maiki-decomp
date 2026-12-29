#if !defined(AFX_3DMAPEFFECTNEW_H__4DCD9A12_136D_4BEF_B80D_2204A58B7FBE__INCLUDED_)
#define AFX_3DMAPEFFECTNEW_H__4DCD9A12_136D_4BEF_B80D_2204A58B7FBE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "3DMapEffect.h"

class C3DMapEffectNew 	:	public C3DMapEffect
{
private:
	float	m_fScaleX;
	float	m_fScaleY;
	float	m_fScaleZ;

public:
	virtual int GetObjType(){return MAP_3DEFFECTNEW;}
	virtual void Show(void* pInfo);

	void	LoadDataObj(FILE* fp);
	friend struct MapEffectNewProbe;
};

#endif
