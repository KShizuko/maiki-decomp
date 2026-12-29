#include "stdafx.h"
#include "MyShell.h"
#include "DlgTask.h"
#include "GameMsg.h"
#include "Hero.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "GamePlayerSet.h"
#include "WanderNpc.h"
#include "CastleManager.h"
#include "Shop.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
extern CFont*	g_pGameFont ;

const int	TSK_TASKDIALOG_PASSWORD	= 6 ;
const int	TSK_TASKDIALOG_DIGITS	= 7 ;

static void TskPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgTask::CDlgTask(CWnd* pParent )
	: CMyDialog(CDlgTask::IDD, pParent)
{
	m_bMouseMove = false ;
	m_nCloseIndex = 0 ;
	m_nTextAmount = 0 ;
	m_nLinkAmount = 0 ;
	m_nEditAmount = 0 ;
	m_nDlgHeight = 110 ;
	m_nAnswerIndex = 0 ;
	m_nEditIndex = 0 ;
	m_DlgRect = CRect ( 0, 0, 512, 56 ) ;
	m_nEditChange = 0 ;
	m_nTalkMode = 0 ;
	m_idTalkNpc = 0 ;
}


void CDlgTask::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_TASK_EDT_ANSWER, m_TaskEdtAnswer);
	DDX_Control(pDX, 1114, m_TaskBtnAnswer);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_CloseBtn);
}


BEGIN_MESSAGE_MAP(CDlgTask, CMyDialog)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(1114, OnTaskBtnAnswer)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_EN_CHANGE(IDC_TASK_EDT_ANSWER, OnChangeTaskEdtAnswer)
END_MESSAGE_MAP()

LRESULT CDlgTask::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			InitTaskDialog () ;
			m_bMouseMove = false ;
			m_nEditChange = 0 ;
		}
		else
		{
			if ( m_nTalkMode == 1 && m_idTalkNpc )
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( m_idTalkNpc, false ) ;
				if ( pPlayer )
					( ( CWanderNpc* )pPlayer )->Resume () ;
			}
			ResetTaskDialog() ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgTask::OpenTaskDialog ( int nMode )
{
	m_nTalkMode = nMode ;
	EnableWindow ( true ) ;
}

BOOL CDlgTask::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgTask::GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	m_TaskEdtAnswer.Init ( rect.left, rect.top ) ;

	m_TaskBtnAnswer.Init ( rect.left, rect.top, "PublicConfirm") ;
	m_CloseBtn.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_strBg = "TaskTalk" ;

	return TRUE;
}

