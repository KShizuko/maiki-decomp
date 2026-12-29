#if !defined(_3DTEXTEFFECT_H)
#define _3DTEXTEFFECT_H

#include "BaseFunc.h"
#include "Game3DEffectEx.h"
#include <string>
#include <vector>

class C3DTextEffect
{
public:
	C3DTextEffect();
	virtual ~C3DTextEffect();

	void	SetText(const char* pszText, const std::vector<std::string>& setEffect);
	void	Show();

private:
	static void	ShowEffect(int nScreenX, int nScreenY, IGame3DEffect* pEffect);

public:
	char			m_szText[32];
	int				m_nScreenX;
	int				m_nScreenY;
	DWORD			m_dwColor;
	float			m_fScaleX;
	float			m_fScaleZ;
	int				m_nRotateX;
	int				m_nRotateZ;
	int				m_nRotateY;
	int				m_nSpace;
	IGame3DEffect*	m_pEffect;
};

#endif
