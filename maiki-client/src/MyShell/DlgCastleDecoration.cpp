#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleDecoration.h"

#include "CastleManager.h"
#include "MyGameDataImp.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCastleDecoration::CDlgCastleDecoration(CWnd* pParent )
	: CMyDialog(CDlgCastleDecoration::IDD, pParent)
{
	m_pImgItem[0] = &m_ImgItem1 ;
	m_pImgItem[1] = &m_ImgItem2 ;
	m_pImgItem[2] = &m_ImgItem3 ;
	m_pImgItem[3] = &m_ImgItem4 ;
	m_pImgItem[4] = &m_ImgItem5 ;
	m_pImgItem[5] = &m_ImgItem6 ;
	m_pBtnStoneBuy[0] = &m_BtnStoneBuy1 ;
	m_pBtnStoneBuy[1] = &m_BtnStoneBuy2 ;
	m_pBtnStoneBuy[2] = &m_BtnStoneBuy3 ;
	m_pBtnStoneBuy[3] = &m_BtnStoneBuy4 ;
	m_pBtnStoneBuy[4] = &m_BtnStoneBuy5 ;
	m_pBtnStoneBuy[5] = &m_BtnStoneBuy6 ;
	m_pBtnGoldBuy[0] = &m_BtnGoldBuy1 ;
	m_pBtnGoldBuy[1] = &m_BtnGoldBuy2 ;
	m_pBtnGoldBuy[2] = &m_BtnGoldBuy3 ;
	m_pBtnGoldBuy[3] = &m_BtnGoldBuy4 ;
	m_pBtnGoldBuy[4] = &m_BtnGoldBuy5 ;
	m_pBtnGoldBuy[5] = &m_BtnGoldBuy6 ;
	m_pChkMode[0] = &m_ChkBuy ;
	m_pChkMode[1] = &m_ChkRemove ;
	m_bKeepSel = false ;
	m_bViewRole = false ;
	m_nViewLook = 0 ;
	m_nMode = 0 ;
	m_idUnit = 0 ;
	m_nPage = 0 ;
	m_nSel = 1 ;
}


void CDlgCastleDecoration::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2640, m_StaPage);
	DDX_Control(pDX, 2632, m_StaNameBg);
	DDX_Control(pDX, 1626, m_BtnRotate);
	DDX_Control(pDX, 2639, m_SliList);
	DDX_Control(pDX, 2638, m_BtnPrev);
	DDX_Control(pDX, 2635, m_StaTypeText);
	DDX_Control(pDX, 2629, m_StaType);
	DDX_Control(pDX, 2636, m_StaPosText);
	DDX_Control(pDX, 2630, m_StaPos);
	DDX_Control(pDX, 2628, m_StaName);
	DDX_Control(pDX, 2637, m_StaAreaText);
	DDX_Control(pDX, 2631, m_StaArea);
	DDX_Control(pDX, 1598, m_LstUnit);
	DDX_Control(pDX, 2627, m_ImgView);
	DDX_Control(pDX, 2633, m_BtnMove);
	DDX_Control(pDX, 1625, m_BtnGo);
	DDX_Control(pDX, 2634, m_BtnRemove);
	DDX_Control(pDX, 2626, m_BtnNext);
	DDX_Control(pDX, 2610, m_StaLine);
	DDX_Control(pDX, 1189, m_ImgItem6);
	DDX_Control(pDX, 1188, m_ImgItem5);
	DDX_Control(pDX, 1187, m_ImgItem4);
	DDX_Control(pDX, 1186, m_ImgItem3);
	DDX_Control(pDX, 1185, m_ImgItem2);
	DDX_Control(pDX, 2625, m_ImgItem1);
	DDX_Control(pDX, 2612, m_ChkRemove);
	DDX_Control(pDX, 2611, m_ChkBuy);
	DDX_Control(pDX, 2624, m_BtnGoldBuy6);
	DDX_Control(pDX, 2622, m_BtnGoldBuy5);
	DDX_Control(pDX, 2620, m_BtnGoldBuy4);
	DDX_Control(pDX, 2618, m_BtnGoldBuy3);
	DDX_Control(pDX, 2616, m_BtnGoldBuy2);
	DDX_Control(pDX, 2614, m_BtnGoldBuy1);
	DDX_Control(pDX, 2623, m_BtnStoneBuy6);
	DDX_Control(pDX, 2621, m_BtnStoneBuy5);
	DDX_Control(pDX, 2619, m_BtnStoneBuy4);
	DDX_Control(pDX, 2617, m_BtnStoneBuy3);
	DDX_Control(pDX, 2615, m_BtnStoneBuy2);
	DDX_Control(pDX, 2613, m_BtnStoneBuy1);
	DDX_Control(pDX, 2606, m_StaMaxText);
	DDX_Control(pDX, 2602, m_StaMax);
	DDX_Control(pDX, 2609, m_StaKindText);
	DDX_Control(pDX, 2604, m_StaKind);
	DDX_Control(pDX, 2600, m_StaTotalText);
	DDX_Control(pDX, 2607, m_StaTotal);
	DDX_Control(pDX, 2608, m_StaTypesText);
	DDX_Control(pDX, 2603, m_StaTypes);
	DDX_Control(pDX, 2605, m_StaPlacedText);
	DDX_Control(pDX, 2601, m_StaPlaced);
}


