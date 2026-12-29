#if !defined(AFX_DLGSETUP_CHAT_H__268FACCF_8378_4FB6_8E3C_8B5D60EA7581__INCLUDED_)
#define AFX_DLGSETUP_CHAT_H__268FACCF_8378_4FB6_8E3C_8B5D60EA7581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include <string>
#include <vector>
#include "MyImage.h"
#include "MyCheck.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyStatic.h"
#include "MySlider.h"
#include "MyGrid.h"

class CDlgSetup_Chat : public CMyDialog
{
public:
	void PopupCurNameChk();
	std::vector<unsigned short>	m_setFontSize;
	std::vector<std::string>	m_setFontName;
	int m_nBlackNameTop;
	int m_nCurFontSize;
	int m_nCurFontName;
	int m_nChatSetMode;
	void SetBlackNameStatic();
	void SetChatMode();
	void ChangeColorImg(int nColorIndex);
	unsigned short m_usCurChannel;
	DWORD m_dwColor[10];
	int m_nColorLog[5];
	BOOL m_bColorImg;
	void ResetData();
	void Show( int x, int y);
	int m_nCurBlackName;
	DWORD m_dwBlackNameData;
	char m_szBlackName[64];
	CDlgSetup_Chat(CWnd* pParent = NULL);
	void SetChannelStatusAll();
	void SetChatFont();
	void SetBlackNameEdit(const char* pszName, DWORD dwData);
	void AddBlackNameConfirmed();

	enum { IDD = IDD_DIALOG_SETUP_CHAT };
	CMyButton	m_BtnCustomize;
	CMyCheck	m_BtnChannelSet;
	CMyImage	m_ImgFontSet;
	CMyStatic	m_StaFontSize;
	CMyStatic	m_StaFontName;
	CMyCheck	m_ChkChatBg;
	CMyButton	m_BtnFontSizeAdd;
	CMyButton	m_BtnFontSizeSub;
	CMyButton	m_BtnFontNameAdd;
	CMyButton	m_BtnFontNameSub;
	CMyCheck	m_ChkName8;
	CMyCheck	m_ChkName7;
	CMySlider	m_SliderBlackName;
	CMyButton	m_BtnBlackNameUp;
	CMyButton	m_BtnBlackNameDown;
	CMyGrid		m_GridColor;
	CMyImage	m_ImgBlackName;
	CMyImage	m_ImgChannel;
	CMyImage	m_ImgColor;
	CMyCheck	m_ChkName6;
	CMyCheck	m_ChkName5;
	CMyCheck	m_ChkName4;
	CMyCheck	m_ChkName3;
	CMyCheck	m_ChkName2;
	CMyCheck	m_ChkName1;
	CMyEdit	m_EditBlackName;
	CMyButton	m_BtnDelBlackName;
	CMyCheck	m_BtnBlackName;
	CMyButton	m_BtnAddBlackName;
	CMyCheck	m_ChkTeam;
	CMyCheck	m_ChkSec;
	CMyCheck	m_ChkPub;
	CMyCheck	m_ChkFriend;
	CMyCheck	m_ChkBan;
	CMyCheck	m_BtnColorSet;
	CMyImage	m_ImgColor1;
	CMyImage	m_ImgColor2;
	CMyImage	m_ImgColor3;
	CMyImage	m_ImgColor4;
	CMyImage	m_ImgColor5;
	CMyImage	m_ImgColor6;
	CMyImage	m_ImgColor7;
	CMyImage	m_ImgColor8;
	CMyImage	m_ImgColor9;
	CMyImage	m_ImgColor10;
	CMyImage	m_ImgFriend;
	CMyImage	m_ImgPub;
	CMyImage	m_ImgSec;
	CMyImage	m_ImgTeam;
	CMyImage	m_ImgBan;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

protected:
	void EnableColorImg(BOOL bFlag);
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBan();
	afx_msg void OnBtnColor1();
	afx_msg void OnBtnColor10();
	afx_msg void OnBtnColor2();
	afx_msg void OnBtnColor3();
	afx_msg void OnBtnColor4();
	afx_msg void OnBtnColor5();
	afx_msg void OnBtnColor6();
	afx_msg void OnBtnColor7();
	afx_msg void OnBtnColor8();
	afx_msg void OnBtnColor9();
	afx_msg void OnBtnFriend();
	afx_msg void OnBtnPub();
	afx_msg void OnBtnSec();
	afx_msg void OnBtnTeam();
	afx_msg void OnBtnChannelset();
	afx_msg void OnBtnColorset();
	afx_msg void OnChkBan();
	afx_msg void OnChkFriend();
	afx_msg void OnChkPub();
	afx_msg void OnChkSec();
	afx_msg void OnChkTeam();
	afx_msg void OnBtnAddblackname();
	afx_msg void OnBtnBlackname();
	afx_msg void OnBtnChatlog();
	afx_msg void OnBtnDelblackname();
	afx_msg void OnChkName1();
	afx_msg void OnChkName2();
	afx_msg void OnChkName3();
	afx_msg void OnChkName4();
	afx_msg void OnChkName5();
	afx_msg void OnChkName6();
	afx_msg void OnBtnBlackNameUp();
	afx_msg void OnBtnBlackNameDown();
	afx_msg void OnChkName7();
	afx_msg void OnChkName8();
	afx_msg void OnBtnFontNameSub();
	afx_msg void OnBtnFontNameAdd();
	afx_msg void OnBtnFontSizeSub();
	afx_msg void OnBtnFontSizeAdd();
	afx_msg void OnChkChatBg();
	afx_msg void OnBtnCustomize();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSetupChatProbe ;
};

#endif
