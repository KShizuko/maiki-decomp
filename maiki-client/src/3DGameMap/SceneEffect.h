#ifndef _SCENEEFFECT_H
#define _SCENEEFFECT_H

#include "BaseFunc.h"
#include "Game3DEffectEx.h"

class CSceneEffect
{
public:
	CSceneEffect();
	virtual ~CSceneEffect();

	void	Process		();
	void	Show		();
	void	AddFlag		( DWORD dwFlag );
	void	DelFlag		( DWORD dwFlag );
	BOOL	IsEmpty		();

private:
	IGame3DEffect*	m_pEffect;
	DWORD			m_dwFlags;
	CMyPos			m_posTile[4];

	friend struct SceneEffectProbe;
};

#endif