BEGIN_MESSAGE_MAP(CDlgCastleDecoration, CMyDialog)
	ON_BN_CLICKED(2611, OnChkBuy)
	ON_BN_CLICKED(2612, OnChkRemove)
	ON_BN_CLICKED(2626, OnBtnNext)
	ON_BN_CLICKED(1625, OnBtnGo)
	ON_BN_CLICKED(2633, OnBtnMove)
	ON_BN_CLICKED(2634, OnBtnRemove)
	ON_BN_CLICKED(2638, OnBtnPrev)
	ON_BN_CLICKED(1626, OnBtnRotate)
END_MESSAGE_MAP()

void CDlgCastleDecoration::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	m_StaPlaced.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_StaPlacedText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_StaTypes.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_StaTypesText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_StaLine.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkBuy.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkRemove.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	for ( int i = 0; i < CASTLEDECORATION_ITEMS; i++ )
	{
		if ( m_pImgItem[i]->IsWindowEnabled () )
			m_pImgItem[i]->Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
		if ( m_pBtnStoneBuy[i]->IsWindowEnabled () )
			m_pBtnStoneBuy[i]->Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
		if ( m_pBtnGoldBuy[i]->IsWindowEnabled () )
			m_pBtnGoldBuy[i]->Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	}
	if ( m_BtnPrev.IsWindowEnabled () )
		m_BtnPrev.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnNext.IsWindowEnabled () )
		m_BtnNext.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_StaPage.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaNameBg.IsWindowEnabled () )
		m_StaNameBg.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_ImgView.IsWindowEnabled () )
		m_ImgView.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaName.IsWindowEnabled () )
		m_StaName.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaType.IsWindowEnabled () )
		m_StaType.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaTypeText.IsWindowEnabled () )
		m_StaTypeText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaPos.IsWindowEnabled () )
		m_StaPos.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaPosText.IsWindowEnabled () )
		m_StaPosText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnGo.IsWindowEnabled () )
		m_BtnGo.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnMove.IsWindowEnabled () )
		m_BtnMove.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnRemove.IsWindowEnabled () )
		m_BtnRemove.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnRotate.IsWindowEnabled () )
		m_BtnRotate.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_LstUnit.IsWindowEnabled () )
		m_LstUnit.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_SliList.IsWindowEnabled () )
		m_SliList.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( !m_ImgView.IsWindowEnabled () )
		return ;
	CRect rect ;
	::GetWindowRect ( m_ImgView.m_hWnd, rect ) ;
	ScreenToClient ( rect ) ;
	if ( m_bViewRole && m_nViewLook != 0 )
	{
		CMyPos posScr = { x + rect.left + m_Pnt.x, y + rect.top + m_Pnt.y } ;
		m_objRole.ShowNpc ( m_nViewLook, posScr, 0, 0, 0, 1.0f ) ;
		return ;
	}
	if ( m_idViewType == 0 )
		return ;
	IAni* pAni = CastleManagerQuery ()->LoadAni ( m_idViewType ) ;
	if ( pAni == NULL )
		return ;
	int nFrame = 0 ;
	if ( pAni->GetFrameAmount () > 1 )
		nFrame = ::TimeGet () / 100 % pAni->GetFrameAmount () ;
	if ( pAni->GetFrame ( nFrame ) )
		pAni->Show ( nFrame, rect.left + x + m_Pnt.x, rect.top + y + m_Pnt.y, 0, 0 ) ;
}

