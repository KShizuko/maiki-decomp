#if !defined(AFX_DLGCONFIRM_H__0189EE5F_CBB9_4DEF_AAAE_E426A36ECF9D__INCLUDED_)
#define AFX_DLGCONFIRM_H__0189EE5F_CBB9_4DEF_AAAE_E426A36ECF9D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include <vector>
#include <math.h>
#include "3DSimpleRole.h"

const int TRADE_CONFIRM = 0 ;
const int TEAMJOIN_CONFIRM = 1 ;
const int TEAMINVITE_CONFIRM = 2 ;
const int FACTIONJOIN_CONFIRM = 3 ;
const int FACTIONINVITE_CONFIRM = 4 ;
const int MONEYDROP_CONFIRM = 5 ;
const int FRIENDDEL_CONFIRM = 6 ;
const int TALKDEL_CONFIRM = 7 ;
const int FACTIONOUT_CONFIRM = 8 ;
const int FACTIONSUB_CONFIRM = 9 ;
const int MPCBOOTHADD_CONFIRM = 10 ;
const int MPCBOOTHCHG_CONFIRM = 11 ;
const int FACTIONDEL_CONFIRM = 12 ;
const int BOOTHOPEN_CONFIRM = 13 ;
const int MPCCOURT_CONFIRM = 14 ;
const int IMPTITEM_CONFIRM = 15 ;
const int DROPITEM_CONFIRM = 16 ;
const int TACKOFF_CONFIRM = 17 ;
const int JOINDICE_CONFIRM = 18 ;
const int OUTDICE_CONFIRM = 19 ;
const int ENEMYDEL_CONFIRM = 20 ;
const int RESOURCE_CONFIRM = 21 ;
const int EXIT_CONFIRM = 22 ;
const int EMPTYMSG_CONFIRM = 23 ;
const int WARNING_CONFIRM = 24 ;
const int ROLECREATE_CONFIRM = 25 ;
const int ACTION_CONFIRM = 26 ;
const int FRIENDADD_CONFIRM = 27 ;
const int FRIENDADDSUC_CONFIRM = 28 ;
const int SPLITITEM_CONFIRM = 29 ;
const int TEACHER_CONFIRM = 30;
const int STUDENT_CONFIRM = 31;
const int MONSTERDROP_CONFIRM = 32;
const int TEAMDISMISS_CONFIRM = 33;
const int CHECKOUT_MONSTEREGG = 34;
const int FACTIONADDALLY_CONFIRM = 35;
const int FACTIONADDENEMY_CONFIRM = 36;
const int CONFIRM_TYPE_37 = 37 ;
const int CONFIRM_TYPE_38 = 38 ;
const int CONFIRM_TYPE_39 = 39 ;
const int CONFIRM_TYPE_40 = 40 ;
const int CONFIRM_TYPE_41 = 41, CONFIRM_TYPE_42 = 42, CONFIRM_TYPE_43 = 43, CONFIRM_TYPE_44 = 44, CONFIRM_TYPE_45 = 45 ;
const int CONFIRM_TYPE_46 = 46, CONFIRM_TYPE_47 = 47, CONFIRM_TYPE_48 = 48, CONFIRM_TYPE_49 = 49, CONFIRM_TYPE_50 = 50 ;
const int CONFIRM_TYPE_51 = 51, CONFIRM_TYPE_52 = 52, CONFIRM_TYPE_53 = 53, CONFIRM_TYPE_54 = 54, CONFIRM_TYPE_55 = 55 ;
const int CONFIRM_TYPE_56 = 56, CONFIRM_TYPE_57 = 57, CONFIRM_TYPE_58 = 58, CONFIRM_TYPE_59 = 59, CONFIRM_TYPE_60 = 60 ;
const int CONFIRM_TYPE_61 = 61, CONFIRM_TYPE_62 = 62, CONFIRM_TYPE_63 = 63, CONFIRM_TYPE_64 = 64, CONFIRM_TYPE_65 = 65 ;
const int CONFIRM_TYPE_66 = 66, CONFIRM_TYPE_67 = 67, CONFIRM_TYPE_68 = 68, CONFIRM_TYPE_69 = 69, CONFIRM_TYPE_70 = 70 ;
const int CONFIRM_TYPE_71 = 71, CONFIRM_TYPE_72 = 72, CONFIRM_TYPE_73 = 73, CONFIRM_TYPE_74 = 74, CONFIRM_TYPE_75 = 75 ;
const int CONFIRM_TYPE_76 = 76, CONFIRM_TYPE_77 = 77, CONFIRM_TYPE_78 = 78, CONFIRM_TYPE_79 = 79, CONFIRM_TYPE_80 = 80 ;
const int CONFIRM_TYPE_81 = 81, CONFIRM_TYPE_82 = 82, CONFIRM_TYPE_83 = 83, CONFIRM_TYPE_84 = 84, CONFIRM_TYPE_85 = 85 ;
const int CONFIRM_TYPE_TEXT = 999999 ;

