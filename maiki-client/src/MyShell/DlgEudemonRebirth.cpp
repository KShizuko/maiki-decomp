#include "stdafx.h"
#include "myshell.h"
#include "DlgEudemonRebirth.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "FeatureHub.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudemonRebirth::CDlgEudemonRebirth(CWnd* pParent )
	: CMyDialog(CDlgEudemonRebirth::IDD, pParent)
{
	m_nRow = 0 ;
	m_nPage = 0 ;
	m_nLastPage = 0 ;
	m_pStaQuality[0] = &m_StaQuality1 ;
	m_pStaQuality[1] = &m_StaQuality2 ;
	m_pStaQuality[2] = &m_StaQuality3 ;
	m_pStaQuality[3] = &m_StaQuality4 ;
	m_pStaQuality[4] = &m_StaQuality5 ;
	m_pStaQualityTx[0] = &m_StaQualityTx1 ;
	m_pStaQualityTx[1] = &m_StaQualityTx2 ;
	m_pStaQualityTx[2] = &m_StaQualityTx3 ;
	m_pStaQualityTx[3] = &m_StaQualityTx4 ;
	m_pStaQualityTx[4] = &m_StaQualityTx5 ;
	m_pStaRebirth[0] = &m_StaRebirth1 ;
	m_pStaRebirth[1] = &m_StaRebirth2 ;
	m_pStaRebirth[2] = &m_StaRebirth3 ;
	m_pStaRebirth[3] = &m_StaRebirth4 ;
	m_pStaRebirth[4] = &m_StaRebirth5 ;
	m_pStaRebirthTx[0] = &m_StaRebirthTx1 ;
	m_pStaRebirthTx[1] = &m_StaRebirthTx2 ;
	m_pStaRebirthTx[2] = &m_StaRebirthTx3 ;
	m_pStaRebirthTx[3] = &m_StaRebirthTx4 ;
	m_pStaRebirthTx[4] = &m_StaRebirthTx5 ;
	m_pStaClaim[0] = &m_StaClaim1 ;
	m_pStaClaim[1] = &m_StaClaim2 ;
	m_pStaClaim[2] = &m_StaClaim3 ;
	m_pStaClaim[3] = &m_StaClaim4 ;
	m_pStaClaimTx[0] = &m_StaClaimTx1 ;
	m_pStaClaimTx[1] = &m_StaClaimTx2 ;
	m_pStaClaimTx[2] = &m_StaClaimTx3 ;
	m_pStaClaimTx[3] = &m_StaClaimTx4 ;
	m_pImgBack[0] = &m_ImgBack1 ;
	m_pImgBack[1] = &m_ImgBack2 ;
	m_pImgBack[2] = &m_ImgBack3 ;
	m_pImgBack[3] = &m_ImgBack4 ;
	m_pImgBack[4] = &m_ImgBack5 ;
	m_pImgHead[0] = &m_ImgHead1 ;
	m_pImgHead[1] = &m_ImgHead2 ;
	m_pImgHead[2] = &m_ImgHead3 ;
	m_pImgHead[3] = &m_ImgHead4 ;
	m_pImgHead[4] = &m_ImgHead5 ;
	m_pStaClaim[4] = &m_StaClaim5 ;
	m_pStaClaimTx[4] = &m_StaClaimTx5 ;
	m_pBtnOne[0] = &m_BtnOne1 ;
	m_pBtnOne[1] = &m_BtnOne2 ;
	m_pBtnOne[2] = &m_BtnOne3 ;
	m_pBtnOne[3] = &m_BtnOne4 ;
	m_pBtnOne[4] = &m_BtnOne5 ;
	m_pBtnMax[0] = &m_BtnMax1 ;
	m_pBtnMax[1] = &m_BtnMax2 ;
	m_pBtnMax[2] = &m_BtnMax3 ;
	m_pBtnMax[3] = &m_BtnMax4 ;
	m_pBtnMax[4] = &m_BtnMax5 ;
}