BOOL CDlgCastleDecoration::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_dwColorTotal = strtol ( GameDataSetQuery()->GetStr ( 160869 ), NULL, 16 ) ;
	m_dwColorText = strtol ( GameDataSetQuery()->GetStr ( 160870 ), NULL, 16 ) ;
	m_dwColorItem = strtol ( GameDataSetQuery()->GetStr ( 160866 ), NULL, 16 ) ;
	m_dwColorAmount = strtol ( GameDataSetQuery()->GetStr ( 160867 ), NULL, 16 ) ;
	m_dwColorChild = strtol ( GameDataSetQuery()->GetStr ( 160868 ), NULL, 16 ) ;
	m_dwColorUnused = strtol ( GameDataSetQuery()->GetStr ( 160869 ), NULL, 16 ) ;

	m_StaTotal.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTotal.SetWindowText ( GameDataSetQuery()->GetStr ( 160806 ) ) ;
	m_StaTotal.SetFontColor ( m_dwColorTotal ) ;
	m_StaTotal.SetFontName ( 1 ) ;
	m_StaTotalText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTotalText.SetFontColor ( m_dwColorTotal ) ;
	m_StaTotalText.SetFontName ( 1 ) ;
	m_StaPlaced.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPlaced.SetWindowText ( GameDataSetQuery()->GetStr ( 160787 ) ) ;
	m_StaPlaced.SetFontColor ( m_dwColorText ) ;
	m_StaPlaced.SetFontName ( 1 ) ;
	m_StaPlacedText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPlacedText.SetFontColor ( m_dwColorText ) ;
	m_StaPlacedText.SetFontName ( 1 ) ;
	m_StaMax.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMax.SetWindowText ( GameDataSetQuery()->GetStr ( 160788 ) ) ;
	m_StaMax.SetFontColor ( m_dwColorText ) ;
	m_StaMax.SetFontName ( 1 ) ;
	m_StaMaxText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMaxText.SetFontColor ( m_dwColorText ) ;
	m_StaMaxText.SetFontName ( 1 ) ;
	m_StaTypes.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTypes.SetWindowText ( GameDataSetQuery()->GetStr ( 160789 ) ) ;
	m_StaTypes.SetFontColor ( m_dwColorText ) ;
	m_StaTypes.SetFontName ( 1 ) ;
	m_StaTypesText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTypesText.SetFontColor ( m_dwColorText ) ;
	m_StaTypesText.SetFontName ( 1 ) ;
	m_StaKind.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKind.SetWindowText ( GameDataSetQuery()->GetStr ( 160790 ) ) ;
	m_StaKind.SetFontColor ( m_dwColorText ) ;
	m_StaKind.SetFontName ( 1 ) ;
	m_StaKindText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKindText.SetFontColor ( m_dwColorText ) ;
	m_StaKindText.SetFontName ( 1 ) ;
	m_StaLine.Init ( rect.left, rect.top, 0, NULL, "alc_division1", 0 ) ;
	m_StaLine.SetWindowText ( "" ) ;
	m_ChkBuy.Init ( rect.left, rect.top, "alc_b_sbuy", 2, "NULL" ) ;
	m_ChkRemove.Init ( rect.left, rect.top, "alc_b_sbo", 2, "NULL" ) ;
	for ( int i = 0; i < CASTLEDECORATION_ITEMS; i++ )
	{
		m_pImgItem[i]->Init ( rect.left, rect.top, NULL, ITEMICON24_IMAGE, 0xBF, "alc_itemk" ) ;
		m_pImgItem[i]->SetImgZoom ( 1 ) ;
		m_pImgItem[i]->SetMiniSize ( 0x40 ) ;
		m_pImgItem[i]->SetItemPos ( 0xBF ) ;
		m_pBtnStoneBuy[i]->Init ( rect.left, rect.top, "alc_stonebuy", 0, 0, "NULL", 0 ) ;
		m_pBtnGoldBuy[i]->Init ( rect.left, rect.top, "alc_goldbuy", 0, 0, "NULL", 0 ) ;
	}
	m_BtnPrev.Init ( rect.left, rect.top, "PosTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnNext.Init ( rect.left, rect.top, "PosTurnR", 0, 0, "NULL", 0 ) ;
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_ImgView.Init ( rect.left, rect.top, NULL, 2, -1, "alc_mapk" ) ;
	m_StaName.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaName.SetFontName ( 1 ) ;
	m_StaName.SetFontColor ( 0xFFFFFF ) ;
	m_StaType.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaType.SetWindowText ( GameDataSetQuery()->GetStr ( 160811 ) ) ;
	m_StaType.SetFontName ( 1 ) ;
	m_StaType.SetFontColor ( m_dwColorText ) ;
	m_StaTypeText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTypeText.SetFontName ( 1 ) ;
	m_StaTypeText.SetFontColor ( m_dwColorText ) ;
	m_StaPos.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPos.SetWindowText ( GameDataSetQuery()->GetStr ( 160812 ) ) ;
	m_StaPos.SetFontName ( 1 ) ;
	m_StaPos.SetFontColor ( m_dwColorText ) ;
	m_StaPosText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPosText.SetFontName ( 1 ) ;
	m_StaPosText.SetFontColor ( m_dwColorText ) ;
	m_StaArea.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaArea.SetWindowText ( GameDataSetQuery()->GetStr ( 160813 ) ) ;
	m_StaArea.SetFontName ( 1 ) ;
	m_StaArea.SetFontColor ( m_dwColorText ) ;
	m_StaAreaText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAreaText.SetFontName ( 1 ) ;
	m_StaAreaText.SetFontColor ( m_dwColorText ) ;
	m_StaNameBg.Init ( rect.left, rect.top, 0, NULL, "LineBg", 0 ) ;
	m_StaNameBg.SetWindowText ( "" ) ;
	m_BtnGo.Init ( rect.left, rect.top, "alc_but_qw", 0, 0, "NULL", 2 ) ;
	m_BtnMove.Init ( rect.left, rect.top, "alc_but_yd", 0, 0, "NULL", 2 ) ;
	m_BtnRemove.Init ( rect.left, rect.top, "alc_but_cq", 0, 0, "NULL", 2 ) ;
	m_BtnRotate.Init ( rect.left, rect.top, "alc_but_xz", 0, 0, "NULL", 2 ) ;
	m_SliList.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	m_LstUnit.Init ( rect.left, rect.top, "alc_info1", 1, &m_SliList ) ;
	m_LstUnit.SetOffset ( CPoint ( -5, -10 ) ) ;
	m_LstUnit.SetParentCob ( this ) ;
	m_SliList.SetSliderValue ( 0, TRUE ) ;
	m_SliList.SetParentWnd ( &m_LstUnit ) ;
	m_SliList.SetOffset ( -5, 0 ) ;
	m_SliList.SetThumbSize ( 0x10 ) ;

	return TRUE;
}

