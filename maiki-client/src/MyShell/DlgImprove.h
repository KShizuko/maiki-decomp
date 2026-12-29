#if !defined(AFX_DLGIMPROVE_H__4370C54E_32A0_46F7_88CC_0E4A60256C90__INCLUDED_)
#define AFX_DLGIMPROVE_H__4370C54E_32A0_46F7_88CC_0E4A60256C90__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CItem ;

class CDlgImprove : public CMyDialog
{
public:
	CDlgImprove(CWnd* pParent = NULL);
	BYTE				m_bFlash ;
	DWORD				m_dwFlashTime ;
private:
	int					m_nIconRealID ;
	OBJID				m_GoodID ;
	OBJID				m_GemID ;
	CItem*				m_pItemCopy ;
	CItem*				m_pGemItem ;
	BOOL				m_bForging ;
	OBJID				m_idGemType ;
	BOOL				m_bShowGem ;

public:
	void SetImproveType(int nType) { m_nImproveType = nType;}
	void OnCloseB();
	void ResetImproveDlg();
	DWORD GetMouseMoveId();
	void SetPickUpState(int nIconRealID );
	virtual BOOL Show();
	enum { IDD = IDD_DIALOG_IMPROVE };
	CMyImage	m_ImgForge;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgSword;
	CMyButton	m_BtnHelp;
	CMyButton	m_ImproveBtnCloseB;
	CMyButton	m_ImproveBtnClose;
	CMyImage	m_ImproveImaGood;
	CMyImage	m_ImproveImaGem;
	CMyButton	m_ImproveBtnImp;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	int m_nImproveType;
	void InsertGem( bool bPickInOk );
	void ShowNpcEffect( int nData );
	void TestForgeEffect( const char* pszEffect );
	void ShowGemIcon( OBJID idType );
	void PlayForgeEffect( const char* pszEffect );
	virtual BOOL OnInitDialog();
	afx_msg void OnImproveImaGem();
	afx_msg void OnImproveImaGood();
	afx_msg void OnImproveBtnImp();
	afx_msg void OnImproveBtnClose();
	afx_msg void OnDoubleclickedImproveImaGem();
	afx_msg void OnDoubleclickedImproveImaGood();
	afx_msg void OnImproveBtnCloseb();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgImproveProbe ;
	friend class CMyShellDlg ;
};

#endif