void CDlgTask::InitTaskDialog()
{
	m_nPicIndex = -1 ;
	m_TaskEdtAnswer.EnableWindow ( false ) ;
	m_TaskBtnAnswer.EnableWindow ( false ) ;
	m_TaskEdtAnswer.SetPasswordType ( false ) ;
	m_TaskEdtAnswer.SetNumber ( false ) ;
	m_TaskEdtAnswer.SetZeroFirst ( false ) ;
	int nAmount = g_objHero.GetTaskDialogLineAmount () ;
	if ( nAmount > 0 )
	{
		m_nAnswerAmount = 0 ;
		for ( int j = 0; j < nAmount; j++ )
		{
			TaskDialogLine* pLine = g_objHero.GetTaskDialogLineByIndex ( j ) ;
			if ( pLine->nType == _TASKDIALOG_LINK || pLine->nType == _TASKDIALOG_EDIT || pLine->nType == TSK_TASKDIALOG_PASSWORD )
				m_nAnswerAmount++ ;
		}
		for ( int i = 0; i < nAmount; i++ )
		{
			TaskDialogLine* pLine = g_objHero.GetTaskDialogLineByIndex ( i ) ;
			switch ( pLine->nType )
			{
			case _TASKDIALOG_TEXT:
				if ( pLine->szStr && m_nTextAmount < 8 )
				{
					strcpy ( m_TaskText[m_nTextAmount].strText, pLine->szStr ) ;
					this->SetLineIndex ( 0 ) ;
					m_nTextAmount++ ;
				}
				break ;
			case _TASKDIALOG_LINK:
				if ( pLine->szStr && m_nLinkAmount < 8 )
				{
					m_nAnswerIndex++ ;
					strcpy ( m_TaskLink[m_nLinkAmount].strText, pLine->szStr ) ;
					this->SetLineIndex ( 1 ) ;
					m_TaskLink[m_nLinkAmount].nIndex = pLine->nIndex ;
					m_nLinkAmount++ ;
				}
				break ;
			case _TASKDIALOG_EDIT:
			case TSK_TASKDIALOG_PASSWORD:
			case TSK_TASKDIALOG_DIGITS:
				{
					m_nAnswerIndex++ ;
					m_nEditIndex = m_nAnswerIndex ;
					m_TaskEdtAnswer.EnableWindow ( true ) ;
					m_TaskBtnAnswer.EnableWindow ( true ) ;
					if ( pLine->nType == TSK_TASKDIALOG_PASSWORD )
					{
						m_TaskEdtAnswer.SetPasswordType ( true ) ;
						m_TaskEdtAnswer.SetFocus () ;
					}
					else if ( pLine->nType == TSK_TASKDIALOG_DIGITS )
					{
						m_TaskEdtAnswer.SetNumber ( true ) ;
						m_TaskEdtAnswer.SetZeroFirst ( false ) ;
						m_TaskEdtAnswer.SetFocus () ;
					}
					strcpy ( m_TaskEdit.strTitle, pLine->szStr ) ;
					m_TaskEdit.nIndex = pLine->nIndex ;
					m_TaskEdit.dwData = pLine->dwData ;
					this->SetLineIndex ( 2 ) ;
					m_nEditAmount++ ;
				}
				break ;
			case _TASKDIALOG_PIC:
				m_nPicIndex = pLine->dwData ;
				m_PicPos.x = pLine->posLine.x;
				m_PicPos.y = pLine->posLine.y;
				break ;
			case _TASKDIALOG_DEFAULT:
				m_idTalkNpc = pLine->dwData ;
				m_nCloseIndex = pLine->nIndex ;
				break ;
			}
		}
		CRect rect ;
		if ( m_nDlgHeight > 235 )
		{
			CDlgTask::GetDlgRect ( rect ) ;
			CMyDialog::MoveWindow ( m_Pnt.x, m_Pnt.y, rect.Width (), m_nDlgHeight, false ) ;
		}
		else
		{
			CDlgTask::GetDlgRect ( rect ) ;
			CMyDialog::MoveWindow ( m_Pnt.x, m_Pnt.y, rect.Width (), 235, false ) ;
		}
	}
}

void CDlgTask::ResetTaskDialog()
{
	m_idTalkNpc = 0 ;
	m_nCloseIndex = 0 ;
	m_nTextAmount = 0 ;
	m_nLinkAmount = 0 ;
	m_nEditAmount = 0 ;
	m_nDlgHeight = 110 ;
	m_nAnswerIndex = 0 ;
	m_nEditIndex = 0 ;
	for(int i =0 ; i< 8; i++)
	{
		strcpy(m_TaskText[i].strText , "");
		strcpy(m_TaskLink[i].strText , "");
	}
	strcpy(m_TaskEdit.strTitle , "");
	m_TaskEdtAnswer.SetWindowText ( NULL ) ;
}