void CDlgCastleDecoration::ClearInfo()
{
	if ( !m_bCreated )
		return ;
	m_nPage = 0 ;
	m_nViewLook = 0 ;
	m_idViewType = 0 ;
	m_StaPlacedText.SetWindowText ( NULL ) ;
	m_StaTypesText.SetWindowText ( NULL ) ;
	m_StaPage.SetWindowText ( NULL ) ;
	m_ImgView.RemoveImage () ;
	m_LstUnit.ClearItems () ;
	m_StaName.SetWindowText ( NULL ) ;
	m_StaTypeText.SetWindowText ( NULL ) ;
	m_StaPosText.SetWindowText ( NULL ) ;
	m_StaAreaText.SetWindowText ( NULL ) ;
	EnableMode ( 0, false ) ;
	EnableMode ( 1, false ) ;
}

void CDlgCastleDecoration::Refresh()
{
	ClearInfo () ;
	char szText[256] ;
	memset ( szText, 0L, sizeof ( szText ) ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160814 ), ( WORD )CastleManagerQuery ()->GetUnitAmount () ) ;
	m_StaPlacedText.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160815 ), GetTypeAmount () ) ;
	m_StaTypesText.SetWindowText ( szText ) ;
	if ( m_nMode == 0 )
		ShowBuyPage () ;
	else if ( m_nMode == 1 )
		ShowRemoveList () ;
}

