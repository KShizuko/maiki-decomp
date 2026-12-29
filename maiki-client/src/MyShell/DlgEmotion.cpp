#include "stdafx.h"
#include "myshell.h"
#include "DlgEmotion.h"

#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int _XAMOUNT = 10;

const int	EMO_ON_EMOTION_INSERT	= 0xAB ;

CDlgEmotion::CDlgEmotion(CWnd* pParent )
	: CMyDialog(CDlgEmotion::IDD, pParent)
{
	m_nCurSelEmotion = -1;
}

BEGIN_MESSAGE_MAP(CDlgEmotion, CMyDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

BOOL CDlgEmotion::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	int nHeight = GetRowAmount ( RoleDataQuery()->GetEmotionAmount (), _XAMOUNT ) * 32 ;
	this->MoveWindow ( 280, 680 - nHeight, 320, nHeight, TRUE ) ;
	CRect rect;
	CMyDialog::GetDlgRect (rect);
	m_rcDlg = rect ;
	return TRUE;
}

LRESULT CDlgEmotion::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE && wParam)
		CMyDialog::ArrangeTop () ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEmotion::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
		if (pShowAni == NULL)
			return FALSE;
		CRect rect;
		CMyDialog::GetDlgRect (rect);
		pShowAni->ShowEx (0, m_Pnt.x, m_Pnt.y, NULL, rect.right - rect.left, rect.bottom - rect.top, 0, 0);
		m_nCurSelEmotion = g_objGameMsg.ShowEmotionWnd (m_Pnt.x, m_Pnt.y, 0, _XAMOUNT, GetRowAmount ( RoleDataQuery()->GetEmotionAmount (), _XAMOUNT ));
	}
	return TRUE;
}

void CDlgEmotion::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_nCurSelEmotion != -1)
	{
		const char* pszSound = g_objFontScale.GetString(this, CDlgEmotion::IDD, "SoundEmotion");
		if (pszSound && pszSound[0] != 0)
			RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
		CDlgEmotion::GetParent()->PostMessage (WM_MY_MESSAGE, EMO_ON_EMOTION_INSERT, m_nCurSelEmotion);
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CDlgEmotion::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgEmotion::GetParent()->PostMessage( WM_MOUSEMOVE, nFlags, lParam ) ;

	CMyDialog::OnMouseMove(nFlags, point);
}
