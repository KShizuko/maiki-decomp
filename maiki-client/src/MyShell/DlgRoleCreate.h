#if !defined(AFX_DLGROLECREATE_H__D27F8954_E6C4_407D_9E3D_A4ADF0879630__INCLUDED_)
#define AFX_DLGROLECREATE_H__D27F8954_E6C4_407D_9E3D_A4ADF0879630__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <deque>
#include <string>
#include "MyDialog.h"
#include "MyButton.h"

#include "DlgRoleRegist.h"

class CDlgRoleCreate : public CMyDialog
{
public:
	CDlgRoleCreate(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ReInit();
	void ResetPos();
	virtual BOOL IsCaptureKey();

private:
	int					m_nMoveDir;
	DWORD				m_dwMoveTime;
	int					m_nPosX;
	int					m_nStartX;
	int					m_nMoveRate;
	int					m_nFocusRole;
	int					m_nSelRole;
	BOOL				m_bRoleOver;
	DWORD				m_dwRoleTime;
	CRect				m_rcReturn;
	DWORD				m_dwSceneTime;
	CDlgRoleRegist*		m_pDlgRoleRegist;
	std::deque<std::string>	m_setMusic;
	DWORD				m_dwSpaceTime;
	DWORD				m_dwMusicTime;
	int					m_nPlayCount;
	UINT				m_uMusicIndex;
	int					m_nPlayTimes;
	int					m_nRepeat;
	int					m_nSoundVolume;
	int					m_nMusicVolume;

public:
	enum { IDD = IDD_DIALOG_ROLECREATE };
	CMyButton			m_RoleCreateReturnBtn;
	CMyButton			m_BtnWarriorMale;
	CMyButton			m_BtnWarriorFemale;
	CMyButton			m_BtnMagicMale;
	CMyButton			m_BtnFormaMale;
	CMyButton			m_BtnFormaFemale;
	CMyButton			m_BtnMagicFemale;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL ShowPosAni ( const char* pszTitle, int nFrame, BOOL bLoop, BOOL bNoShow ) ;
	void ShowRole () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnMagicMale();
	afx_msg void OnBtnMagicFemale();
	afx_msg void OnBtnWarriorMale();
	afx_msg void OnBtnWarriorFemale();
	afx_msg void OnBtnFormaMale();
	afx_msg void OnBtnFormaFemale();
	afx_msg void OnRolecreateBtnReturn();
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

	friend struct DlgRoleCreateProbe ;
	friend class CMyShellDlg ;
};

#endif
