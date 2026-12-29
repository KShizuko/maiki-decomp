#if !defined(MK_CHAT_CHATLISTCTRL_H)
#define MK_CHAT_CHATLISTCTRL_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "IChatInfoManager.h"
#include "Dib.h"

class CChatListCtrl : public CListCtrl, public IChatNotify
{
public:
	CChatListCtrl();
	virtual ~CChatListCtrl();

public:
	BOOL	Init();
	void	Refresh();
	void	AddItem(const char* pszName, DWORD dwLook, int nType, int nState);
	void	InsertSession(const char* pszName, const char* pszLook, const char* pszType, const char* pszState);
	int		FindItem(const char* pszSessionName, int nType);
	void	DrawFace(int nItem, HDC hdc, RECT rect, int nLook, int nType, int nState);

	virtual void	OnChatNotify(int nType, DWORD dwData, DWORD dwParam);

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

protected:
	BOOL	m_bReserved44;
	BOOL	m_bTick;
	BOOL	m_bLeft;
	CDib	m_dibBk;

	afx_msg void OnItemdblclick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPaint();
	afx_msg void OnDblclk(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	DECLARE_MESSAGE_MAP()
};

#endif
