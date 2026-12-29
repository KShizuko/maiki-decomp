#if !defined(AFX_DLGENEMY_H__E4498A99_19F7_4CEE_9D80_068A76748954__INCLUDED_)
#define AFX_DLGENEMY_H__E4498A99_19F7_4CEE_9D80_068A76748954__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "DlgEnmState.h"
#include "DlgSchoolList.h"
#include <list>
#include <string>

struct ENEMY_LIST_INFO
{
	int			nStatus ;
	std::string	strName ;
};

const int ENEMY_LIST_AMOUNT = 7 ;

class CDlgEnemy : public CMyDialog
{
public:
	virtual BOOL Show();
	void SetEnemyState();
	void SetEnemyList ();

	CDlgEnemy(CWnd* pParent = NULL);
private:
	std::list<ENEMY_LIST_INFO>	m_lstInfo ;
	int					m_nFirstIndex ;
	DWORD				m_dwFlashTime[ENEMY_LIST_AMOUNT] ;
	BOOL				m_bFlash[ENEMY_LIST_AMOUNT] ;
	ENEMY_LIST_INFO		m_EnemyInfo[ENEMY_LIST_AMOUNT] ;
	BYTE				m_bListTip ;
	int					m_nTsStatus;
	int					m_nCurPage ;
	int					m_nLastPage ;
	int					m_nCurrentQueryIndex ;
public:
	std::string			m_strTalkName ;
	void DeleteFriend(int nType);
	void DeleteEnemy();
	void SetTeacherBtn();
	void PopCurListChk();
	void SetTsList();
	int m_iShowMode;
	int GetShowMode() {return m_iShowMode;}
	int					m_nSchoolOffset ;
	BYTE				m_bTrackMode ;
	void SetFriendList();
	void DismissStudent();
	void LeaveTeacher();
	void GetListName(int nIndex, char* pszName);
	const char* GetCurName();
	int GetCurIndex() {return m_nCurrentQueryIndex;}
	void RefreshTsList();
	void SetSchoolmateList();
	void UpdateMessageCount();
	void SetContactList(BOOL bResetPage);
	void UpdateTeacherInfo();
	void SetTrackMode(BYTE bTrack);
	CDlgEnmState		m_DlgEnmState ;
	CDlgSchoolList		m_DlgSchoolList;

	enum { IDD = IDD_DIALOG_ENEMY };
	CMyButton	m_BtnPageUp2;
	CMyButton	m_BtnPageDown2;
	CMyButton	m_BtnContactFriend;
	CMyCheck	m_ContactListChk;
	CMyButton	m_EnemyBtnClose2;
	CMyButton	m_BtnHelp2;
	CMyCheck	m_SchoolmateListChk;
	CMyStatic	m_Sta7AB;
	CMyStatic	m_Sta7AA;
	CMyButton	m_BtnRelation;
	CMyImage	m_ImgTeacherFace;
	CMyImage	m_Img5F5;
	CMyStatic	m_StaTeacherName;
	CMyStatic	m_StaTeacherInfo;
	CMyStatic	m_StaTeacherLevel;
	CMyStatic	m_Sta7A5;
	CMyStatic	m_StaTeacherData58;
	CMyStatic	m_Sta7A7;
	CMyButton	m_BtnFellow;
	CMyStatic	m_StaListInfo;
	CMyCheck	m_BusinessListChk;
	CMyStatic	m_StaMessage;
	CMyButton	m_BtnDetail;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnPageUp;
	CMyStatic	m_StaTitle;
	CMyButton	m_TeacherBtn;
	CMyButton	m_DelStuBtn;
	CMyCheck	m_TeacherListChk;
	CMyCheck	m_EnemyListChk;
	CMyCheck	m_FriendListChk;
	CMyButton	m_AddBtn;
	CMyButton	m_EnemyBtnClose;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaName[ENEMY_LIST_AMOUNT];
	CMyButton	m_BtnMessage[ENEMY_LIST_AMOUNT];
	CMyImage	m_ImgBusiness[ENEMY_LIST_AMOUNT];

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void SetTeacherStatus();
	BOOL TestRow();
	void SetPage();
	void ShowList();
	void ShowSelect();
	void OpenRowMessage(int nRow);
	void ShowNameTip();
	void SetTeacherPage(BYTE bTeacher, int nMode);
	void SetListTip(BYTE bTip);
	void ResizeSchool(int bRestore);

	virtual BOOL OnInitDialog();
	afx_msg void OnEnemyBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnEnemyBtnFriend();
	afx_msg void OnEnemyBtnAdd();
public:
	afx_msg void OnEnemyBtnEnemy();
	afx_msg void OnEnemyBtnContact();
protected:
	afx_msg void OnEnemyBtnTeacher();
	afx_msg void OnBtnTeacher();
	afx_msg void OnBtnDelstudent();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnDetail();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnEnemyBtnBusiness();
	afx_msg void OnBtnFellow();
	afx_msg void OnBtnRelation();
	afx_msg void OnEnemyBtnSchoolmate();
	afx_msg void OnBtnContactFriend();
	afx_msg void OnBtnEnemyTrack();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEnemyProbe ;
};

#endif