void CDlgTask::SetLineIndex(BYTE btType)
{
	switch ( btType )
	{
	case 0:
		{
			int	nSingle = 0;
			int nLineNum = 0 ;
			int nLineIndex = 1 ;
			m_TaskText[m_nTextAmount].nLineIndex [0] = 0 ;
			int i ;
			for ( i = 0; i < strlen ( m_TaskText[m_nTextAmount].strText ) && nLineIndex < 8; i++ )
			{
				if ( CMyBitmap::IsDBCSLeadByte( m_TaskText[m_nTextAmount].strText, i ) )
				{
					nLineNum += 2;
					i++;
				}
				else
				{
					nLineNum++;
					nSingle++;
				}

				if ( nLineNum >= TEXT_LIMIT )
				{
					if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
					{
						for ( int j = i; j > i - TEXT_LIMIT; j-- )
						{
							if ( m_TaskText[m_nTextAmount].strText[j] == ' ' )
							{
								i -= i - j;
								break;
							}
						}
					}
					if ( nSingle % 2 == 0 )
					{
						nSingle = 0 ;
						nLineNum = 0 ;
						m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i + 1 ;
						nLineIndex++ ;
					}
					else
					{
						i -= nLineNum - TEXT_LIMIT;
						m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i + 1 - ( nLineNum - TEXT_LIMIT );
						nSingle= 0 ;
						nLineNum = 0 ;
						nLineIndex++ ;
					}
				}
			}
			m_TaskText[m_nTextAmount].nLineNum = nLineIndex ;
			if ( nSingle % 2 == 0 )
			{
				m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i + 1 ;
			}
			else
			{
				m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i ;
			}
		}
		break ;
	case 1:
		{
			int	nSingle = 0;
			int nLineNum = 0 ;
			int nLineIndex = 1 ;
			m_TaskLink[m_nLinkAmount].nLineIndex [0] = 0 ;
			int nLastHeight = m_nDlgHeight ;
			int i ;
			for ( i = 0; i < strlen ( m_TaskLink[m_nLinkAmount].strText ) && nLineIndex < 8; i++ )
			{
				if ( CMyBitmap::IsDBCSLeadByte( m_TaskLink[m_nLinkAmount].strText, i ) )
				{
					nLineNum += 2;
					i++;
				}
				else
				{
					nLineNum++;
					nSingle++;
				}

				if ( nLineNum >= LINK_LIMIT )
				{
					if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
					{
						for ( int j = i; j > i - LINK_LIMIT; j-- )
						{
							if ( m_TaskLink[m_nLinkAmount].strText[j] == ' ' )
							{
								i -= i - j;
								break;
							}
						}
					}
					if ( nLineNum != strlen ( m_TaskLink[m_nLinkAmount].strText ) )
						m_nDlgHeight += 18 ;
					if ( nSingle % 2 == 0 )
					{
						nSingle= 0 ;
						nLineNum = 0 ;
						m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i + 1 ;
						nLineIndex++ ;
					}
					else
					{
						i -= nLineNum - TEXT_LIMIT;
						m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i + 1 - ( nLineNum - TEXT_LIMIT );
						nSingle = 0 ;
						nLineNum = 0 ;
						nLineIndex++ ;
					}
				}
			}
			m_TaskLink[m_nLinkAmount].nLineNum = nLineIndex ;
			if ( nSingle % 2 == 0 )
			{
				m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i + 1 ;
			}
			else
			{
				m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i ;
			}
			m_TaskLink[m_nLinkAmount].nLineNum = nLineIndex ;

			m_TaskLink[m_nLinkAmount].Rect = CRect( 40, nLastHeight - 10, 256, m_nDlgHeight + 18 ) ;
			m_nDlgHeight += 18 ;
		}
		break ;
	case 2:
		{
			CRect rect ;
			m_TaskEdtAnswer.GetWindowRect ( rect ) ;
			m_TaskEdtAnswer.MoveWindow ( 130,
										 m_nDlgHeight + 18,
										 rect.Width (),
										 rect.Height (),
										 false ) ;
			m_TaskEdtAnswer.m_EditRect.MoveWindow(130 ,
												m_nDlgHeight +18,
												180,
												18,
												false);
			m_TaskBtnAnswer.MoveWindow ( 130,
										 m_nDlgHeight + 42,
										 50,
										 20,
										 false ) ;
			CDlgTask::GetDlgRect ( rect ) ;
			m_TaskEdtAnswer.ReInit(rect.left,rect.top);
			m_TaskEdtAnswer.SetEditBkID("PublicSashName");
			m_TaskEdtAnswer.SetLimitText ( m_TaskEdit.dwData ) ;
			m_TaskBtnAnswer.ReInit ( rect.left, rect.top ) ;
			m_nDlgHeight += 60 ;
		}
	}
	m_nDlgHeight += 15 ;
}

