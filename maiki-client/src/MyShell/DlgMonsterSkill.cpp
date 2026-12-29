#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterSkill.h"

#include "Hero.h"
#include "Magic.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	SKL_MSG_FORGET_ASK		= 0xB5 ;

CDlgMonsterSkill::CDlgMonsterSkill(CWnd* pParent )
	: CMyDialog(CDlgMonsterSkill::IDD, pParent)
{
	m_idForgetMagic = 0;
	m_nListType = 0;
	m_nMonsterIndex = 0;
	m_nData64 = -1;
}


void CDlgMonsterSkill::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2230, m_ImgBigBack);
	DDX_Control(pDX, 1962, m_BtnForget8);
	DDX_Control(pDX, 1961, m_BtnForget7);
	DDX_Control(pDX, 1960, m_BtnForget6);
	DDX_Control(pDX, 1959, m_BtnForget5);
	DDX_Control(pDX, 1958, m_BtnForget4);
	DDX_Control(pDX, 1957, m_BtnForget3);
	DDX_Control(pDX, 1956, m_BtnForget2);
	DDX_Control(pDX, 1955, m_BtnForget1);
	DDX_Control(pDX, 1479, m_StaName8);
	DDX_Control(pDX, 1395, m_StaName7);
	DDX_Control(pDX, 1394, m_StaName6);
	DDX_Control(pDX, 1393, m_StaName5);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1476, m_StaName1);
	DDX_Control(pDX, 1491, m_StaDescM8);
	DDX_Control(pDX, 1490, m_StaDescM7);
	DDX_Control(pDX, 1489, m_StaDescM6);
	DDX_Control(pDX, 1488, m_StaDescM5);
	DDX_Control(pDX, 1487, m_StaDescM4);
	DDX_Control(pDX, 1481, m_StaDescM3);
	DDX_Control(pDX, 1480, m_StaDescM2);
	DDX_Control(pDX, 1771, m_StaDescM1);
	DDX_Control(pDX, 1775, m_ImgSkill8);
	DDX_Control(pDX, 1774, m_ImgSkill7);
	DDX_Control(pDX, 1773, m_ImgSkill6);
	DDX_Control(pDX, 1772, m_ImgSkill5);
	DDX_Control(pDX, 1770, m_ImgSkill4);
	DDX_Control(pDX, 1769, m_ImgSkill3);
	DDX_Control(pDX, 1768, m_ImgSkill2);
	DDX_Control(pDX, 1767, m_ImgSkill1);
}

BEGIN_MESSAGE_MAP(CDlgMonsterSkill, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1955, OnBtnForget1)
	ON_BN_CLICKED(1956, OnBtnForget2)
	ON_BN_CLICKED(1957, OnBtnForget3)
	ON_BN_CLICKED(1958, OnBtnForget4)
	ON_BN_CLICKED(1959, OnBtnForget5)
	ON_BN_CLICKED(1960, OnBtnForget6)
	ON_BN_CLICKED(1961, OnBtnForget7)
	ON_BN_CLICKED(1962, OnBtnForget8)
END_MESSAGE_MAP()

LRESULT CDlgMonsterSkill::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam == TRUE)
		{
			ResetMonsterSkill();
		}
	}
	else if (message == WM_MY_MESSAGE)
	{
		m_nData64 = lParam;
		wParam = 1223;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterSkill::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterSkill::GetDlgRect (rect);

	m_ImgBigBack.Init (rect.left,rect.top,"PetSkillsBG",BG_IMAGE);
	m_ImgSkill1.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill2.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill3.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill4.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill5.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill6.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill7.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");
	m_ImgSkill8.Init (rect.left,rect.top,NULL,SKILL_IMAGE,66,"PublicSash32");

	m_BtnForget1.Init (rect.left,rect.top,"PetDele");
	m_BtnForget1.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget2.Init (rect.left,rect.top,"PetDele");
	m_BtnForget2.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget3.Init (rect.left,rect.top,"PetDele");
	m_BtnForget3.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget4.Init (rect.left,rect.top,"PetDele");
	m_BtnForget4.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget5.Init (rect.left,rect.top,"PetDele");
	m_BtnForget5.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget6.Init (rect.left,rect.top,"PetDele");
	m_BtnForget6.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget7.Init (rect.left,rect.top,"PetDele");
	m_BtnForget7.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;
	m_BtnForget8.Init (rect.left,rect.top,"PetDele");
	m_BtnForget8.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 64011 ), 0xffffff ) ;

	m_StaName1.Init (rect.left,rect.top);
	m_StaName2.Init (rect.left,rect.top);
	m_StaName3.Init (rect.left,rect.top);
	m_StaName4.Init (rect.left,rect.top);
	m_StaName5.Init (rect.left,rect.top);
	m_StaName6.Init (rect.left,rect.top);
	m_StaName7.Init (rect.left,rect.top);
	m_StaName8.Init (rect.left,rect.top);

	m_StaDescM8.Init (rect.left,rect.top);
	m_StaDescM7.Init (rect.left,rect.top);
	m_StaDescM6.Init (rect.left,rect.top);
	m_StaDescM5.Init (rect.left,rect.top);
	m_StaDescM1.Init (rect.left,rect.top);
	m_StaDescM2.Init (rect.left,rect.top);
	m_StaDescM3.Init (rect.left,rect.top);
	m_StaDescM4.Init (rect.left,rect.top);

	return TRUE;
}