int CDlgCastleDecoration::GetTypeAmount()
{
	std::vector<DWORD> setType ;
	int nAmount = ( WORD )CastleManagerQuery ()->GetUnitAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CastleUnit* pUnit = CastleManagerQuery ()->GetUnitByIndex ( i ) ;
		if ( pUnit == NULL )
			continue ;
		if ( std::find ( setType.begin (), setType.end (), pUnit->dwData14 ) == setType.end () )
			setType.push_back ( pUnit->dwData14 ) ;
	}
	return setType.size () ;
}

void CDlgCastleDecoration::OnChkBuy()
{
	SetMode ( 0 ) ;
	m_nMode = 0 ;
	Refresh () ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 591, 0x10 ) ;
}

void CDlgCastleDecoration::OnChkRemove()
{
	SetMode ( 1 ) ;
	m_nMode = 1 ;
	Refresh () ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 591, 0 ) ;
}

void CDlgCastleDecoration::SelectItem(CastleUnit* pUnit)
{
	m_nViewLook = 0 ;
	m_idViewType = 0 ;
	if ( pUnit == NULL )
	{
		int nItem = 0 ;
		int nChild = 0 ;
		m_LstUnit.GetLineItem ( m_LstUnit.GetCurIndex (), &nItem, &nChild ) ;
		pUnit = ( CastleUnit* )m_LstUnit.GetItemData ( nItem, nChild ) ;
		if ( pUnit == NULL )
			return ;
	}
	m_idUnit = pUnit->id ;
	if ( pUnit->pszName != NULL && strlen ( pUnit->pszName ) != 0 )
		m_StaName.SetWindowText ( pUnit->pszName ) ;
	if ( pUnit->pszKind != NULL && strlen ( pUnit->pszKind ) != 0 )
		m_StaTypeText.SetWindowText ( pUnit->pszKind ) ;
	char szText[256] ;
	memset ( szText, 0L, sizeof ( szText ) ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160821 ), pUnit->nPosX, pUnit->nPosY ) ;
	m_StaPosText.SetWindowText ( szText ) ;
	m_StaAreaText.SetWindowText ( "" ) ;
	m_bViewRole = false ;
	int nKind = CastleManagerQuery ()->GetKind ( pUnit->idType ) ;
	if ( nKind == 3 || nKind == 4 || nKind == 5 )
	{
		CastleUnitNameInfo* pInfo = MyGameDataImpQuery ()->GetNpcInfo ( pUnit->idType / 10 % 1000 ) ;
		if ( pInfo )
		{
			m_bViewRole = true ;
			m_nViewLook = pInfo->dwData1C ;
		}
	}
	else
		m_idViewType = pUnit->idType ;
	if ( CastleManagerQuery ()->IsTypeChanged ( pUnit->idType ) )
		m_BtnRotate.EnableWindow ( true ) ;
	else
		m_BtnRotate.EnableWindow ( false ) ;
}