BOOL CDlgTask::Show()
{
	if ( !m_bShow )
		return true ;
	CMyDialog::Show () ;
	int ShowHeight = 0 ;
	int j = 0;
	int i ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												   m_strBg.c_str (),
												   EXIGENCE_IMMEDIATE ) ;
	CRect rect;
	CDlgTask::GetDlgRect (rect);
	if ( pShowAni != NULL )
	{
			pShowAni->Show( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
			int nHeight = rect.Height () - 168;
			pShowAni->ShowEx( 1,
							  m_Pnt.x,
							  m_Pnt.y + 85,
							  m_DlgRect,
							  m_DlgRect.Width(),
							  nHeight ) ;
			if (nHeight < 0)
				pShowAni->Show(2,m_Pnt.x ,m_Pnt.y + 85);
			else
				pShowAni->Show (2, m_Pnt.x,m_Pnt.y + nHeight + 85);
	}
	else
		return false ;

	IAni* pLineAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												   "TaskTalkLine",
												   EXIGENCE_IMMEDIATE ) ;
	if ( pLineAni != NULL )
		pLineAni->Show ( 0, m_Pnt.x, m_Pnt.y + 113 ) ;

	if ( m_nPicIndex != -1 )
	{
		IAni* FaceAni ;
		if ( m_nTalkMode == 0 )
			FaceAni = RoleDataQuery()->GetNpcFaceIcon ( m_nPicIndex,
														  EXIGENCE_IMMEDIATE ) ;
		else
			FaceAni = RoleDataQuery()->GetPlayerFaceIcon ( m_nPicIndex / 10000 - 1, m_nPicIndex % 10, EXIGENCE_IMMEDIATE ) ;
		if ( FaceAni != NULL )
		{
			m_PicSize = FaceAni->GetSize ( 0 ) ;
			FaceAni->ShowEx ( 0,
							  m_Pnt.x + 15,
							  m_Pnt.y + 15,
							  CRect ( 0, 0, m_PicSize.iWidth, m_PicSize.iHeight ),
							  HEADPIC_WIDTH,
							  HEADPIC_HEIGHT ) ;
		}
	}

	IAni* pHeroFace = RoleDataQuery()->GetPlayerFaceIcon ( g_objHero.GetFace (), g_objHero.GetLook (), EXIGENCE_IMMEDIATE ) ;
	if ( pHeroFace != NULL )
	{
		CMySize sizeFace = pHeroFace->GetSize ( 0 ) ;
		pHeroFace->ShowEx ( 0,
							m_Pnt.x + rect.Width () - 100,
							m_Pnt.y + 121,
							CRect ( 0, 0, sizeFace.iWidth, sizeFace.iHeight ),
							HEADPIC_WIDTH,
							HEADPIC_HEIGHT ) ;
	}

	for ( i = 0; i < m_nTextAmount; i++ )
	{
		for ( j = 0; j < m_TaskText[i].nLineNum; j++ )
		{
			char tempChar[TEXT_LIMIT + 1] = "";
			strncpy ( tempChar,
					  m_TaskText[i].strText + m_TaskText[i].nLineIndex[j],
					  m_TaskText[i].nLineIndex[j + 1] - m_TaskText[i].nLineIndex[j] ) ;
			if ( m_TaskText[i].nLineIndex[j + 1] - m_TaskText[i].nLineIndex[j] == TEXT_LIMIT )
				tempChar[TEXT_LIMIT] = NULL ;
			else
				tempChar[m_TaskText[i].nLineIndex[j + 1] - m_TaskText[i].nLineIndex[j]] = NULL ;
			CMyBitmap::ShowString ( m_Pnt.x + 120,
									m_Pnt.y + 18 + ShowHeight,
									0xffff00,
									tempChar ) ;
			ShowHeight += 18 ;
		}
	}

	for ( i = 0; i < m_nLinkAmount; i++ )
	{
		ShowHeight = 0 ;

		IAni* pMouseAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														   "TaskMouse",
														   EXIGENCE_IMMEDIATE ) ;
		if ( pMouseAni != NULL )
			pMouseAni->Show ( 0, m_Pnt.x + 5, m_Pnt.y + m_TaskLink[i].Rect.top - 8 ) ;

		for ( j = 0; j < m_TaskLink[i].nLineNum; j++ )
		{
			char tempChar[LINK_LIMIT + 1] = "";
			int nLen = abs(m_TaskLink[i].nLineIndex[j + 1] - m_TaskLink[i].nLineIndex[j]);
			strncpy ( tempChar,
					  m_TaskLink[i].strText + m_TaskLink[i].nLineIndex[j],
					  nLen ) ;
			if ( m_TaskLink[i].nLineIndex[j + 1] - m_TaskLink[i].nLineIndex[j] == LINK_LIMIT )
				tempChar[LINK_LIMIT] = NULL ;
			else
				tempChar[m_TaskLink[i].nLineIndex[j + 1] - m_TaskLink[i].nLineIndex[j]] = NULL ;

			if ( m_btCurLink == i && m_bMouseMove )
				CMyBitmap::ShowString ( m_Pnt.x + m_TaskLink[i].Rect.left,
										m_Pnt.y + m_TaskLink[i].Rect.top + ShowHeight + 10,
										0xff0000,
										tempChar ) ;
			else
				CMyBitmap::ShowString ( m_Pnt.x + m_TaskLink[i].Rect.left,
										m_Pnt.y + m_TaskLink[i].Rect.top + ShowHeight + 10,
										0xffffff,
										tempChar ) ;
			ShowHeight += 18 * ( j + 1 ) ;
		}
	}

	if ( m_nEditAmount > 0 )
	{
		if ( m_TaskEdit.strTitle )
		{
			CRect rect, prect ;
			m_TaskEdtAnswer.GetWindowRect ( rect ) ;
			CDlgTask::GetDlgRect ( prect ) ;
			CMyBitmap::ShowString ( m_Pnt.x + ( rect.left - prect.left ),
									m_Pnt.y + ( rect.top - prect.top ) - 18,
									0xffff00,
									m_TaskEdit.strTitle ) ;
		}
		m_TaskEdtAnswer.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TaskBtnAnswer.Show ( m_Pnt.x, m_Pnt.y ) ;
	}

	m_CloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgTask::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_bMouseMove )
	{
		if ( !m_TaskLink[m_btCurLink].Rect.PtInRect ( point ) )
			m_bMouseMove = false ;
	}
	else
	{
		for ( int i = 0; i < m_nLinkAmount; i++ )
		{
			if ( m_TaskLink[i].Rect.PtInRect ( point ) )
			{
				if ( gpDlgShell )
					TskPlaySoundEvent ( 10118 ) ;
				m_bMouseMove = true ;
				m_btCurLink = i ;
				break ;
			}
		}
	}
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgTask::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bMouseMove )
	{
		if ( gpDlgShell )
			TskPlaySoundEvent ( 10113 ) ;
		if ( m_nTalkMode == 0 )
		{
			g_objHero.AnswerTaskDialog ( m_TaskLink[m_btCurLink].nIndex, NULL ) ;
			CDlgTask::EnableWindow( false ) ;
		}
		else
		{
			CDlgTask::EnableWindow( false ) ;
			CastleManagerQuery()->OpenTalk ( m_TaskLink[m_btCurLink].nIndex ) ;
		}
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgTask::OnTaskBtnAnswer()
{
	if ( m_TaskEdtAnswer.GetWindowTextLength () > 0 )
	{
		char strAnswer[256] ;
		m_TaskEdtAnswer.GetWindowText ( strAnswer, 256) ;
		if ( m_TaskEdtAnswer.IsNumber () == 1 )
			RemoveChar ( strAnswer, ',' ) ;
		m_TaskEdtAnswer.SetWindowText("");
		if(!StringCheck(strAnswer))
		{
			const int TASK_EDIT_ERROR = 100500;
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(TASK_EDIT_ERROR));
			return ;
		}
		g_objHero.AnswerTaskDialog ( m_TaskEdit.nIndex, strAnswer ) ;
		CDlgTask::EnableWindow( false ) ;
	}
}