void CDlgEudemonRebirth::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3167, m_StaClaimTx5);
	DDX_Control(pDX, 3155, m_StaClaim5);
	DDX_Control(pDX, 3154, m_StaRebirthTx5);
	DDX_Control(pDX, 3153, m_StaRebirth5);
	DDX_Control(pDX, 3151, m_StaQuality5);
	DDX_Control(pDX, 3152, m_StaQualityTx5);
	DDX_Control(pDX, 1197, m_ImgBack5);
	DDX_Control(pDX, 1452, m_ImgHead5);
	DDX_Control(pDX, 1195, m_BtnOne5);
	DDX_Control(pDX, 1196, m_BtnMax5);
	DDX_Control(pDX, 1451, m_ImgHead4);
	DDX_Control(pDX, 1450, m_ImgHead3);
	DDX_Control(pDX, 1449, m_ImgHead2);
	DDX_Control(pDX, 1448, m_ImgHead1);
	DDX_Control(pDX, 1194, m_ImgBack4);
	DDX_Control(pDX, 1193, m_ImgBack3);
	DDX_Control(pDX, 1192, m_ImgBack2);
	DDX_Control(pDX, 1190, m_ImgBack1);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2343, m_StaStock);
	DDX_Control(pDX, 3148, m_StaRebirthTx4);
	DDX_Control(pDX, 3147, m_StaRebirth4);
	DDX_Control(pDX, 3142, m_StaRebirthTx3);
	DDX_Control(pDX, 3141, m_StaRebirth3);
	DDX_Control(pDX, 3136, m_StaRebirthTx2);
	DDX_Control(pDX, 3135, m_StaRebirth2);
	DDX_Control(pDX, 3130, m_StaRebirthTx1);
	DDX_Control(pDX, 3129, m_StaRebirth1);
	DDX_Control(pDX, 3146, m_StaQualityTx4);
	DDX_Control(pDX, 3145, m_StaQuality4);
	DDX_Control(pDX, 3140, m_StaQualityTx3);
	DDX_Control(pDX, 3139, m_StaQuality3);
	DDX_Control(pDX, 3134, m_StaQualityTx2);
	DDX_Control(pDX, 3133, m_StaQuality2);
	DDX_Control(pDX, 3128, m_StaQualityTx1);
	DDX_Control(pDX, 3127, m_StaQuality1);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 3150, m_StaClaimTx4);
	DDX_Control(pDX, 3149, m_StaClaim4);
	DDX_Control(pDX, 3144, m_StaClaimTx3);
	DDX_Control(pDX, 3143, m_StaClaim3);
	DDX_Control(pDX, 3138, m_StaClaimTx2);
	DDX_Control(pDX, 3137, m_StaClaim2);
	DDX_Control(pDX, 3132, m_StaClaimTx1);
	DDX_Control(pDX, 3131, m_StaClaim1);
	DDX_Control(pDX, 2487, m_BtnPageUp);
	DDX_Control(pDX, 1191, m_BtnPageDown);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1188, m_BtnOne4);
	DDX_Control(pDX, 1186, m_BtnOne3);
	DDX_Control(pDX, 1184, m_BtnOne2);
	DDX_Control(pDX, 1182, m_BtnOne1);
	DDX_Control(pDX, 1189, m_BtnMax4);
	DDX_Control(pDX, 1187, m_BtnMax3);
	DDX_Control(pDX, 1185, m_BtnMax2);
	DDX_Control(pDX, 1183, m_BtnMax1);
	DDX_Control(pDX, 1181, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEudemonRebirth, CMyDialog)
	ON_BN_CLICKED(1181, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1191, OnBtnPageDown)
	ON_BN_CLICKED(2487, OnBtnPageUp)
END_MESSAGE_MAP()