LRESULT CDlgCastleDecoration::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bKeepSel = false ;
		if ( wParam )
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 591, 0x10 ) ;
		else
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 591, 0 ) ;
	}
	else if ( message == CB_GETITEMDATA )
	{
		m_bKeepSel = false ;
		m_nSel = lParam ;
		if ( lParam != -1 )
		{
			int nItem = 0 ;
			int nChild = 0 ;
			m_LstUnit.GetLineItem ( lParam, &nItem, &nChild ) ;
			DWORD dwData = m_LstUnit.GetItemData ( nItem, nChild ) ;
			if ( dwData )
				SelectItem ( ( CastleUnit* )dwData ) ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case 0x0C:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0C, 0 ) ;
			break ;
		case 0x0D:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0D, lParam ) ;
			break ;
		case 0x0F:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0B, 0xBF ) ;
			break ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgCastleDecoration::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0; i < CASTLEDECORATION_ITEMS; i++ )
		{
			if ( m_pBtnStoneBuy[i]->IsMouseFocus () && m_pImgItem[i]->GetImageLoadState () )
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 579, m_pImgItem[i]->GetImageTypeID () ) ;
			else if ( m_pBtnGoldBuy[i]->IsMouseFocus () && m_pImgItem[i]->GetImageLoadState () )
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 580, m_pImgItem[i]->GetImageTypeID () ) ;
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgCastleDecoration::SetMode(int nMode)
{
	if ( nMode < 0 || nMode >= CASTLEDECORATION_MODES )
		return ;
	for ( int i = 0; i < CASTLEDECORATION_MODES; i++ )
		m_pChkMode[i]->SetCheckValue ( 0 ) ;
	m_pChkMode[nMode]->SetCheckValue ( 1 ) ;
}

void CDlgCastleDecoration::ClearMap()
{
	for ( MAP_CASTLEDECORATION::iterator it = m_mapUnit.begin (); it != m_mapUnit.end (); it++ )
		it->second.clear () ;
	m_mapUnit.clear () ;
}

void CDlgCastleDecoration::BuildMap()
{
	ClearMap () ;
	int nAmount = ( WORD )CastleManagerQuery ()->GetUnitAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CastleUnit* pUnit = CastleManagerQuery ()->GetUnitByIndex ( i ) ;
		if ( pUnit == NULL || pUnit->pszKind == NULL )
			continue ;
		MAP_CASTLEDECORATION::iterator it = m_mapUnit.find ( std::string ( pUnit->pszKind ) ) ;
		if ( it != m_mapUnit.end () )
		{
			it->second.push_back ( pUnit ) ;
		}
		else
		{
			VECTOR_CASTLEUNIT setUnit ;
			setUnit.push_back ( pUnit ) ;
			std::string strKind = pUnit->pszKind ;
			m_mapUnit.insert ( MAP_CASTLEDECORATION::value_type ( strKind, setUnit ) ) ;
		}
	}
}

void CDlgCastleDecoration::EnableMode(int nMode, bool bEnable)
{
	if ( nMode == 1 )
	{
		m_LstUnit.EnableWindow ( bEnable ) ;
		m_SliList.EnableWindow ( bEnable ) ;
		m_ImgView.EnableWindow ( bEnable ) ;
		m_StaName.EnableWindow ( bEnable ) ;
		m_StaType.EnableWindow ( bEnable ) ;
		m_StaTypeText.EnableWindow ( bEnable ) ;
		m_StaPos.EnableWindow ( bEnable ) ;
		m_StaPosText.EnableWindow ( bEnable ) ;
		m_StaAreaText.EnableWindow ( bEnable ) ;
		m_BtnGo.EnableWindow ( bEnable ) ;
		m_BtnMove.EnableWindow ( bEnable ) ;
		m_BtnRemove.EnableWindow ( bEnable ) ;
		m_BtnRotate.EnableWindow ( bEnable ) ;
		if ( bEnable && !CastleManagerQuery ()->IsState0 () )
			m_BtnRemove.EnableWindow ( false ) ;
		m_StaNameBg.EnableWindow ( bEnable ) ;
	}
	else if ( nMode == 0 )
	{
		for ( int i = 0; i < CASTLEDECORATION_ITEMS; i++ )
		{
			m_pImgItem[i]->EnableWindow ( bEnable ) ;
			m_pBtnStoneBuy[i]->EnableWindow ( bEnable ) ;
			m_pBtnGoldBuy[i]->EnableWindow ( bEnable ) ;
			m_pImgItem[i]->RemoveImage () ;
		}
		m_BtnPrev.EnableWindow ( bEnable ) ;
		m_BtnNext.EnableWindow ( bEnable ) ;
	}
}