void CDlgTask::ForceClose()
{
	m_nCloseIndex = 0xFF ;
	OnBtnClose () ;
}

void CDlgTask::OnBtnClose()
{
	g_objHero.AnswerTaskDialog ( m_nCloseIndex, NULL ) ;
	CDlgTask::EnableWindow( false ) ;
}

void CDlgTask::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgTask::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgTask::OnRButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonUp(nFlags, point);
}

void CDlgTask::OnBtnHelp()
{
}

void CDlgTask::AfterCreate()
{
	::SendMessage ( m_TaskEdtAnswer.m_hWnd, WM_SETFONT, ( WPARAM )( g_pGameFont ? g_pGameFont->m_hObject : NULL ), TRUE ) ;
}

BOOL CDlgTask::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_TaskEdtAnswer )
		return true ;
	return false ;
}

void CDlgTask::OnChangeTaskEdtAnswer()
{
	if ( m_TaskEdtAnswer.IsNumber () )
	{
		char szText[64] ;
		m_TaskEdtAnswer.GetWindowText ( szText, 64 ) ;
		if ( m_TaskEdtAnswer.GetWindowTextLength () > 0 )
		{
			if ( szText[0] == '0' && strlen ( szText ) > 1 )
			{
				m_TaskEdtAnswer.SetWindowText ( szText + 1 ) ;
				return ;
			}
			m_nEditChange++ ;
			if ( m_nEditChange % 2 != 0 )
			{
				RemoveChar ( szText, ',' ) ;
				InsertComma ( szText ) ;
				m_TaskEdtAnswer.SetWindowText ( szText ) ;
				int nEnd = m_TaskEdtAnswer.GetWindowTextLength () ;
				int nStart = m_TaskEdtAnswer.GetWindowTextLength () ;
				::SendMessage ( m_TaskEdtAnswer.m_hWnd, EM_SETSEL, nStart, nEnd ) ;
				::SendMessage ( m_TaskEdtAnswer.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
			}
		}
	}
}

