#if !defined(MK_CHAT_CHATGUI_H)
#define MK_CHAT_CHATGUI_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <map>

class CMyIni;
class CWnd;

extern const char*	g_pszChatGuiIni;

typedef std::map<HWND, int>	MAP_WNDID;

class CChatGui
{
	friend struct CChatGuiProbe;
public:
	CChatGui();
	virtual ~CChatGui();

	void	Init();
	void	PlaceWnd(CWnd* pWnd, int nId);

protected:
	int			m_nSize[7][2];
	BOOL		m_bScale;
	int			m_nReserved40;
	float		m_fScaleX;
	float		m_fScaleY;
	CMyIni*		m_pIni;
	MAP_WNDID	m_mapWnd;
};

extern CChatGui	g_objChatGui;

#endif