BOOL CDlgEudemonRebirth::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaStock.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDown.IsWindowEnabled () )
			m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUp.IsWindowEnabled () )
			m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			m_pImgBack[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pImgHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaQuality[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaRebirth[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaClaim[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnOne[i]->IsWindowEnabled () )
				m_pBtnOne[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnMax[i]->IsWindowEnabled () )
				m_pBtnMax[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaQualityTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaRebirthTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaClaimTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

BOOL CDlgEudemonRebirth::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161182 ) ) ;
	m_StaStock.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaStock.SetFontColor ( 0xC69608 ) ;
	m_StaStock.SetFontSize ( 7, 14 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPage.SetFontColor ( 0xC69608 ) ;
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pStaQuality[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaQuality[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 140722 ) ) ;
		m_pStaQualityTx[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaRebirth[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaRebirth[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 161184 ) ) ;
		m_pStaRebirthTx[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaClaim[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaClaim[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 161185 ) ) ;
		m_pStaClaimTx[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pImgBack[i]->Init ( rect.left, rect.top, "newptmb", 2, -1, "NULL" ) ;
		m_pImgHead[i]->Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
		m_pImgHead[i]->SetItemPos ( 0xC9 ) ;
		m_pBtnOne[i]->Init ( rect.left, rect.top, "newliqu", 0, 0, "NULL", 0 ) ;
		m_pBtnMax[i]->Init ( rect.left, rect.top, "newmax", 0, 0, "NULL", 0 ) ;
	}
	m_strBg = "hiephoffswlcd" ;
	return TRUE ;
}

void CDlgEudemonRebirth::ResetRows()
{
	if ( !m_bCreated )
		return ;
	m_StaStock.SetWindowText ( NULL ) ;
	m_StaPage.SetWindowText ( NULL ) ;
	m_BtnPageDown.EnableWindow ( false ) ;
	m_BtnPageDown.EnableWindow ( true ) ;
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pImgHead[i]->EnableWindow ( false ) ;
		m_pImgHead[i]->InsertImage ( "newptmb", 0, 0, false, 0xFF ) ;
		m_pImgHead[i]->DelImageEffect ( "", 0 ) ;
		m_pImgBack[i]->EnableWindow ( false ) ;
		CDlgEudemonRebirth::SetRowColor ( i, 0xA5AAAD, 0xFF9600 ) ;
		m_pImgBack[i]->InsertImage ( "newptmb", 0, 0, false, 0xFF ) ;
		m_pStaQuality[i]->EnableWindow ( false ) ;
		m_pStaRebirth[i]->EnableWindow ( false ) ;
		m_pStaClaim[i]->EnableWindow ( false ) ;
		m_pStaQualityTx[i]->SetWindowText ( NULL ) ;
		m_pStaRebirthTx[i]->SetWindowText ( NULL ) ;
		m_pStaClaimTx[i]->SetWindowText ( NULL ) ;
		m_pBtnOne[i]->EnableWindow ( false ) ;
		m_pBtnMax[i]->EnableWindow ( false ) ;
	}
}

void CDlgEudemonRebirth::Refresh()
{
	CDlgEudemonRebirth::ResetRows () ;
	int nDataD4 = 0, nDataD8 = 0 ;
	float fStock = 0 ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fStock ) ;
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161183 ), ( int )fStock ) ;
	m_StaStock.SetWindowText ( szText ) ;
	int nAmount = g_objHero.GetListItemAmount ( 0 ) ;
	if ( nAmount % 5 == 0 )
		m_nLastPage = nAmount / 5 ;
	else
		m_nLastPage = nAmount / 5 + 1 ;
	if ( m_nLastPage < m_nPage + 1 )
		m_nLastPage = m_nPage + 1 ;
	sprintf ( szText, "%d/%d", m_nPage + 1, m_nLastPage ) ;
	m_StaPage.SetWindowText ( szText ) ;
	int nStart = m_nPage * 5 ;
	int nEnd = nAmount ;
	if ( nAmount - nStart > 5 )
		nEnd = nStart + 5 ;
	for ( int i = nStart ; i < nEnd ; i ++ )
	{
		CItem* pItem = g_objHero.GetListItem ( i, 0 ) ;
		int nRow = i % 5 ;
		if ( pItem == NULL )
			continue ;
		m_pImgHead[nRow]->EnableWindow ( true ) ;
		m_pStaQuality[nRow]->EnableWindow ( true ) ;
		m_pStaRebirth[nRow]->EnableWindow ( true ) ;
		m_pStaClaim[nRow]->EnableWindow ( true ) ;
		m_pBtnOne[nRow]->EnableWindow ( true ) ;
		m_pBtnMax[nRow]->EnableWindow ( true ) ;
		if ( pItem->QueryEudemonInfo () == NULL || pItem->QueryEudemonInfo ()->m_bMonsterDie == 0 )
		{
			m_pImgHead[nRow]->InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), true, 0xFF ) ;
			m_pBtnOne[nRow]->ChangeImage ( "newliqu" ) ;
			m_pBtnOne[nRow]->SetTipShow ( ( char* )"", 0xFFFFFF ) ;
			m_pBtnMax[nRow]->ChangeImage ( "newmax" ) ;
			m_pBtnMax[nRow]->SetTipShow ( ( char* )"", 0xFFFFFF ) ;
		}
		else
		{
			m_pImgHead[nRow]->InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), false, 0xFF ) ;
			m_pBtnOne[nRow]->ChangeImage ( "newliqu_gray" ) ;
			m_pBtnOne[nRow]->SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161186 ), 0xFFFFFF ) ;
			m_pBtnMax[nRow]->ChangeImage ( "newmax_gray" ) ;
			m_pBtnMax[nRow]->SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161186 ), 0xFFFFFF ) ;
		}
		if ( pItem->HasRank () )
		{
			m_pImgBack[nRow]->InsertImage ( "xjbianban", 0, 0, false, 0xFF ) ;
			CDlgEudemonRebirth::SetRowColor ( nRow, 0, 0xFFFFFF ) ;
		}
		else
		{
			m_pImgBack[nRow]->InsertImage ( "newptmb", 0, 0, false, 0xFF ) ;
			CDlgEudemonRebirth::SetRowColor ( nRow, 0xA5AAAD, 0xFF9600 ) ;
		}
		m_pStaQualityTx[nRow]->SetWindowText ( pItem->GetRankName () ) ;
		OBJID idType = pItem->GetTypeID () ;
		IRoleDataEx* pRoleDataEx = RoleDataQueryEx () ;
		int nData14 = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData14 : 0 ;
		int nLimit = pRoleDataEx->GetMergeInfo ( idType ) + nData14 ;
		int nRebirth = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData274 : 0 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161156 ), nRebirth, nLimit ) ;
		m_pStaRebirthTx[nRow]->SetWindowText ( szText ) ;
		int nLeft ;
		if ( 30 - ( int )( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData18 : 0 ) < 0 )
			nLeft = 0 ;
		else
			nLeft = 30 - ( int )( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData18 : 0 ) ;
		sprintf ( szText, "%d", nLeft ) ;
		m_pStaClaimTx[nRow]->SetWindowText ( szText ) ;
	}
	int nLastPage ;
	if ( g_objHero.GetListItemAmount ( 0 ) % 5 == 0 )
		nLastPage = g_objHero.GetListItemAmount ( 0 ) / 5 ;
	else
		nLastPage = g_objHero.GetListItemAmount ( 0 ) / 5 + 1 ;
	m_BtnPageUp.EnableWindow ( m_nPage + 1 > 1 ) ;
	m_BtnPageDown.EnableWindow ( m_nPage + 1 < nLastPage ) ;
}

