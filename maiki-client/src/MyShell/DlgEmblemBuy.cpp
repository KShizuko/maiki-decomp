#include "stdafx.h"
#include "myshell.h"
#include "DlgEmblemBuy.h"
#include "3DRoleData.h"
#include "NetCmd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	EMBLEM_PAGE_AMOUNT = 6 ;

BEGIN_MESSAGE_MAP(CDlgEmblemBuy, CMyDialog)
	ON_BN_CLICKED(1477, OnBtnUp)
	ON_BN_CLICKED(1478, OnBtnDown)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1517, OnImgEmblem1)
	ON_BN_CLICKED(1518, OnImgEmblem2)
	ON_BN_CLICKED(1519, OnImgEmblem3)
	ON_BN_CLICKED(1520, OnImgEmblem4)
	ON_BN_CLICKED(1521, OnImgEmblem5)
	ON_BN_CLICKED(1522, OnImgEmblem6)
	ON_BN_CLICKED(1114, OnBtnOk)
END_MESSAGE_MAP()

void CDlgEmblemBuy::InsertEmblem()
{
	m_Img1.RemoveImage() ;
	m_Img2.RemoveImage() ;
	m_Img3.RemoveImage() ;
	m_Img4.RemoveImage() ;
	m_Img5.RemoveImage() ;
	m_Img6.RemoveImage() ;
	int nAmount = ( RoleDataQuery()->GetEmblemAmount() > m_nCurPage * EMBLEM_PAGE_AMOUNT + EMBLEM_PAGE_AMOUNT ) ? EMBLEM_PAGE_AMOUNT : RoleDataQuery()->GetEmblemAmount() - m_nCurPage * EMBLEM_PAGE_AMOUNT ;
	for ( int i = 0; i < nAmount; i++ )
	{
		switch ( i )
		{
		case 0:
			m_Img1.InsertImage( NULL, m_nCurPage * EMBLEM_PAGE_AMOUNT + i ) ;
			break ;
		case 1:
			m_Img2.InsertImage( NULL, m_nCurPage * EMBLEM_PAGE_AMOUNT + i ) ;
			break ;
		case 2:
			m_Img3.InsertImage( NULL, m_nCurPage * EMBLEM_PAGE_AMOUNT + i ) ;
			break ;
		case 3:
			m_Img4.InsertImage( NULL, m_nCurPage * EMBLEM_PAGE_AMOUNT + i ) ;
			break ;
		case 4:
			m_Img5.InsertImage( NULL, m_nCurPage * EMBLEM_PAGE_AMOUNT + i ) ;
			break ;
		case 5:
			m_Img6.InsertImage( NULL, m_nCurPage * EMBLEM_PAGE_AMOUNT + i ) ;
			break ;
		default:
			break ;
		}
	}
}

void CDlgEmblemBuy::OnBtnUp()
{
	if ( m_nCurPage > 0 )
	{
		m_nCurPage-- ;
		m_nCurIndex = -1 ;
		CDlgEmblemBuy::InsertEmblem() ;
	}
}

void CDlgEmblemBuy::OnBtnDown()
{
	if ( RoleDataQuery()->GetEmblemAmount() > m_nCurPage * EMBLEM_PAGE_AMOUNT + EMBLEM_PAGE_AMOUNT )
	{
		m_nCurPage++ ;
		m_nCurIndex = -1 ;
		CDlgEmblemBuy::InsertEmblem() ;
	}
}

void CDlgEmblemBuy::OnBtnClose()
{
	CMyDialog::EnableWindow( false ) ;
}

void CDlgEmblemBuy::OnImgEmblem1()
{
	m_nCurIndex = 0 ;
}

void CDlgEmblemBuy::OnImgEmblem2()
{
	m_nCurIndex = 1 ;
}

void CDlgEmblemBuy::OnImgEmblem3()
{
	m_nCurIndex = 2 ;
}

void CDlgEmblemBuy::OnImgEmblem4()
{
	m_nCurIndex = 3 ;
}

void CDlgEmblemBuy::OnImgEmblem5()
{
	m_nCurIndex = 4 ;
}

void CDlgEmblemBuy::OnImgEmblem6()
{
	m_nCurIndex = 5 ;
}

void CDlgEmblemBuy::OnBtnOk()
{
	if ( m_nCurIndex != -1 )
	{
		CNetCmd::SynBuyEmblem( m_nCurPage * EMBLEM_PAGE_AMOUNT + m_nCurIndex ) ;
		CMyDialog::EnableWindow( false ) ;
	}
}
