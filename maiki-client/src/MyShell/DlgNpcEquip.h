#if !defined(AFX_DLGNPCEQUIP_H__46045E5D_C390_4D48_9FB2_AC710C9C9CFC__INCLUDED_)
#define AFX_DLGNPCEQUIP_H__46045E5D_C390_4D48_9FB2_AC710C9C9CFC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include <string>

class CDlgNpcEquip : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgNpcEquip(CWnd* pParent = NULL);
private:
	BYTE				m_btTurn ;
	int					m_nRotate ;

	int					m_nMouseMovePosition ;

	OBJID				m_idDummyTemplate ;
	std::string			m_strNobleTip ;

public:
	int GetMouseMovePosition();
	void SetNpcEquip();
	enum { IDD = IDD_DIALOG_NPCEQUIP };
	CMyButton	m_BtnAddContact;
	CMyButton	m_BtnPowerAna;
	CMyStatic	m_StaSharePotency;
	CMyButton	m_BtnGodBless;
	CMyStatic	m_StaFactionTitle;
	CMyStatic	m_StaFaction;
	CMyStatic	m_StaPotency;
	CMyButton	m_BtnLeft;
	CMyButton	m_BtnRight;
	CMyImage	m_ImgNoble;
	CMyCheck	m_ChkPet;
	CMyButton	m_BtnHelp;
	CMyImage	m_ImgVr;
	CMyStatic	m_StaName;
	CMyButton	m_BtnClose;
	CMyImage	m_ImgMount;
	CMyImage	m_ImgWeapon;
	CMyImage	m_ImgMantle;
	CMyImage	m_ImgShoe;
	CMyImage	m_ImgNeck;
	CMyImage	m_ImgHead;
	CMyImage	m_ImgGear;
	CMyImage	m_ImgBody;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnNpcequipClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkPet();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnPowerAna();
	afx_msg void OnBtnAddContact();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNpcEquipProbe ;
};

#endif