void CDlgMonsterSkill::ResetMonsterSkill()
{
	if ( !m_bCreated )
		return ;
	CItem* pItem = g_objHero.GetListItem ( m_nMonsterIndex, m_nListType ) ;
	if ( pItem != NULL && (int)pItem->GetData2B0 () >= 100 )
	{
		m_StaDescM1.SetFontColor ( 0 ) ;
		m_StaDescM2.SetFontColor ( 0 ) ;
		m_StaDescM3.SetFontColor ( 0 ) ;
		m_StaDescM4.SetFontColor ( 0 ) ;
		m_StaDescM5.SetFontColor ( 0 ) ;
		m_StaDescM6.SetFontColor ( 0 ) ;
		m_StaDescM7.SetFontColor ( 0 ) ;
		m_StaDescM8.SetFontColor ( 0 ) ;
		m_StaName1.SetFontColor ( 0 ) ;
		m_StaName2.SetFontColor ( 0 ) ;
		m_StaName3.SetFontColor ( 0 ) ;
		m_StaName4.SetFontColor ( 0 ) ;
		m_StaName5.SetFontColor ( 0 ) ;
		m_StaName6.SetFontColor ( 0 ) ;
		m_StaName7.SetFontColor ( 0 ) ;
		m_StaName8.SetFontColor ( 0 ) ;
		m_ImgSkill1.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill2.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill3.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill4.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill5.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill6.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill7.SetBkID ( "SPublicSash32" ) ;
		m_ImgSkill8.SetBkID ( "SPublicSash32" ) ;
	}
	else
	{
		m_StaDescM1.SetFontColor ( 0xffffff ) ;
		m_StaDescM2.SetFontColor ( 0xffffff ) ;
		m_StaDescM3.SetFontColor ( 0xffffff ) ;
		m_StaDescM4.SetFontColor ( 0xffffff ) ;
		m_StaDescM5.SetFontColor ( 0xffffff ) ;
		m_StaDescM6.SetFontColor ( 0xffffff ) ;
		m_StaDescM7.SetFontColor ( 0xffffff ) ;
		m_StaDescM8.SetFontColor ( 0xffffff ) ;
		m_StaName1.SetFontColor ( 0xffffff ) ;
		m_StaName2.SetFontColor ( 0xffffff ) ;
		m_StaName3.SetFontColor ( 0xffffff ) ;
		m_StaName4.SetFontColor ( 0xffffff ) ;
		m_StaName5.SetFontColor ( 0xffffff ) ;
		m_StaName6.SetFontColor ( 0xffffff ) ;
		m_StaName7.SetFontColor ( 0xffffff ) ;
		m_StaName8.SetFontColor ( 0xffffff ) ;
		m_ImgSkill1.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill2.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill3.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill4.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill5.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill6.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill7.SetBkID ( "PublicSash32" ) ;
		m_ImgSkill8.SetBkID ( "PublicSash32" ) ;
	}
	m_ImgSkill1.RemoveImage();
	m_ImgSkill2.RemoveImage();
	m_ImgSkill3.RemoveImage();
	m_ImgSkill4.RemoveImage();
	m_ImgSkill5.RemoveImage();
	m_ImgSkill6.RemoveImage();
	m_ImgSkill7.RemoveImage();
	m_ImgSkill8.RemoveImage();

	m_StaDescM1.SetWindowText("");
	m_StaDescM2.SetWindowText("");
	m_StaDescM3.SetWindowText("");
	m_StaDescM4.SetWindowText("");
	m_StaDescM5.SetWindowText("");
	m_StaDescM6.SetWindowText("");
	m_StaDescM7.SetWindowText("");
	m_StaDescM8.SetWindowText("");

	m_StaName1.SetWindowText("");
	m_StaName2.SetWindowText("");
	m_StaName3.SetWindowText("");
	m_StaName4.SetWindowText("");
	m_StaName5.SetWindowText("");
	m_StaName6.SetWindowText("");
	m_StaName7.SetWindowText("");
	m_StaName8.SetWindowText("");

	m_BtnForget1.EnableWindow(false);
	m_BtnForget2.EnableWindow(false);
	m_BtnForget3.EnableWindow(false);
	m_BtnForget4.EnableWindow(false);
	m_BtnForget5.EnableWindow(false);
	m_BtnForget6.EnableWindow(false);
	m_BtnForget7.EnableWindow(false);
	m_BtnForget8.EnableWindow(false);
}