void CDlgCastleDecoration::ShowRemoveList()
{
	SetMode ( 1 ) ;
	BuildMap () ;
	EnableMode ( 1, true ) ;
	m_LstUnit.ClearItems () ;
	m_LstUnit.RefreshList () ;
	if ( m_mapUnit.size () == 0 )
		return ;
	for ( MAP_CASTLEDECORATION::iterator it = m_mapUnit.begin (); it != m_mapUnit.end (); it++ )
	{
		VECTOR_CASTLEUNIT* pSet = &( it->second ) ;
		if ( pSet == NULL )
			continue ;
		int nItem = m_LstUnit.AddItem ( it->first.c_str (), m_dwColorItem, "alc_but_+-", NULL, 1, 0 ) ;
		char szText[256] ;
		memset ( szText, 0L, sizeof ( szText ) ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160808 ), pSet->size () ) ;
		m_LstUnit.AddItemText ( nItem, szText, m_dwColorAmount, 0 ) ;
		int j = 0 ;
		for ( VECTOR_CASTLEUNIT::iterator iter = pSet->begin (); iter != pSet->end (); iter++, j++ )
		{
			int nChild = m_LstUnit.AddChild ( nItem, ( *iter )->pszName, m_dwColorChild, "alc_jiantou", NULL, 1 ) ;
			m_LstUnit.SetItemData ( nItem, nChild, ( DWORD )( *pSet )[j] ) ;
		}
	}
	if ( m_bKeepSel )
		m_nSel = FindLine ( m_idUnit ) ;
	m_LstUnit.RefreshList () ;
	::SendMessage ( m_LstUnit.m_hWnd, LB_SETCURSEL, m_nSel, 0 ) ;
	SelectItem ( NULL ) ;
}

void CDlgCastleDecoration::ShowBuyPage()
{
	SetMode ( 0 ) ;
	EnableMode ( 0, false ) ;
	m_BtnNext.EnableWindow ( true ) ;
	m_BtnPrev.EnableWindow ( true ) ;
	int nAmount = ( WORD )CastleManagerQuery ()->GetTypeIdAmount () ;
	int nFirst = m_nPage * CASTLEDECORATION_ITEMS ;
	if ( nAmount - nFirst > CASTLEDECORATION_ITEMS )
		nAmount = nFirst + CASTLEDECORATION_ITEMS ;
	for ( int i = nFirst; i < nAmount; i++ )
	{
		int nIndex = i % CASTLEDECORATION_ITEMS ;
		m_pImgItem[nIndex]->InsertImage ( NULL, i, CastleManagerQuery ()->GetTypeIdByIndex ( i ), true, 0xFF ) ;
		m_pImgItem[nIndex]->EnableWindow ( true ) ;
		m_pBtnStoneBuy[nIndex]->EnableWindow ( true ) ;
		m_pBtnGoldBuy[nIndex]->EnableWindow ( true ) ;
	}
	char szText[256] ;
	memset ( szText, 0L, sizeof ( szText ) ) ;
	int nPages ;
	if ( ( WORD )CastleManagerQuery ()->GetTypeIdAmount () % CASTLEDECORATION_ITEMS == 0 )
		nPages = ( WORD )CastleManagerQuery ()->GetTypeIdAmount () / CASTLEDECORATION_ITEMS ;
	else
		nPages = ( WORD )CastleManagerQuery ()->GetTypeIdAmount () / CASTLEDECORATION_ITEMS + 1 ;
	sprintf ( szText, "%d/%d", m_nPage + 1, nPages ) ;
	m_StaPage.SetWindowText ( szText ) ;
}

OBJID CDlgCastleDecoration::GetFocusType()
{
	for ( int i = 0; i < CASTLEDECORATION_ITEMS; i++ )
	{
		if ( m_pImgItem[i]->GetImageLoadState () && m_pImgItem[i]->IsMouseFocus () )
			return m_pImgItem[i]->GetImageTypeID () ;
	}
	return 0 ;
}

void CDlgCastleDecoration::OnBtnNext()
{
	int nNext = m_nPage + 1 ;
	m_nPage = ( ( WORD )CastleManagerQuery ()->GetTypeIdAmount () <= nNext * CASTLEDECORATION_ITEMS ) ? 0 : nNext ;
	ShowBuyPage () ;
}

