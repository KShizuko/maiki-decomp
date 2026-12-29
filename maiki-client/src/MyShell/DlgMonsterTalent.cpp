#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterTalent.h"

#include "Hero.h"
#include "Pet.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TAL_MSG_LOST		= 0xEA ;

CDlgMonsterTalent::CDlgMonsterTalent(CWnd* pParent )
	: CMyDialog(CDlgMonsterTalent::IDD, pParent)
{
	m_idItem = 0 ;
}


void CDlgMonsterTalent::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1860, m_GriSkill);
}

BEGIN_MESSAGE_MAP(CDlgMonsterTalent, CMyDialog)
END_MESSAGE_MAP()

LRESULT CDlgMonsterTalent::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam == false )
			m_idItem = 0 ;
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterTalent::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterTalent::GetDlgRect(rect);
	m_GriSkill.Init(rect.left,rect.top,1,5,0x6A);
	m_GriSkill.SetShowType ( 1 ) ;
	return TRUE;
}

BOOL CDlgMonsterTalent::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	CItem* pPetItem = g_objHero.GetItem ( m_idItem, 1 ) ;
	CPet* pPet = g_objHero.GetPetByItem ( m_idItem ) ;
	if ( pPetItem == NULL || pPet == NULL )
	{
		CDlgMonsterTalent::GetParent()->PostMessage ( WM_MY_MESSAGE, TAL_MSG_LOST, 0 ) ;
		return true ;
	}
	int i;
	for ( i = 0; i < 5; i++ )
		m_GriSkill.SetEnable ( true, i ) ;
	if ( pPetItem->IsMonsterDie () || pPetItem->GetWarGhostExp () == 0
		|| ( !g_objHero.HasPetItem ( pPetItem->GetID () ) && !g_objHero.GetPetByItemID ( pPetItem->GetID () ) ) )
	{
		for ( i = 0; i < 5; i++ )
		{
			m_GriSkill.SetEnable ( false, i ) ;
			m_GriSkill.SetIconColor ( i, 0xAC000000 ) ;
		}
	}
	else
	{
		const UCHAR ucTalent[5] = { pPetItem->GetMagic1 (), pPetItem->GetLucky (), pPetItem->GetAddition (),
			pPetItem->GetData2B4 (), pPetItem->GetData2B5 () } ;
		for ( i = 0; i < 5; i++ )
		{
			UCHAR ucType = ucTalent[i] ;
			if ( ucType == 0 || ucType == 0xFF )
				continue ;
			TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo ( ucType ) ;
			if ( pInfo == NULL || pPet->GetCoolDownTime ( ucType ) == 0 )
				continue ;
			if ( pPet->GetCoolDownTime ( ucType ) + (WORD)pInfo->nData2[8] > ::TimeGet () )
			{
				DWORD dwTime = pPet->GetCoolDownTime ( ucType ) ;
				DWORD dwPass = ::TimeGet () - dwTime ;
				WORD wCoolDown = (WORD)pInfo->nData2[8] ;
				double dRate = 1.0 ;
				if ( wCoolDown > 0 )
					dRate = (double)(int)( wCoolDown - dwPass ) / (int)wCoolDown ;
				m_GriSkill.SetEnable ( false, i ) ;
				m_GriSkill.SetIconColor ( i, (DWORD)(int)( dRate * 172.0 ) << 24 ) ;
			}
		}
	}
	m_GriSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgMonsterTalent::SetMonster(OBJID idItem)
{
	CItem* pPetItem = g_objHero.GetItem ( idItem, 1 ) ;
	if ( pPetItem == NULL )
		return ;
	m_idItem = idItem ;
	m_GriSkill.RemoveIcon ( 0, 0, true ) ;
	int nAmount = 0 ;
	if ( pPetItem->GetMagic1 () != 0 && pPetItem->GetMagic1 () != 0xFF )
		m_GriSkill.InsertIcon ( 1, 1, pPetItem->GetMagic1 (), nAmount++, 12, true ) ;
	if ( pPetItem->GetLucky () != 0 && pPetItem->GetLucky () != 0xFF )
		m_GriSkill.InsertIcon ( 1, 1, pPetItem->GetLucky (), nAmount++, 12, true ) ;
	if ( pPetItem->GetAddition () != 0 && pPetItem->GetAddition () != 0xFF )
		m_GriSkill.InsertIcon ( 1, 1, pPetItem->GetAddition (), nAmount++, 12, true ) ;
	if ( pPetItem->GetData2B4 () != 0 && pPetItem->GetData2B4 () != 0xFF )
		m_GriSkill.InsertIcon ( 1, 1, pPetItem->GetData2B4 (), nAmount++, 12, true ) ;
	if ( pPetItem->GetData2B5 () != 0 && pPetItem->GetData2B5 () != 0xFF )
		m_GriSkill.InsertIcon ( 1, 1, pPetItem->GetData2B5 (), nAmount++, 12, true ) ;
	m_GriSkill.SetAble3E ( nAmount ) ;
}

void CDlgMonsterTalent::OnTalentCoolDown(OBJID idPet, DWORD dwKey)
{
	if ( !g_objHero.GetPet ( idPet ) )
		return ;
	if ( !RoleDataQuery()->GetTalentInfo ( dwKey ) )
		return ;
	CPet* pPet = g_objHero.GetPetByItem ( m_idItem ) ;
	CItem* pPetItem = g_objHero.GetItem ( m_idItem, 1 ) ;
	if ( pPetItem == NULL )
		return ;
	if ( ( pPetItem->GetTypeID () % 10000000 ) / 10000 != 107 )
		return ;
	if ( pPet == NULL || pPet->GetID () != idPet )
		return ;
	const DWORD dwTalent[5] = { pPetItem->GetMagic1 (), pPetItem->GetLucky (), pPetItem->GetAddition (),
		pPetItem->GetData2B4 (), pPetItem->GetData2B5 () } ;
	for ( int i = 0; i < 5; i++ )
	{
		if ( dwTalent[i] == dwKey )
			m_GriSkill.AddIconEffect ( 1, i + 1, "cooldowned" ) ;
	}
}
