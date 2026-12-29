#if !defined(AFX_DLGEUDPURCHASEASK_H__INCLUDED_)
#define AFX_DLGEUDPURCHASEASK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "3DSimpleRole.h"

class CDlgEudPurchaseAsk : public CMyDialog
{
public:
	CDlgEudPurchaseAsk(CWnd* pParent = NULL);

	virtual BOOL Show();
	void SetEudemon ( OBJID idItem );

private:
	OBJID			m_idItem;
	int				m_nPetX;
	int				m_nPetY;
	C3DSimpleRole	m_SimpleRole;
	BYTE			m_btTurn;
	int				m_nRotate;

public:
	enum { IDD = 475 };
	CMyImage	m_ImgCrown;
	CMyButton	m_BtnTurnR;
	CMyButton	m_BtnTurnL;
	CMyStatic	m_StaName;
	CMyStatic	m_StaPetName;
	CMyStatic	m_StaTypeName;
	CMyStatic	m_StaData2B0;
	CMyStatic	m_StaAmountLimit;
	CMyStatic	m_StaMonsterName;
	CMyStatic	m_StaPrice;
	CMyImage	m_ImgMoney;
	CMyImage	m_ImgPet;
	CMyImage	m_ImgInfo02;
	CMyImage	m_ImgInfo01;
	CMyButton	m_BtnAgree;
	CMyButton	m_BtnRefuse;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnRefuse();
	afx_msg void OnBtnAgree();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudPurchaseAskProbe ;
};

#endif
