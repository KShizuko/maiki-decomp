#if !defined(AFX_DLGSELLTOKEN_H__INCLUDED_)
#define AFX_DLGSELLTOKEN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "3DSimpleRole.h"

class CDlgSellToken : public CMyDialog
{
public:
	CDlgSellToken(CWnd* pParent = NULL);
	virtual BOOL Show();
	void Open();
	void SetItem( OBJID idItem, int nKind );
	void SetCheckResult();
	BYTE GetMode();
	void SetMode( BYTE btMode );
private:
	void ResetInfo();

	BYTE		m_btMode;
	DWORD		m_dwEggCost;
	int			m_nKind;
	OBJID		m_idItem;
	C3DSimpleRole	m_SimpleRole;
	CPoint		m_RolePnt;
	BOOL		m_bChecked;
	BOOL		m_bPass;
	std::vector<std::string>	m_setFailMsg;
	enum { IDD = 446 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaSubTitle;
	CMyStatic	m_StaText4;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyStatic	m_StaInfo;
	CMyStatic	m_StaPet;
	CMyImage	m_ImgItem;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnImgItem();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSellTokenProbe ;
};

#endif