const int ACTION_MSG_WIDTH = 20 ;

struct CONFIRM_KEYWORD
{
	char	szText[52] ;
	DWORD	dwColor ;
};

inline int NobilityGoldToEmoney ( DWORD dwGold )
{
	return ( int )ceil ( ( double )( __int64 )dwGold * 1.369863e-5f ) ;
}

class CDlgConfirm : public CMyDialog
{
public:
	BOOL SetConfirmDlg ( UINT uType, const char* strName = NULL, OBJID TargetID = 0, DWORD dwData = 0 );
	virtual BOOL Show();
	CDlgConfirm(CWnd* pParent = NULL);

	void	SetButtons(int nMode);
	void	ShowConfirmTextMLine(int nLineWidth, int nFontSize, int nPosY, int nPosX, DWORD dwColor, bool bText2);
	char*	GetConfirmText()	{return m_strText;}
	UINT	GetConfirmType()	{return m_uType;}
	void	SetRichText(int nIconWidth, int nIconHeight);
	void	AddKeyword(const char* pszText, DWORD dwColor);
	int		GetTextLeft(const char* pszText, int nFontSize);
	void	NotifyClose();
	void	OffsetButtons(int x, int y);
	void	SetNameText(const char* pszText);
	DWORD				m_dwData0E0 ;
	BYTE				m_bData0E4 ;
	DWORD				m_dwData0E8 ;
private:
	CPoint				m_ptRole ;
	C3DSimpleRole		m_SimpleRole ;
public:
	DWORD				m_dwData17C ;
private:
	OBJID				m_idItemType ;
	char				m_szName[128] ;
	int					m_nIconWidth ;
	int					m_nIconHeight ;
	BOOL				m_bRichText ;
	char				m_strText[256] ;
	char				m_strText2[256] ;
	int					m_nLeftLeft ;
	UINT				m_uType ;
	int					m_nEdtNum ;
	DWORD				m_dwEndTime ;
	int					m_nSkip ;
	OBJID				m_TargetID ;
public:
	char				m_szText428[256] ;
private:
	int					m_nLine ;
	BOOL				m_bLine[10] ;
	CRect				m_rcBtnOk ;
	CRect				m_rcBtnCancel ;
	CRect				m_rcBtnSpecial ;
	CRect				m_rcEdtName ;
	CRect				m_rcBtnExercise ;
	int					m_nWidth ;
	BYTE				m_bData5A8 ;
	std::vector<CONFIRM_KEYWORD>	m_setKeyword ;
public:
	enum { IDD = IDD_DIALOG_CONFIRM };
	CMyButton			m_ConfirmBtnExercise ;
	CMyButton			m_ConfirmBtnPartner ;
	CMyButton			m_ConfirmBtnRegister ;
	CMyStatic			m_ConfirmStaRole ;
	CMyImage			m_ConfirmImg ;
	CMyEdit				m_ConfirmEdtData;
	CMyEdit				m_ConfirmEdtName;
	CMyButton m_ConfirmBtnOk ;
	CMyButton m_ConfirmBtnCancel ;
	CMyButton m_ConfirmBtnSpecial ;

	public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnConfirmBtnOk();
	afx_msg void OnConfirmBtnCancel();
	afx_msg void OnChangeConfirmEdtData();
	afx_msg void OnConfirmBtnSpecial();
	afx_msg void OnConfirmBtnRegister();
	afx_msg void OnConfirmBtnPartner();
	afx_msg void OnConfirmBtnExercise();
	DECLARE_MESSAGE_MAP()

	friend struct DlgConfirmProbe ;
};

#endif