void CDlgEudemonRebirth::OnBtnPageDown()
{
	if ( m_nPage + 1 < m_nLastPage )
	{
		m_nPage = m_nPage + 1 ;
		CDlgEudemonRebirth::Refresh () ;
	}
}

void CDlgEudemonRebirth::OnBtnPageUp()
{
	if ( m_nPage != 0 )
	{
		m_nPage = m_nPage - 1 ;
		CDlgEudemonRebirth::Refresh () ;
	}
}

BOOL CDlgEudemonRebirth::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			CRect rcOne, rcMax ;
			::GetWindowRect ( m_pBtnOne[i]->m_hWnd, rcOne ) ;
			::GetWindowRect ( m_pBtnMax[i]->m_hWnd, rcMax ) ;
			if ( ::PtInRect ( rcOne, pt ) || ::PtInRect ( rcMax, pt ) )
			{
				int nIndex = m_nPage * 5 + i ;
				if ( g_objHero.GetListItem ( nIndex, 0 ) )
				{
					if ( ::PtInRect ( rcOne, pt ) )
					{
						CDlgEudemonRebirth::Claim ( nIndex, 1 ) ;
						break ;
					}
					else if ( ::PtInRect ( rcMax, pt ) )
					{
						CDlgEudemonRebirth::Claim ( nIndex, 2 ) ;
						break ;
					}
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgEudemonRebirth::Claim(int nIndex, int nMode)
{
	CItem* pItem = g_objHero.GetListItem ( nIndex, 0 ) ;
	if ( pItem == NULL )
		return ;
	if ( pItem->QueryEudemonInfo () != NULL && pItem->QueryEudemonInfo ()->m_bMonsterDie != 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161162 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	if ( pItem->QueryEudemonInfo () != NULL && ( int )pItem->QueryEudemonInfo ()->m_dwData18 >= 30 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161217 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	OBJID idType = pItem->GetTypeID () ;
	IRoleDataEx* pRoleDataEx = RoleDataQueryEx () ;
	int nData14 = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData14 : 0 ;
	int nLimit = pRoleDataEx->GetMergeInfo ( idType ) + nData14 ;
	int nRebirth = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData274 : 0 ;
	if ( nRebirth >= nLimit )
	{
		char szText[256] = "" ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		const char* pszName = pItem->GetName () ;
		sprintf ( szText, pDataSet->GetStr ( 161187 ), pszName ) ;
		g_objGameMsg.AddMsg ( szText, 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	int nDataD4 = 0, nDataD8 = 0 ;
	float fStock = 0 ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fStock ) ;
	if ( ( int )fStock < 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161188 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	m_nRow = nIndex % 5 ;
	if ( nMode == 1 )
	{
		IFeatureHub* pHub = FeatureHubQuery () ;
		pHub->Send1032Query ( 2, pItem->GetID (), 1 ) ;
	}
	else if ( nMode == 2 )
	{
		int nAmount = CDlgEudemonRebirth::GetMaxAmount ( pItem->GetID () ) ;
		IFeatureHub* pHub = FeatureHubQuery () ;
		pHub->Send1032Query ( 2, pItem->GetID (), nAmount ) ;
	}
	else
		return ;
	FeatureHubQuery ()->Send1032_6B () ;
}

void CDlgEudemonRebirth::SetRowColor(int nRow, DWORD dwLabelColor, DWORD dwTextColor)
{
	if ( nRow < 0 || nRow >= ROW_AMOUNT )
		return ;
	m_pStaQuality[nRow]->SetFontColor ( dwLabelColor ) ;
	m_pStaRebirth[nRow]->SetFontColor ( dwLabelColor ) ;
	m_pStaClaim[nRow]->SetFontColor ( dwLabelColor ) ;
	m_pStaQualityTx[nRow]->SetFontColor ( dwTextColor ) ;
	m_pStaRebirthTx[nRow]->SetFontColor ( dwTextColor ) ;
	m_pStaClaimTx[nRow]->SetFontColor ( dwTextColor ) ;
}

int CDlgEudemonRebirth::GetMaxAmount(OBJID idItem)
{
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem == NULL )
		return 0 ;
	int nDataD4 = 0, nDataD8 = 0 ;
	float fStock = 0 ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fStock ) ;
	OBJID idType = pItem->GetTypeID () ;
	IRoleDataEx* pRoleDataEx = RoleDataQueryEx () ;
	int nData14 = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData14 : 0 ;
	int nLimit = pRoleDataEx->GetMergeInfo ( idType ) + nData14 ;
	int nData18 = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData18 : 0 ;
	int nAmount = ( int )fStock ;
	if ( nAmount >= 30 - nData18 )
		nAmount = 30 - ( pItem->QueryEudemonInfo () ? ( int )pItem->QueryEudemonInfo ()->m_dwData18 : 0 ) ;
	nLimit -= pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData274 : 0 ;
	if ( nAmount >= nLimit )
		nAmount = nLimit ;
	return nAmount ;
}

void CDlgEudemonRebirth::ShowClaimEffect()
{
	if ( m_nRow < 0 || m_nRow >= ROW_AMOUNT )
		return ;
	std::string strEffect[ROW_AMOUNT] = { "petadd021", "petadd022", "petadd023", "petadd024", "petadd025" } ;
	m_pImgHead[m_nRow]->AddImageEffect ( strEffect[m_nRow].c_str (), 0, false ) ;
}

LRESULT CDlgEudemonRebirth::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			m_nPage = 0 ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case 0x0C:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0C, 0 ) ;
			break ;
		case 0x0D:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0D, lParam ) ;
			break ;
		case 0x0F:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0B, 0xC9 ) ;
			break ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

OBJID CDlgEudemonRebirth::GetHoverItemID()
{
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		CRect rc ;
		::GetWindowRect ( m_pImgHead[i]->m_hWnd, rc ) ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		if ( ::PtInRect ( rc, pt ) )
		{
			CItem* pItem = g_objHero.GetListItem ( m_nPage * 5 + i, 0 ) ;
			if ( pItem )
				return pItem->GetID () ;
		}
	}
	return 0 ;
}

void CDlgEudemonRebirth::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgEudemonRebirth::OnBtnHelp()
{
}