void CDlgCastleDecoration::OnBtnPrev()
{
	if ( m_nPage == 0 )
	{
		if ( ( WORD )CastleManagerQuery ()->GetTypeIdAmount () % CASTLEDECORATION_ITEMS == 0 )
			m_nPage = ( WORD )CastleManagerQuery ()->GetTypeIdAmount () / CASTLEDECORATION_ITEMS - 1 ;
		else
			m_nPage = ( WORD )CastleManagerQuery ()->GetTypeIdAmount () / CASTLEDECORATION_ITEMS + 1 - 1 ;
	}
	else
		m_nPage-- ;
	ShowBuyPage () ;
}

void CDlgCastleDecoration::OnBtnGo()
{
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
	{
		CastleUnit* pUnit = CastleManagerQuery ()->GetUnit ( m_idUnit ) ;
		if ( pUnit == NULL )
			return ;
		if ( !CastleManagerQuery ()->GoTo ( pUnit->pszName, *( CMyPos* )&pUnit->nPosX ) )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160872 ), 0x7D5, 0xFF0000, 0, false, false ) ;
	}
}

void CDlgCastleDecoration::OnBtnMove()
{
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
	{
		CastleUnit* pUnit = CastleManagerQuery ()->GetUnit ( m_idUnit ) ;
		if ( pUnit == NULL )
			return ;
		CastleManagerQuery ()->AddTask ( pUnit->idType, pUnit->id, 3, pUnit->dwData, ( CMyPos* )&pUnit->nPosX ) ;
		if ( !CastleManagerQuery ()->GoTo ( pUnit->pszName, *( CMyPos* )&pUnit->nPosX ) )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160872 ), 0x7D5, 0xFF0000, 0, false, false ) ;
	}
}

void CDlgCastleDecoration::OnBtnRemove()
{
	if ( !CastleManagerQuery ()->IsState0 () )
		return ;
	CastleUnit* pUnit = CastleManagerQuery ()->GetUnit ( m_idUnit ) ;
	if ( pUnit == NULL )
		return ;
	if ( CastleManagerQuery ()->GoTo ( pUnit->pszName, *( CMyPos* )&pUnit->nPosX ) )
	{
		CastleManagerQuery ()->AddRemoveTask ( pUnit->idType, pUnit->dwData, pUnit->id, pUnit->nPosX, pUnit->nPosY ) ;
		CastleManagerQuery ()->AddPair ( 2, pUnit->id ) ;
	}
	else
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160872 ), 0x7D5, 0xFF0000, 0, false, false ) ;
}

void CDlgCastleDecoration::OnBtnRotate()
{
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
	{
		CastleUnit* pUnit = CastleManagerQuery ()->GetUnit ( m_idUnit ) ;
		if ( pUnit == NULL )
			return ;
		CastleManagerQuery ()->GoTo ( pUnit->pszName, *( CMyPos* )&pUnit->nPosX ) ;
		CastleManagerQuery ()->AddTask ( pUnit->idType, pUnit->id, 4, pUnit->dwData, ( CMyPos* )&pUnit->nPosX ) ;
	}
}

void CDlgCastleDecoration::SelectUnit(OBJID idUnit)
{
	m_bKeepSel = true ;
	m_idUnit = idUnit ;
	m_nViewLook = 0 ;
	m_idViewType = 0 ;
	Refresh () ;
}

int CDlgCastleDecoration::FindLine(OBJID idUnit)
{
	if ( idUnit == 0 )
		return 1 ;
	int nLine = 0 ;
	for ( MAP_CASTLEDECORATION::iterator it = m_mapUnit.begin (); it != m_mapUnit.end (); it++ )
	{
		nLine++ ;
		for ( VECTOR_CASTLEUNIT::iterator iter = it->second.begin (); iter != it->second.end (); iter++ )
		{
			CastleUnit* pUnit = *iter ;
			if ( pUnit != NULL && idUnit == pUnit->id )
				return nLine ;
			nLine++ ;
		}
	}
	return nLine ;
}
