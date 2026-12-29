#if !defined(MK_CHAT_DLGCHAT_H)
#define MK_CHAT_DLGCHAT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "resource.h"
#include "IChatInfoManager.h"
#include "BaseDialog.h"
#include "ChatButton.h"
#include "DlgEmotion.h"
#include "DlgChatTip.h"
#include "DlgChatText.h"
#include <string>
#include <vector>

class CDib;

#include "DlgChatDef.h"

class CDlgChat : public CBaseDialog, public IChatNotify
{
public:
	CDlgChat(CWnd* pParent = NULL);
	virtual ~CDlgChat();

public:
	int			GetFocusState();
	void		OnReturn();
	void		SetLook(DWORD dwLook);
	DWORD		GetLook();
	void		Init(const char* pszName, DWORD dwLook, int eChatType);
	void		SetName(const char* pszName);
	const char*	GetName();
	void		SetSpeaker(const char* pszName);
	void		SetType(int eChatType);
	int			GetType();
	void		Close();
	void		AddMsg(const char* pszText, const char* pszMsg, BOOL bSelf);
	void		Refresh();

public:
	void		ShowTipInfo(TIP_INFO tip);

public:
	virtual void	OnChatNotify(int nType, DWORD dwData, DWORD dwParam);

protected:
	void		AddText(const char* pszText, int nMode, BOOL bLine, CHAT_TEXT_FORMAT* pFormat);
	char*		FormatText(const char* pszText);
	void		MoveEmotion();
	void		ShowInfo();
	bool		GetTitleText(int nTitle, char* pszText);
	void		ShowTip(POINT pt, RECT rcItem, const char* pszText);
	void		GetTitleBmp(int nTitle, std::string& strTitle);
	void		MaskText(char* pszText);

public:
	enum { IDD = IDD_DIALOG_CHAT };

	DWORD			m_dwInfoTime;
	std::string		m_strName;
	std::string		m_strSpeaker;
	int				m_nType;
	DWORD			m_dwLook;
	CDlgEmotion		m_dlgEmotion;
	CDlgChatTip		m_dlgTip;
	CDib*			m_pBkDib;
	CDlgChatText	m_dlgOutput;
	CDlgChatText	m_dlgInput;
	TIP_INFO		m_tip;
	BOOL			m_bTip;
	DWORD			m_dwUnused720;
	BOOL			m_bShowInfo;
	std::vector<CHAT_MSG>	m_setMsg;
	CChatButton		m_btnAddr;
	CStatic			m_staSelfTitle;
	CStatic			m_staTargetTitle;
	CChatButton		m_btnTrade;
	CChatButton		m_btnDetail;
	CStatic			m_staLevelValue;
	CStatic			m_staLevel;
	CStatic			m_staMate;
	CStatic			m_staPowerValue;
	CStatic			m_staPower;
	CStatic			m_staFamily;
	CStatic			m_staLegion;
	CStatic			m_staInput;
	CStatic			m_staOutput;
	CChatButton		m_btnClose2;
	CStatic			m_staSelfFace;
	CStatic			m_staTargetFace;
	CStatic			m_staTitle;
	CChatButton		m_btnHelp;
	CChatButton		m_btnClose;
	CChatButton		m_btnLog;
	CChatEdit		m_editUnused1;
	CChatEdit		m_editUnused2;
	CChatButton		m_btnSend;
	CChatButton		m_btnEmotion;
	CChatButton		m_btnBlacklist;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnSend();
	afx_msg void OnBtnEmotion();
	afx_msg void OnBtnLog();
	afx_msg void OnBtnBlacklist();
	afx_msg void OnBtnAddr();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnMove(int x, int y);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnClose2();
	afx_msg void OnBtnDetail();
	afx_msg void OnPaint();
	afx_msg void OnBtnTrade();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()
};

#endif
