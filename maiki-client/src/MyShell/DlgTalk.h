#if !defined(AFX_DLGTALK_H__7B85476C_7BD6_463E_A558_EEE57C74B29A__INCLUDED_)
#define AFX_DLGTALK_H__7B85476C_7BD6_463E_A558_EEE57C74B29A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "MyDialog.h"
#include "MyCombo.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyCheck.h"
#include "MyButton.h"
#include "MenuTalk.h"
#include "DlgTalkTarget.h"
#include "DlgTxtAction.h"


#include "Player.h"

const int _MAX_WORDS_PS = 2 ;

bool	IsChatEmotionLocked	( const char* pszText ) ;
int		MarkChatWords		( const char* pszText, char* pszBuf, int nBufSize ) ;
int		CopyChatWords		( const char* pszText, char* pszBuf, int nBufSize ) ;

class CDlgTalk : public CMyDialog
{
public:
	void SetTalkTarget( CPlayer* pTalkTarget );
	void SetTalkMode( UINT uTalkMode);
	virtual BOOL Show();
	CDlgTalk(CWnd* pParent = NULL);

	UINT				m_uTalkMode ;
	char				m_strTargetName[10][16] ;
	UINT				m_uTargetTalkMode[10] ;
	int					m_nTargetAmount ;
	int					m_nCurTargetIndex ;
	CMenuTalk			m_MenuTalk ;
	CDlgTalkTarget		m_DlgListBox;
	CDlgTxtAction		m_DlgListAction;
	bool				m_bEnter;
private:
	bool				m_bGameMsgEx;
	CBitmap				m_BkBmp ;
	CListBox			m_ListBox ;
	DWORD				m_dwLastTime ;
	int					m_nListAmount ;
	int					m_nListIndex ;
	OBJID				m_TalkPlayerID ;
	UINT				m_uAddBtnMode ;
	UINT				m_uDelIndex ;
	CRect				m_PrgRect[8] ;
	BOOL				m_bMouseMove ;
	bool				m_bData1E7C ;
	std::string			m_strTalkName ;
	std::string			m_strAdMsg ;
	int					m_nBarPosX ;
	int					m_nBarPosY ;
public:
	void DeleteTalkTarget();
	void SetTalkName( const char* pszName, UINT uTalkMode );
	int GetTalkChannel();
	void UpdateVipBtn();
	enum { IDD = IDD_DIALOG_TALK };
	CMyStatic	m_StaTxtAction;
	CMyButton	m_TargetListBtn;
	CMyButton	m_EmotionListBtn;
	CMyButton	m_ViewEquipBtn;
	CMyButton	m_TalkActBtn;
	CMyButton	m_TalkMyChatBtn;
	CMyButton	m_TalkClearBtn;
	CMyButton	m_HideGoodBox;
	CMyCombo	m_TalkDataCob ;
	CMyEdit		m_TalkNameEdt ;
	CMyButton	m_TalkModeImg ;
	CMyButton	m_TalkSendBtn ;
	CMyCheck	m_TalkMipmapBtn ;
	CMyButton	m_TalkHelpBtn ;
	CMyButton	m_TalkPkChk ;
	CMyButton	m_BtnVip ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSetfocusTalkEdtData();
	afx_msg void OnKillfocusTalkEdtData();
	afx_msg void OnChangeTalkData();
	public:
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

public:
	void InsertEmotion(int nEmotion);
	BOOL m_bFocusNameEdt;
	bool GetIsGameMsgEx();
	void SetTalkDlgRgn();
	void CycleTalkChannel( int nDir );
	void CycleTalkTarget( int nDir );
	void SetTalkTargetList();
	void CheckTalkTargetRect();
private:
	void ShowHelpFlash();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTalkBtnSend();
	afx_msg void OnTalkImgMode();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnUpdateTalkEdtName();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTalkChkPk();
	afx_msg void OnTalkChkRun();
	afx_msg void OnTalkBtnMipmap();
	afx_msg void OnTalkBtnHelp();
	afx_msg void OnBtnHidegoods();
	afx_msg void OnTalkClearbtn();
	afx_msg void OnTalkMychat();
	afx_msg void OnTalkBtnViewequip();
	afx_msg void OnTalkBtnTargetlist();
	afx_msg void OnTalkBtnEmotionlist();
	afx_msg void OnBtnVip();
	DECLARE_MESSAGE_MAP()
protected:
	int m_nTextActionIndex;
	DWORD m_dwFlashTime;
	BOOL m_bTestReply;

public:

	friend struct DlgTalkProbe ;
};

#endif
