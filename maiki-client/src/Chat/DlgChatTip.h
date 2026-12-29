#if !defined(MK_CHAT_DLGCHATTIP_H)
#define MK_CHAT_DLGCHATTIP_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "resource.h"

class CDib;

class CDlgChatTip : public CDialog
{
public:
	CDlgChatTip(CWnd* pParent = NULL);

	void	SetText(const char* pszText);

	enum { IDD = IDD_DIALOG_CHATTIP };

protected:
	char	m_szText[255];
	CDib*	m_pBkDib;

	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()
};

#endif