void CDlgMonsterSkill::SetMonsterID (int nIndex, int nList)
{
	CItem* pItem  = g_objHero.GetListItem (nIndex, nList);
	if (pItem)
	{
		m_nMonsterIndex = nIndex;
		m_nListType = nList;
		if (nList == 1)
			m_IdMonster = nIndex;
		else
			m_IdMonster = pItem->GetID ();
		SetMonsterSKill ();
		return;
	}
	m_IdMonster = 0;
}

void CDlgMonsterSkill::SetMonsterSKill()
{
	if (m_nListType == 1)
	{
		CDlgMonsterSkill::SetMonsterSkillKept ();
		return;
	}
	if ( !m_bCreated )
		return ;
	CDlgMonsterSkill::ResetMonsterSkill ();

	CPet* pPet = g_objHero.GetPetByItem (m_IdMonster);
	if (pPet == NULL)
	{
		CItem* pItem = g_objHero.GetItemByIndex ( 0, PACKAGE_PET ) ;
		if ( pItem == NULL )
			return ;
		m_IdMonster = pItem->GetID () ;
		pPet = g_objHero.GetPetByItem (m_IdMonster);
		if ( pPet == NULL )
			return ;
	}
	int nAmount = pPet->GetMagicAmount ( 0 ) ;
	for(int i= 0;i<nAmount;i++)
	{
		CMagic* pMagic = pPet->GetMagicByIndex ( i, 0 ) ;
		if (pMagic)
		{
			char SkillType[32] ;
			sprintf ( SkillType, "MagicSkillType%d", pMagic->GetIDType() ) ;

			char strExp[256] = "" ;
			sprintf( strExp, GameDataSetQuery()->GetStr ( 61003 ), pMagic->GetLevel()+1, pMagic->GetExp(), pMagic->GetNextLevelExp() ) ;
			int nShowType = 0 ;
			switch(i)
			{
			case 0:
				m_StaName1.SetWindowText (pMagic->GetName ());
				m_StaDescM1.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill1.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget1.EnableWindow ( true ) ;
				break;
			case 1:
				m_StaName2.SetWindowText (pMagic->GetName ());
				m_StaDescM2.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill2.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget2.EnableWindow ( true ) ;
				break;
			case 2:
				m_StaName3.SetWindowText (pMagic->GetName ());
				m_StaDescM3.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill3.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget3.EnableWindow ( true ) ;
				break;
			case 3:
				m_StaName4.SetWindowText (pMagic->GetName ());
				m_StaDescM4.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill4.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget4.EnableWindow ( true ) ;
				break;
			case 4:
				m_StaName5.SetWindowText (pMagic->GetName ());
				m_StaDescM5.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill5.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget5.EnableWindow ( true ) ;
				break;
			case 5:
				m_StaName6.SetWindowText (pMagic->GetName ());
				m_StaDescM6.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill6.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget6.EnableWindow ( true ) ;
				break;
			case 6:
				m_StaName7.SetWindowText (pMagic->GetName ());
				m_StaDescM7.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill7.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget7.EnableWindow ( true ) ;
				break;
			case 7:
				m_StaName8.SetWindowText (pMagic->GetName ());
				m_StaDescM8.SetWindowText (strExp);
				if ( pMagic->TestTarget ( MAGIC_PASSIVE ) )
					nShowType = 100 ;
				else if ( pMagic->m_infoMagicType.dwXp == 1 )
					nShowType = 200 ;
				m_ImgSkill8.InsertImage( SkillType, nShowType , pMagic->GetIDType(), false ) ;
				m_BtnForget8.EnableWindow ( true ) ;
				break;
			default:
				break;
			}
		}
	}
}

void CDlgMonsterSkill::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		CItem* pItem = g_objHero.GetListItem ( m_nMonsterIndex, m_nListType ) ;
		if ( pItem != NULL )
			m_ImgBigBack.InsertImage ( (char*)( pItem->HasRank () ? "SPetSkillsBG" : "PetSkillsBG" ) ) ;
		m_ImgBigBack.Show (x + m_Pnt.x, y + m_Pnt.y);

		m_ImgSkill1.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill2.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill3.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill4.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill5.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill6.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill7.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_ImgSkill8.Show (x + m_Pnt.x, y + m_Pnt.y);

		m_StaName1.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName2.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName3.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName4.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName5.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName6.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName7.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaName8.Show (x + m_Pnt.x, y + m_Pnt.y);

		m_StaDescM1.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM2.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM3.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM4.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM5.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM6.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM7.Show (x + m_Pnt.x, y + m_Pnt.y);
		m_StaDescM8.Show (x + m_Pnt.x, y + m_Pnt.y);

		if (m_BtnForget1.IsWindowEnabled ())
			m_BtnForget1.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget2.IsWindowEnabled ())
			m_BtnForget2.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget3.IsWindowEnabled ())
			m_BtnForget3.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget4.IsWindowEnabled ())
			m_BtnForget4.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget5.IsWindowEnabled ())
			m_BtnForget5.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget6.IsWindowEnabled ())
			m_BtnForget6.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget7.IsWindowEnabled ())
			m_BtnForget7.Show (x + m_Pnt.x, y + m_Pnt.y);
		if (m_BtnForget8.IsWindowEnabled ())
			m_BtnForget8.Show (x + m_Pnt.x, y + m_Pnt.y);
	}
}

void CDlgMonsterSkill::OnBtnClose()
{
	CDlgMonsterSkill::EnableWindow (false);
}

void CDlgMonsterSkill::OnBtnForget1()
{
	if ( m_ImgSkill1.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill1.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget2()
{
	if ( m_ImgSkill2.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill2.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget3()
{
	if ( m_ImgSkill3.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill3.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget4()
{
	if ( m_ImgSkill4.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill4.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget5()
{
	if ( m_ImgSkill5.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill5.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget6()
{
	if ( m_ImgSkill6.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill6.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget7()
{
	if ( m_ImgSkill7.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill7.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::OnBtnForget8()
{
	if ( m_ImgSkill8.GetImageLoadState () )
	{
		m_idForgetMagic = m_ImgSkill8.GetImageTypeID () ;
		CDlgMonsterSkill::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_FORGET_ASK, 0 ) ;
	}
}

void CDlgMonsterSkill::ForgetSkill()
{
	CPet* pPet = g_objHero.GetPetByItem ( m_IdMonster ) ;
	if ( pPet != NULL && pPet->GetMagic ( m_idForgetMagic ) != NULL )
		g_objHero.SendPetItemAction29 ( m_IdMonster, m_idForgetMagic ) ;
	CDlgMonsterSkill::ClearForget () ;
}

void CDlgMonsterSkill::ClearForget()
{
	m_idForgetMagic = 0 ;
}

void CDlgMonsterSkill::SetMonsterSkillKept()
{
	CDlgMonsterSkill::ResetMonsterSkill ();
	CPet* pPet = g_objHero.GetPetKeptByIndex ( m_IdMonster ) ;
	if ( pPet == NULL )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( 0, PACKAGE_PET ) ;
		if ( pItem == NULL )
			return ;
		m_IdMonster = pItem->GetID () ;
		pPet = g_objHero.GetPetByItem ( m_IdMonster ) ;
		if ( pPet == NULL )
			return ;
	}
	int nAmount = pPet->GetMagicAmount ( 0 ) ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CMagic* pMagic = pPet->GetMagicByIndex ( i, 0 ) ;
		if ( pMagic )
		{
			char SkillType[64] ;
			sprintf ( SkillType, "MagicSkillType%d", pMagic->GetIDType() ) ;

			char strExp[256] = "" ;
			sprintf( strExp, GameDataSetQuery()->GetStr ( 61003 ), pMagic->GetLevel()+1, pMagic->GetExp(), pMagic->GetNextLevelExp() ) ;
			switch ( i )
			{
			case 0:
				m_StaName1.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM1.SetWindowText ( strExp ) ;
				m_ImgSkill1.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 1:
				m_StaName2.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM2.SetWindowText ( strExp ) ;
				m_ImgSkill2.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 2:
				m_StaName3.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM3.SetWindowText ( strExp ) ;
				m_ImgSkill3.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 3:
				m_StaName4.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM4.SetWindowText ( strExp ) ;
				m_ImgSkill4.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 4:
				m_StaName5.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM5.SetWindowText ( strExp ) ;
				m_ImgSkill5.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 5:
				m_StaName6.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM6.SetWindowText ( strExp ) ;
				m_ImgSkill6.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 6:
				m_StaName7.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM7.SetWindowText ( strExp ) ;
				m_ImgSkill7.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			case 7:
				m_StaName8.SetWindowText ( pMagic->GetName () ) ;
				m_StaDescM8.SetWindowText ( strExp ) ;
				m_ImgSkill8.InsertImage ( SkillType, 200, pMagic->GetIDType (), false ) ;
				break ;
			default:
				break ;
			}
		}
	}
}
