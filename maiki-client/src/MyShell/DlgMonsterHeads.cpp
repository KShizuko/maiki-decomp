#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterHeads.h"

#include "Hero.h"
#include "Pet.h"
#include "3dgamemap.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"
extern CMyShellDlg* gpDlgShell ;
#include <algorithm>
#include "SayHello.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	HDS_MSG_SELECT		= 0x50 ;
const int	HDS_MSG_PACKAGE		= 0xCF ;
const int	HDS_MSG_GENIUS		= 0xE6 ;
const int	HDS_MSG_LAYOUT		= 0xEA ;
const int	HDS_CMD_ATTACHED	= CMD_NORMAL + 302 ;
const int	HDS_CMD_DETACHED	= CMD_NORMAL + 303 ;
const int	HDS_CMD_CALLED		= CMD_NORMAL + 304 ;
const int	HDS_CMD_KILLED		= CMD_NORMAL + 305 ;

static void HdsPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

static bool HdsGreaterLevel(OBJID idMonster1, OBJID idMonster2)
{
	CItem* pMonster1 = g_objHero.GetItem ( idMonster1 ) ;
	CItem* pMonster2 = g_objHero.GetItem ( idMonster2 ) ;
	if ( pMonster1 && pMonster2 )
		return pMonster1->GetAmountLimit () > pMonster2->GetAmountLimit () ;
	return false ;
}

static bool HdsGreaterRank(OBJID idMonster1, OBJID idMonster2)
{
	CItem* pMonster1 = g_objHero.GetItem ( idMonster1 ) ;
	CItem* pMonster2 = g_objHero.GetItem ( idMonster2 ) ;
	if ( pMonster1 && pMonster2 )
	{
		if ( (int)pMonster1->GetData2B0 () > (int)pMonster2->GetData2B0 () )
			return true ;
		if ( pMonster1->GetData2B0 () == pMonster2->GetData2B0 () )
		{
			if ( pMonster1->GetData2AC () && pMonster2->GetData2AC () )
				return pMonster1->GetData2AC () < pMonster2->GetData2AC () ;
			else if ( pMonster1->GetData2AC () > 0 )
				return true ;
			else if ( pMonster2->GetData2AC () > 0 )
				return false ;
		}
	}
	return false ;
}

static bool HdsGreaterId(OBJID idMonster1, OBJID idMonster2)
{
	return idMonster1 > idMonster2 ;
}

CDlgMonsterHeads::CDlgMonsterHeads(CWnd* pParent )
	: CMyDialog(CDlgMonsterHeads::IDD, pParent)
{
	m_nPage = 0;
	m_bExpand = true;
	m_bAttached = false;
	m_bFirstOut = false;
	m_Xp1 = 0;
	m_Xp2 = 0;
	m_Xp3 = 0;
	m_Xp4 = 0;
	m_Hp1 = 0;
	m_Hp2 = 0;
	m_Hp3 = 0;
	m_Hp4 = 0;
	m_Exp1 = 0;
	m_Exp2 = 0;
	m_Exp3 = 0;
	m_Exp4 = 0;
	m_pHeadImg[0] = &m_ImgHead1;
	m_pHeadImg[1] = &m_ImgHead2;
	m_pHeadImg[2] = &m_ImgHead3;
	m_pHeadImg[3] = &m_ImgHead4;
	m_pStaName[0] = &m_StaName1;
	m_pStaName[1] = &m_StaName2;
	m_pStaName[2] = &m_StaName3;
	m_pStaName[3] = &m_StaName4;
	m_pEffectHead[0] = &m_EffectHead1;
	m_pEffectHead[1] = &m_EffectHead2;
	m_pEffectHead[2] = &m_EffectHead3;
	m_pEffectHead[3] = &m_EffectHead4;
	m_pStaExp[0] = &m_StaExp1;
	m_pStaExp[1] = &m_StaExp2;
	m_pStaExp[2] = &m_StaExp3;
	m_pStaExp[3] = &m_StaExp4;
	m_pPrgHp[0] = &m_ProgressHp1;
	m_pPrgHp[1] = &m_ProgressHp2;
	m_pPrgHp[2] = &m_ProgressHp3;
	m_pPrgHp[3] = &m_ProgressHp4;
	m_pPrgExp[0] = &m_ProgressExp1;
	m_pPrgExp[1] = &m_ProgressExp2;
	m_pPrgExp[2] = &m_ProgressExp3;
	m_pPrgExp[3] = &m_ProgressExp4;
	m_pPrgXp[0] = &m_ProgressXp1;
	m_pPrgXp[1] = &m_ProgressXp2;
	m_pPrgXp[2] = &m_ProgressXp3;
	m_pPrgXp[3] = &m_ProgressXp4;
	m_pImgBuy[0] = &m_ImgBuy1;
	m_pImgBuy[1] = &m_ImgBuy2;
	m_pImgBuy[2] = &m_ImgBuy3;
	m_pImgBuy[3] = &m_ImgBuy4;
	m_pBtnCall[0] = &m_BtnCall1;
	m_pBtnCall[1] = &m_BtnCall2;
	m_pBtnCall[2] = &m_BtnCall3;
	m_pBtnCall[3] = &m_BtnCall4;
	m_pBtnAttach[0] = &m_BtnAttach1;
	m_pBtnAttach[1] = &m_BtnAttach2;
	m_pBtnAttach[2] = &m_BtnAttach3;
	m_pBtnAttach[3] = &m_BtnAttach4;
	m_pImgOrder[0] = &m_ImgOrder1;
	m_pImgOrder[1] = &m_ImgOrder2;
	m_pImgOrder[2] = &m_ImgOrder3;
	m_pImgOrder[3] = &m_ImgOrder4;
	m_pBtnGenius[0] = &m_BtnGenius1;
	m_pBtnGenius[1] = &m_BtnGenius2;
	m_pBtnGenius[2] = &m_BtnGenius3;
	m_pBtnGenius[3] = &m_BtnGenius4;
	m_pImgHeadBack[0] = &m_ImgHeadBack1;
	m_pImgHeadBack[1] = &m_ImgHeadBack2;
	m_pImgHeadBack[2] = &m_ImgHeadBack3;
	m_pImgHeadBack[3] = &m_ImgHeadBack4;
	m_pStaLev[0] = &m_StaLev1;
	m_pStaLev[1] = &m_StaLev2;
	m_pStaLev[2] = &m_StaLev3;
	m_pStaLev[3] = &m_StaLev4;
	m_pBtnRide[0] = &m_BtnRide1;
	m_pBtnRide[1] = &m_BtnRide2;
	m_pBtnRide[2] = &m_BtnRide3;
	m_pBtnRide[3] = &m_BtnRide4;
	m_pStaXp[0] = &m_StaXp1;
	m_pStaXp[1] = &m_StaXp2;
	m_pStaXp[2] = &m_StaXp3;
	m_pStaXp[3] = &m_StaXp4;
	m_pStaHp[0] = &m_StaHp1;
	m_pStaHp[1] = &m_StaHp2;
	m_pStaHp[2] = &m_StaHp3;
	m_pStaHp[3] = &m_StaHp4;
}

CDlgMonsterHeads::~CDlgMonsterHeads()
{
	m_EffectTip.Clear () ;
}


void CDlgMonsterHeads::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1804, m_BtnRide4);
	DDX_Control(pDX, 1803, m_BtnRide3);
	DDX_Control(pDX, 1802, m_BtnRide2);
	DDX_Control(pDX, 1801, m_BtnRide1);
	DDX_Control(pDX, 1809, m_ImgBuy4);
	DDX_Control(pDX, 1808, m_ImgBuy3);
	DDX_Control(pDX, 1807, m_ImgBuy2);
	DDX_Control(pDX, 1806, m_ImgBuy1);
	DDX_Control(pDX, 1797, m_ImgOrder1);
	DDX_Control(pDX, 1798, m_ImgOrder2);
	DDX_Control(pDX, 1799, m_ImgOrder3);
	DDX_Control(pDX, 1800, m_ImgOrder4);
	DDX_Control(pDX, 1796, m_BtnGenius4);
	DDX_Control(pDX, 1795, m_BtnGenius3);
	DDX_Control(pDX, 1794, m_BtnGenius2);
	DDX_Control(pDX, 1793, m_BtnGenius1);
	DDX_Control(pDX, 1922, m_StaLev4);
	DDX_Control(pDX, 1792, m_StaXp4);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1788, m_StaHp4);
	DDX_Control(pDX, 1486, m_StaExp4);
	DDX_Control(pDX, 1534, m_ProgressXp4);
	DDX_Control(pDX, 1532, m_ProgressHp4);
	DDX_Control(pDX, 1533, m_ProgressExp4);
	DDX_Control(pDX, 1784, m_ImgHeadBack4);
	DDX_Control(pDX, 1451, m_ImgHead4);
	DDX_Control(pDX, 1782, m_BtnCall4);
	DDX_Control(pDX, 1783, m_BtnAttach4);
	DDX_Control(pDX, 1921, m_StaLev3);
	DDX_Control(pDX, 1920, m_StaLev2);
	DDX_Control(pDX, 1919, m_StaLev1);
	DDX_Control(pDX, 1789, m_StaXp1);
	DDX_Control(pDX, 1790, m_StaXp2);
	DDX_Control(pDX, 1791, m_StaXp3);
	DDX_Control(pDX, 1785, m_StaHp1);
	DDX_Control(pDX, 1786, m_StaHp2);
	DDX_Control(pDX, 1787, m_StaHp3);
	DDX_Control(pDX, 1483, m_StaExp1);
	DDX_Control(pDX, 1484, m_StaExp2);
	DDX_Control(pDX, 1485, m_StaExp3);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1476, m_StaName1);
	DDX_Control(pDX, 1531, m_ProgressXp3);
	DDX_Control(pDX, 1528, m_ProgressXp2);
	DDX_Control(pDX, 1525, m_ProgressXp1);
	DDX_Control(pDX, 1529, m_ProgressHp3);
	DDX_Control(pDX, 1526, m_ProgressHp2);
	DDX_Control(pDX, 1523, m_ProgressHp1);
	DDX_Control(pDX, 1530, m_ProgressExp3);
	DDX_Control(pDX, 1527, m_ProgressExp2);
	DDX_Control(pDX, 1524, m_ProgressExp1);
	DDX_Control(pDX, 1781, m_ImgHeadBack3);
	DDX_Control(pDX, 1778, m_ImgHeadBack2);
	DDX_Control(pDX, 1773, m_ImgHeadBack1);
	DDX_Control(pDX, 1450, m_ImgHead3);
	DDX_Control(pDX, 1449, m_ImgHead2);
	DDX_Control(pDX, 1448, m_ImgHead1);
	DDX_Control(pDX, 1779, m_BtnCall3);
	DDX_Control(pDX, 1776, m_BtnCall2);
	DDX_Control(pDX, 1774, m_BtnCall1);
	DDX_Control(pDX, 1780, m_BtnAttach3);
	DDX_Control(pDX, 1777, m_BtnAttach2);
	DDX_Control(pDX, 1775, m_BtnAttach1);
	DDX_Control(pDX, 2035, m_BtnPageUp);
	DDX_Control(pDX, 2036, m_BtnPageDown);
	DDX_Control(pDX, 2037, m_BtnDisplay);
}

BEGIN_MESSAGE_MAP(CDlgMonsterHeads, CMyDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_BN_CLICKED(1775, OnBtnAttach1)
	ON_BN_CLICKED(1777, OnBtnAttach2)
	ON_BN_CLICKED(1780, OnBtnAttach3)
	ON_BN_CLICKED(1774, OnBtnCall1)
	ON_BN_CLICKED(1776, OnBtnCall2)
	ON_BN_CLICKED(1779, OnBtnCall3)
	ON_BN_CLICKED(1448, OnImgHead1)
	ON_BN_CLICKED(1449, OnImgHead2)
	ON_BN_CLICKED(1450, OnImgHead3)
	ON_BN_CLICKED(1782, OnBtnCall4)
	ON_BN_CLICKED(1783, OnBtnAttach4)
	ON_BN_CLICKED(1451, OnImgHead4)
	ON_BN_CLICKED(2035, OnBtnPageUp)
	ON_BN_CLICKED(2036, OnBtnPageDown)
	ON_BN_CLICKED(2037, OnBtnDisplay)
	ON_BN_CLICKED(1793, OnBtnGenius1)
	ON_BN_CLICKED(1794, OnBtnGenius2)
	ON_BN_CLICKED(1795, OnBtnGenius3)
	ON_BN_CLICKED(1796, OnBtnGenius4)
	ON_BN_CLICKED(1801, OnBtnRide1)
	ON_BN_CLICKED(1802, OnBtnRide2)
	ON_BN_CLICKED(1803, OnBtnRide3)
	ON_BN_CLICKED(1804, OnBtnRide4)
END_MESSAGE_MAP()

LRESULT CDlgMonsterHeads::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if ( wParam && !m_bShow )
		{
			m_setMonsterHead.clear ();
			LoadMonsterHeads ();
		}
		m_dwTipTime = 0;
		m_idGenius = 0;
		m_nGenius = 0;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterHeads::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterHeads::GetDlgRect (rect);
	m_nWidth = rect.Width () ;
	m_nSlideFrom = 3 ;

	m_ImgOrder1.Init(rect.left,rect.top,"PetAttachNum",2);
	m_ImgOrder2.Init(rect.left,rect.top,"PetAttachNum",2);
	m_ImgOrder3.Init(rect.left,rect.top,"PetAttachNum",2);
	m_ImgOrder4.Init(rect.left,rect.top,"PetAttachNum",2);

	m_ImgHeadBack1.Init(rect.left,rect.top,1,"MainPetInfo");
	m_ImgHeadBack1.InsertImage ();
	m_ImgHeadBack2.Init(rect.left,rect.top,1,"MainPetInfo");
	m_ImgHeadBack2.InsertImage ();
	m_ImgHeadBack3.Init(rect.left,rect.top,1,"MainPetInfo");
	m_ImgHeadBack3.InsertImage ();
	m_ImgHeadBack4.Init(rect.left,rect.top,1,"MainPetInfo");
	m_ImgHeadBack4.InsertImage ();

	m_ImgHead1.Init (rect.left,rect.top,NULL,10);
	m_ImgHead2.Init (rect.left,rect.top,NULL,10);
	m_ImgHead3.Init (rect.left,rect.top,NULL,10);
	m_ImgHead4.Init (rect.left,rect.top,NULL,10);
	m_pImgHead[0] = &m_ImgHead1;
	m_pImgHead[1] = &m_ImgHead2;
	m_pImgHead[2] = &m_ImgHead3;
	m_pImgHead[3] = &m_ImgHead4;

	m_StaName1.Init (rect.left,rect.top);
	m_StaName1.SetStaticPosType (1);
	m_StaName2.Init (rect.left,rect.top);
	m_StaName2.SetStaticPosType (1);
	m_StaName3.Init (rect.left,rect.top);
	m_StaName3.SetStaticPosType (1);
	m_StaName4.Init (rect.left,rect.top);
	m_StaName4.SetStaticPosType (1);

	m_BtnCall1.Init (rect.left,rect.top,"MainPetBattle");
	m_BtnCall2.Init (rect.left,rect.top,"MainPetBattle");
	m_BtnCall3.Init (rect.left,rect.top,"MainPetBattle");
	m_BtnCall4.Init (rect.left,rect.top,"MainPetBattle");

	m_BtnAttach1.Init (rect.left,rect.top,"MainPetCostar");
	m_BtnAttach2.Init (rect.left,rect.top,"MainPetCostar");
	m_BtnAttach3.Init (rect.left,rect.top,"MainPetCostar");
	m_BtnAttach4.Init (rect.left,rect.top,"MainPetCostar");

	m_BtnRide1.Init (rect.left,rect.top,"MainPetCostar");
	m_BtnRide2.Init (rect.left,rect.top,"MainPetCostar");
	m_BtnRide3.Init (rect.left,rect.top,"MainPetCostar");
	m_BtnRide4.Init (rect.left,rect.top,"MainPetCostar");

	m_BtnGenius1.Init (rect.left,rect.top,"PetGenius");
	m_BtnGenius2.Init (rect.left,rect.top,"PetGenius");
	m_BtnGenius3.Init (rect.left,rect.top,"PetGenius");
	m_BtnGenius4.Init (rect.left,rect.top,"PetGenius");

	m_ImgBuy1.Init (rect.left,rect.top,"EduPurchase-Flag",2);
	m_ImgBuy2.Init (rect.left,rect.top,"EduPurchase-Flag",2);
	m_ImgBuy3.Init (rect.left,rect.top,"EduPurchase-Flag",2);
	m_ImgBuy4.Init (rect.left,rect.top,"EduPurchase-Flag",2);

	m_ProgressHp1.Init (rect.left,rect.top,"ProgressPetHp",0,100,10);
	m_ProgressHp2.Init (rect.left,rect.top,"ProgressPetHp",0,100,10);
	m_ProgressHp3.Init (rect.left,rect.top,"ProgressPetHp",0,100,10);
	m_ProgressHp4.Init (rect.left,rect.top,"ProgressPetHp",0,100,10);

	m_ProgressXp1.Init (rect.left,rect.top,"ProgressPetXp",0,100,10);
	m_ProgressXp2.Init (rect.left,rect.top,"ProgressPetXp",0,100,10);
	m_ProgressXp3.Init (rect.left,rect.top,"ProgressPetXp",0,100,10);
	m_ProgressXp4.Init (rect.left,rect.top,"ProgressPetXp",0,100,10);

	m_ProgressExp1.Init (rect.left,rect.top,"ProgressPetExp",0,100,10);
	m_ProgressExp2.Init (rect.left,rect.top,"ProgressPetExp",0,100,10);
	m_ProgressExp3.Init (rect.left,rect.top,"ProgressPetExp",0,100,10);
	m_ProgressExp4.Init (rect.left,rect.top,"ProgressPetExp",0,100,10);

	m_StaLev1.Init (rect.left,rect.top);
	m_StaLev1.SetStaticPosType (1);
	m_StaLev2.Init (rect.left,rect.top);
	m_StaLev2.SetStaticPosType (1);
	m_StaLev3.Init (rect.left,rect.top);
	m_StaLev3.SetStaticPosType (1);
	m_StaLev4.Init (rect.left,rect.top);
	m_StaLev4.SetStaticPosType (1);

	m_StaHp1.Init (rect.left,rect.top);
	m_StaHp1.SetStaticPosType (1);
	m_StaHp2.Init (rect.left,rect.top);
	m_StaHp2.SetStaticPosType (1);
	m_StaHp3.Init (rect.left,rect.top);
	m_StaHp3.SetStaticPosType (1);
	m_StaHp4.Init (rect.left,rect.top);
	m_StaHp4.SetStaticPosType (1);

	m_StaXp1.Init (rect.left,rect.top);
	m_StaXp1.SetStaticPosType (1);
	m_StaXp2.Init (rect.left,rect.top);
	m_StaXp2.SetStaticPosType (1);
	m_StaXp3.Init (rect.left,rect.top);
	m_StaXp3.SetStaticPosType (1);
	m_StaXp4.Init (rect.left,rect.top);
	m_StaXp4.SetStaticPosType (1);

	m_StaExp1.Init (rect.left,rect.top);
	m_StaExp1.SetStaticPosType (1);
	m_StaExp2.Init (rect.left,rect.top);
	m_StaExp2.SetStaticPosType (1);
	m_StaExp3.Init (rect.left,rect.top);
	m_StaExp3.SetStaticPosType (1);
	m_StaExp4.Init (rect.left,rect.top);
	m_StaExp4.SetStaticPosType (1);

	m_StaExp1.GetWindowRect (m_rcExp1);
	m_StaExp2.GetWindowRect (m_rcExp2);
	m_StaExp3.GetWindowRect (m_rcExp3);
	m_StaExp4.GetWindowRect (m_rcExp4);
	m_rcExp1.OffsetRect (-rect.left, -rect.top);
	m_rcExp2.OffsetRect (-rect.left, -rect.top);
	m_rcExp3.OffsetRect (-rect.left, -rect.top);
	m_rcExp4.OffsetRect (-rect.left, -rect.top);

	m_BtnPageUp.Init (rect.left,rect.top,"PetIconPageUp");
	m_BtnPageDown.Init (rect.left,rect.top,"PetIconPageDown");
	m_BtnDisplay.Init (rect.left,rect.top,"PetIconZoomOut");
	m_BtnPageUp.EnableWindow (false);
	m_BtnPageDown.EnableWindow (false);
	m_BtnDisplay.EnableWindow (true);

	return TRUE;
}

CMyPos CDlgMonsterHeads::GetEffectHeadPos(int x,int y)
{
	CMyPos pPosWord, posBG;
	g_objGameMap.Screen2World(x, y, pPosWord.x, pPosWord.y);
	g_objGameMap.World2Bg(pPosWord.x, pPosWord.y, posBG.x, posBG.y);

	return posBG;
}

BOOL CDlgMonsterHeads::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		FlashMonsterStatus ();
		CDlgMonsterHeads::CheckGenius () ;
		CRect rect;
		CDlgMonsterHeads::GetDlgRect (rect);
		CRect rcHead;
		for (int i = 0; i < 4; i++)
		{
			if (m_pHeadImg[i]->IsWindowEnabled())
			{
				m_pHeadImg[i]->Show(m_Pnt.x, m_Pnt.y);
				m_pImgHeadBack[i]->Show(m_Pnt.x, m_Pnt.y);
				m_pStaName[i]->Show (m_Pnt.x, m_Pnt.y);
				m_pStaLev[i]->Show (m_Pnt.x, m_Pnt.y);

				m_pPrgHp[i]->Show (m_Pnt.x,m_Pnt.y,(&m_Hp1)[i],(&m_Hp1)[i]);
				m_pPrgExp[i]->Show (m_Pnt.x,m_Pnt.y,(&m_Exp1)[i],(&m_Exp1)[i]);
				m_pPrgXp[i]->Show (m_Pnt.x,m_Pnt.y,(&m_Xp1)[i],(&m_Xp1)[i]);

				m_pEffectHead[i]->Process();
				m_pHeadImg[i]->GetWindowRect (rcHead);
				CMyPos posShow = GetEffectHeadPos(rcHead.left - rect.left + m_Pnt.x, rcHead.top - rect.top + m_Pnt.y);
				m_pEffectHead[i]->Show(posShow.x, posShow.y, NULL);
				if ((&m_bExpShow1)[i])
					m_pStaExp[i]->Show (m_Pnt.x, m_Pnt.y);
			}
		}

		switch(CDlgMonsterHeads::ShowProgressInfo ())
		{
		case 1:
			m_StaHp1.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 2:
			m_StaXp1.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 3:
			m_StaExp1.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 4:
			m_StaHp2.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 5:
			m_StaXp2.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 6:
			m_StaExp2.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 7:
			m_StaHp3.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 8:
			m_StaXp3.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 9:
			m_StaExp3.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 10:
			m_StaHp4.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 11:
			m_StaXp4.Show (m_Pnt.x,m_Pnt.y);
			break;
		case 12:
			m_StaExp4.Show (m_Pnt.x,m_Pnt.y);
			break;
		default:
			break;
		}
		for (int j = 0; j < 4; j++)
		{
			if (m_pBtnCall[j]->IsWindowEnabled ())
				m_pBtnCall[j]->Show (m_Pnt.x, m_Pnt.y);
			if (m_pBtnAttach[j]->IsWindowEnabled ())
				m_pBtnAttach[j]->Show (m_Pnt.x, m_Pnt.y);
			if (m_pImgOrder[j]->IsWindowEnabled ())
				m_pImgOrder[j]->Show (m_Pnt.x, m_Pnt.y);
			if (m_pBtnGenius[j]->IsWindowEnabled ())
				m_pBtnGenius[j]->Show (m_Pnt.x, m_Pnt.y);
			if (m_pImgBuy[j]->IsWindowEnabled ())
				m_pImgBuy[j]->Show (m_Pnt.x, m_Pnt.y);
			if (m_pBtnRide[j]->IsWindowEnabled ())
				m_pBtnRide[j]->Show (m_Pnt.x, m_Pnt.y);
		}

		if (m_BtnPageUp.IsWindowEnabled ())
			m_BtnPageUp.Show (m_Pnt.x, m_Pnt.y);
		if (m_BtnPageDown.IsWindowEnabled ())
			m_BtnPageDown.Show (m_Pnt.x, m_Pnt.y);
		if (m_BtnDisplay.IsWindowEnabled ())
			m_BtnDisplay.Show (m_Pnt.x, m_Pnt.y);

		if (m_bExpand && m_setMonsterHead.size () > 4)
		{
			CRect rcPage;
			m_BtnPageUp.GetWindowRect (rcPage);
			CDlgMonsterHeads::ScreenToClient (rcPage);
			char szPage[52];
			sprintf (szPage, " %d", m_nPage + 1);
			CMyBitmap::ShowString (m_Pnt.x + rcPage.left + 2, m_Pnt.y + rcPage.top + 13, 0xffffffff, szPage);
		}

		if (g_objHero.TestStatus (USERSTATUS_SORB_REFLECT))
		{
			for (int i = 0; i < 4; i++)
			{
				if (m_pImgHead[i]->IsWindowEnabled ())
				{
					CPet* pPet = g_objHero.GetPetByItem (m_pImgHead[i]->GetImageRealID ());
					if (pPet && pPet->m_bFlag1224)
						CDlgMonsterHeads::AddEffect ("combatforbid", pPet->GetID ());
				}
			}
		}
		CDlgMonsterHeads::ShowMonsterTip () ;
		CDlgMonsterHeads::ShowOrderTip () ;
	}
	return TRUE ;
}

void CDlgMonsterHeads::LoadMonsterHeads()
{
	int nAmount = g_objHero.GetItemAmount ( PACKAGE_PET ) ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_PET ) ;
		if ( pItem )
			SetMonsterHeads ( pItem->GetID () ) ;
	}
	m_nPage = 0 ;
}

static bool HdsLessOrder(OBJID idMonster1, OBJID idMonster2)
{
	int nOrder1 = g_objHero.GetPetOrder ( idMonster1 ) ;
	return nOrder1 < g_objHero.GetPetOrder ( idMonster2 ) ;
}

void CDlgMonsterHeads::SortMonsterHeads()
{
	std::sort ( m_setMonsterHead.begin (), m_setMonsterHead.end (), HdsGreaterId ) ;
	std::sort ( m_setMonsterHead.begin (), m_setMonsterHead.end (), HdsGreaterLevel ) ;
	std::sort ( m_setMonsterHead.begin (), m_setMonsterHead.end (), HdsGreaterRank ) ;
}

void CDlgMonsterHeads::OnBtnPageUp()
{
	UINT nPage = m_setMonsterHead.size () % 4 == 0 ? m_setMonsterHead.size () / 4 : m_setMonsterHead.size () / 4 + 1 ;
	if ( nPage == 0 )
		nPage = 1 ;
	if ( m_nPage == 0 )
		m_nPage = nPage - 1 ;
	else
		m_nPage-- ;
	CDlgMonsterHeads::ClearEffect () ;
	CDlgMonsterHeads::FlashMonsterHeads () ;
	if ( m_bExpand )
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_LAYOUT, !m_bExpand ) ;
}

void CDlgMonsterHeads::OnBtnPageDown()
{
	UINT nPage = m_setMonsterHead.size () % 4 == 0 ? m_setMonsterHead.size () / 4 : m_setMonsterHead.size () / 4 + 1 ;
	if ( nPage == 0 )
		nPage = 1 ;
	m_nPage = ( m_nPage + 1 ) % nPage ;
	CDlgMonsterHeads::ClearEffect () ;
	CDlgMonsterHeads::FlashMonsterHeads () ;
	if ( m_bExpand )
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_LAYOUT, !m_bExpand ) ;
}

void CDlgMonsterHeads::ShowLoyaltyEffect()
{
	if (!m_bExpand)
		return;
	if (m_nPage != 0)
		return;
	OBJID idPet = g_objHero.m_idData5BB8;
	if (idPet == 0)
		return;
	int i;
	for (i = 0; i < 4; i++)
	{
		if (m_pHeadImg[i]->GetImageRealID () == idPet)
			break;
	}
	if (i >= 4)
		return;
	CItem* pItem = g_objHero.GetItem (idPet);
	if (!pItem)
		return;
	if (pItem->GetAmount () < 50)
		m_pEffectHead[i]->Add ("interface054");
	else if (pItem->GetAmount () > 120)
		m_pEffectHead[i]->Add ("interface045");
}

void CDlgMonsterHeads::SetMonsterHeads(OBJID idMonster)
{
	if (!this->IsWindowEnabled ())
		CDlgMonsterHeads::EnableWindow ();
	m_bExpand = true;
	m_BtnDisplay.ChangeImage ("PetIconZoomOut");
	BOOL bShow = TRUE;
	for(int i= m_setMonsterHead.size ()-1;i>=0;i--)
	{
		if (m_setMonsterHead[i] == idMonster)
		{
			m_setMonsterHead.erase(m_setMonsterHead.begin() + i);
			bShow = FALSE;
		}
	}
	if (bShow)
	{
		if (m_setMonsterHead.size () >= 12)
			m_setMonsterHead.erase (m_setMonsterHead.begin ());
		m_setMonsterHead.push_back (idMonster);
	}
	FlashMonsterHeads ();
	CDlgMonsterHeads::UpdateTyroHelp () ;
}

void CDlgMonsterHeads::ResetMonsterHeads()
{
	m_BtnAttach1.EnableWindow (false);
	m_BtnAttach2.EnableWindow (false);
	m_BtnAttach3.EnableWindow (false);
	m_BtnAttach4.EnableWindow (false);

	m_BtnGenius1.EnableWindow (false);
	m_BtnGenius2.EnableWindow (false);
	m_BtnGenius3.EnableWindow (false);
	m_BtnGenius4.EnableWindow (false);

	m_ImgBuy1.EnableWindow (false);
	m_ImgBuy2.EnableWindow (false);
	m_ImgBuy3.EnableWindow (false);
	m_ImgBuy4.EnableWindow (false);

	m_BtnCall1.EnableWindow (false);
	m_BtnCall2.EnableWindow (false);
	m_BtnCall3.EnableWindow (false);
	m_BtnCall4.EnableWindow (false);

	m_ImgHead1.EnableWindow (false);
	m_ImgHead1.RemoveImage ();
	m_ImgHead2.EnableWindow (false);
	m_ImgHead2.RemoveImage ();
	m_ImgHead3.EnableWindow (false);
	m_ImgHead3.RemoveImage ();
	m_ImgHead4.EnableWindow (false);
	m_ImgHead4.RemoveImage ();

	m_bHeadClick1 = FALSE;
	m_bHeadClick2 = FALSE;
	m_bHeadClick3 = FALSE;
	m_bHeadClick4 = FALSE;

	m_ImgOrder1.EnableWindow (false);
	m_ImgOrder2.EnableWindow (false);
	m_ImgOrder3.EnableWindow (false);
	m_ImgOrder4.EnableWindow (false);

	m_BtnRide1.EnableWindow (false);
	m_BtnRide2.EnableWindow (false);
	m_BtnRide3.EnableWindow (false);
	m_BtnRide4.EnableWindow (false);
}

void CDlgMonsterHeads::OnLButtonDown(UINT nFlags, CPoint point)
{
	for (int i = 0; i < 4; i++)
	{
		if ((&m_rcExp1)[i].PtInRect (point) && m_pHeadImg[i]->IsWindowEnabled ())
		{
			(&m_bExpShow1)[i] = !(&m_bExpShow1)[i];
			CMyDialog::OnLButtonDown(nFlags, point);
			return;
		}
	}

	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgMonsterHeads::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgMonsterHeads::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgMonsterHeads::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMonsterHeads::OnRButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonUp(nFlags, point);
}

void CDlgMonsterHeads::OnBtnAttach1()
{
	if (m_ImgHead1.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead1.GetImageRealID();

		if (g_objHero.HasPetItem (idMonster))
		{
			g_objHero.UnAttachEudemon (idMonster);
			::PostCmd (HDS_CMD_DETACHED, 0);
			return;
		}
		if (g_objHero.GetPetByItemID (idMonster) != NULL && !g_objHero.HasPetItem (idMonster))
		{
			DelCallMonster(idMonster);
			g_objHero.AttachEudemon (idMonster);
			m_bAttached = true;
			::PostCmd (HDS_CMD_ATTACHED, 0);
		}
	}
}

void CDlgMonsterHeads::OnBtnAttach2()
{
	if (m_ImgHead2.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead2.GetImageRealID();
		if (g_objHero.HasPetItem (idMonster))
		{
			g_objHero.UnAttachEudemon (idMonster);
			::PostCmd (HDS_CMD_DETACHED, 0);
			return;
		}
		if (g_objHero.GetPetByItemID (idMonster) != NULL && !g_objHero.HasPetItem (idMonster))
		{
			DelCallMonster(idMonster);
			g_objHero.AttachEudemon (idMonster);
			m_bAttached = true;
			::PostCmd (HDS_CMD_ATTACHED, 0);
		}
	}
}

void CDlgMonsterHeads::OnBtnAttach3()
{
	if (m_ImgHead3.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead3.GetImageRealID();
		if (g_objHero.HasPetItem (idMonster))
		{
			g_objHero.UnAttachEudemon (idMonster);
			::PostCmd (HDS_CMD_DETACHED, 0);
			return;
		}
		if (g_objHero.GetPetByItemID (idMonster) != NULL && !g_objHero.HasPetItem (idMonster))
		{
			DelCallMonster(idMonster);
			g_objHero.AttachEudemon (idMonster);
			m_bAttached = true;
			::PostCmd (HDS_CMD_ATTACHED, 0);
		}
	}
}

void CDlgMonsterHeads::OnBtnAttach4()
{
	if (m_ImgHead4.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead4.GetImageRealID();
		if (g_objHero.HasPetItem (idMonster))
		{
			g_objHero.UnAttachEudemon (idMonster);
			return;
		}
		if (g_objHero.GetPetByItemID (idMonster) != NULL && !g_objHero.HasPetItem (idMonster))
		{
			DelCallMonster(idMonster);
			g_objHero.AttachEudemon (idMonster);
			m_bAttached = true;
		}
	}
}

bool CDlgMonsterHeads::CanCallMonster()
{
	if (g_objHero.m_bData502C)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61080));
		return false;
	}
	return true;
}

void CDlgMonsterHeads::OnBtnCall1()
{
	if (m_ImgHead1.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead1.GetImageRealID();
		if (g_objHero.GetPetByItemID (idMonster))
		{
			DelCallMonster(idMonster);
			CDlgMonsterHeads::KillMonster (idMonster);
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_LAYOUT, idMonster);
			::PostCmd (HDS_CMD_KILLED, 0);
			return;
		}
		if (CDlgMonsterHeads::CanCallMonster ())
		{
			AddCallMonster(idMonster);
			CDlgMonsterHeads::CallMonster (idMonster);
			::PostCmd (HDS_CMD_CALLED, 0);
		}
	}
}

void CDlgMonsterHeads::OnBtnCall2()
{
	if (m_ImgHead2.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead2.GetImageRealID();
		if (g_objHero.GetPetByItemID (idMonster))
		{
			DelCallMonster(idMonster);
			CDlgMonsterHeads::KillMonster (idMonster);
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_LAYOUT, idMonster);
			::PostCmd (HDS_CMD_KILLED, 0);
			return;
		}
		if (CDlgMonsterHeads::CanCallMonster ())
		{
			AddCallMonster(idMonster);
			CDlgMonsterHeads::CallMonster (idMonster);
			::PostCmd (HDS_CMD_CALLED, 0);
		}
	}
}

void CDlgMonsterHeads::OnBtnCall3()
{
	if (m_ImgHead3.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead3.GetImageRealID();
		if (g_objHero.GetPetByItemID (idMonster))
		{
			DelCallMonster(idMonster);
			CDlgMonsterHeads::KillMonster (idMonster);
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_LAYOUT, idMonster);
			::PostCmd (HDS_CMD_KILLED, 0);
			return;
		}
		if (CDlgMonsterHeads::CanCallMonster ())
		{
			AddCallMonster(idMonster);
			CDlgMonsterHeads::CallMonster (idMonster);
			::PostCmd (HDS_CMD_CALLED, 0);
		}
	}
}

void CDlgMonsterHeads::OnBtnCall4()
{
	if (m_ImgHead4.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead4.GetImageRealID();
		if (g_objHero.GetPetByItemID (idMonster))
		{
			DelCallMonster(idMonster);
			CDlgMonsterHeads::KillMonster (idMonster);
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_LAYOUT, idMonster);
			::PostCmd (HDS_CMD_KILLED, 0);
			return;
		}
		if (CDlgMonsterHeads::CanCallMonster ())
		{
			AddCallMonster(idMonster);
			CDlgMonsterHeads::CallMonster (idMonster);
			::PostCmd (HDS_CMD_CALLED, 0);
		}
	}
}

void CDlgMonsterHeads::OnImgHead1()
{
	if (m_ImgHead1.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead1.GetImageRealID();
		CItem* pMonster = g_objHero.GetItem (idMonster);
		if (pMonster)
		{
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_SELECT, idMonster);
		}
	}

}

void CDlgMonsterHeads::OnImgHead2()
{
	if (m_ImgHead2.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead2.GetImageRealID();
		CItem* pMonster = g_objHero.GetItem (idMonster);
		if (pMonster)
		{
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_SELECT, idMonster);

		}
	}
}

void CDlgMonsterHeads::OnImgHead3()
{
	if (m_ImgHead3.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead3.GetImageRealID();
		CItem* pMonster = g_objHero.GetItem (idMonster);
		if (pMonster)
		{
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_SELECT, idMonster);
		}
	}
}

void CDlgMonsterHeads::OnImgHead4()
{
	if (m_ImgHead4.GetImageLoadState ())
	{
		OBJID idMonster = m_ImgHead4.GetImageRealID();
		CItem* pMonster = g_objHero.GetItem (idMonster);
		if (pMonster)
		{
			CDlgMonsterHeads::GetParent ()->PostMessage(WM_MY_MESSAGE, HDS_MSG_SELECT, idMonster);
		}
	}
}

void CDlgMonsterHeads::OnBtnRide1()
{
	CDlgMonster::RideEudemon ( m_ImgHead1.GetImageRealID () ) ;
}

void CDlgMonsterHeads::OnBtnRide2()
{
	CDlgMonster::RideEudemon ( m_ImgHead2.GetImageRealID () ) ;
}

void CDlgMonsterHeads::OnBtnRide3()
{
	CDlgMonster::RideEudemon ( m_ImgHead3.GetImageRealID () ) ;
}

void CDlgMonsterHeads::OnBtnRide4()
{
	CDlgMonster::RideEudemon ( m_ImgHead4.GetImageRealID () ) ;
}

void CDlgMonsterHeads::UpdateMonsterHeads()
{
	int i;
	for (i = m_setMonsterHead.size () - 1; i >= 0; i--)
	{
		if (g_objHero.GetItem (m_setMonsterHead[i]) == NULL)
			m_setMonsterHead.erase (m_setMonsterHead.begin () + i);
	}
	int nAmount = m_setMonsterHead.size ();
	int nPackage = g_objHero.GetItemAmount (PACKAGE_PET);
	for (int j = 0; j < nPackage; j++)
	{
		CItem* pMonster = g_objHero.GetItemByIndex (j, PACKAGE_PET);
		if (pMonster)
		{
			for (i = 0; i < nAmount; i++)
			{
				if (m_setMonsterHead[i] == pMonster->GetID ())
					break;
			}
			if (i == nAmount)
				m_setMonsterHead.push_back (pMonster->GetID ());
		}
	}
	CDlgMonsterHeads::UpdateTyroHelp () ;
}

void CDlgMonsterHeads::FlashMonsterHeads()
{
	for (int k = 0; k < 4; k++)
		if (!m_pHeadImg[k]->IsWindowEnabled ())
			(&m_bExpShow1)[k] = false;
	ResetMonsterHeads();
	int nAmount = m_setMonsterHead.size ();
	for(int i=nAmount -1;i >=0;i--)
	{
		CItem* pMonster = g_objHero.GetItem (m_setMonsterHead[i]);
		if(pMonster == NULL)
		{
			m_setMonsterHead.erase (m_setMonsterHead.begin()+i);
		}
	}
	if (nAmount <= 4)
		m_nPage = 0;
	nAmount = m_setMonsterHead.size () - m_nPage * 4;
	if (nAmount > 4)
		nAmount = 4;
	else if (nAmount < 0)
		nAmount = 0;

	CRect rect;
	GetDlgRect (rect);
	int nWidth = m_nWidth / 4;
	CRect rcDisplay;
	m_BtnDisplay.GetWindowRect (rcDisplay);
	if (m_bExpand)
		nWidth *= nAmount;
	else
		nWidth = 10;
	if (rect.right - nWidth - rect.left < rcDisplay.right - rcDisplay.left)
		nWidth = rect.right - rcDisplay.right - rect.left + rcDisplay.left - 1;
	CDlgMonsterHeads::ScreenToClient (rcDisplay);
	CRect rcHeads (0, 0, nWidth, rect.bottom - rect.top);
	rcDisplay.bottom = rect.bottom - rect.top;
	CRgn rgnWnd, rgnHeads, rgnDisplay;
	rgnHeads.CreateRectRgnIndirect (rcHeads);
	rgnDisplay.CreateRectRgnIndirect (rcDisplay);
	rgnHeads.CombineRgn (&rgnHeads, &rgnDisplay, RGN_OR);
	CDlgMonsterHeads::SetWindowRgn (rgnHeads, TRUE);
	if (!m_bExpand)
		return;

	int nSize = m_setMonsterHead.size ();
	for(int i = m_nPage * 4, j = 0; i < nSize && j < 4; i++, j++)
	{
		CItem* pMonster = g_objHero.GetItem (m_setMonsterHead[i]);
		CPet* pPet = g_objHero.GetPetByItemID(pMonster->GetID());
		if (pMonster != NULL)
		{
			int nIndex = i % 4;
			m_pHeadImg[nIndex]->EnableWindow ();
			m_pStaName[nIndex]->SetWindowText (pMonster->GetMonsterName ());
			if (!pMonster->IsMonsterDie () && pMonster->GetWarGhostExp () > 0)
				m_pHeadImg[nIndex]->InsertImage(NULL,pMonster->GetID(),pMonster->GetTypeID(),2);
			else
				m_pHeadImg[nIndex]->InsertImage(NULL,pMonster->GetID(),pMonster->GetTypeID(),3);
		}
	}
	if (m_bExpand && m_setMonsterHead.size () > 4)
	{
		m_BtnPageUp.EnableWindow (true);
		m_BtnPageDown.EnableWindow (true);
	}
	else
	{
		m_BtnPageUp.EnableWindow (false);
		m_BtnPageDown.EnableWindow (false);
	}
	CDlgMonsterHeads::UpdateTyroHelp () ;
}

BOOL CDlgMonsterHeads::CallMonster(OBJID idMonster)
{
	if (g_objHero.IsDead () )
		return FALSE;
	CItem* pMonster = g_objHero.GetItem (idMonster);
	if (pMonster && g_objHero.GetPetByItemID (idMonster) == NULL)
	{
		if (pMonster->GetAmount() < 50)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10822));
			return FALSE;
		}
		if (pMonster->GetAmountLimit() < g_objHero.GetLev() + 10
			&& g_objHero.GetCallPetAmount() + g_objHero.GetPetItemAmount() < (int)g_objHero.m_dwMaxPetCall
			&& g_objHero.GetLev() >= pMonster->GetLevelRequired()
			&& (pMonster->GetProfessionRequired() == 0 || g_objHero.GetProfession() == pMonster->GetProfessionRequired()))
		{
			g_objHero.CallEudenmon (idMonster);
			return TRUE;
		}
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10808));
		return FALSE;
	}
	else
		return FALSE;
}

void CDlgMonsterHeads::ReCallMonsters ()
{
	if (g_objHero.IsDead ())
		return;

	for(int i=0;i<12;i++)
	{
		OBJID idMonster = m_setMonsterCall[i];
		if (idMonster != 0)
		{
			CItem* pMonster = g_objHero.GetItem (idMonster);
			if (pMonster && g_objHero.GetPetByItemID (idMonster) == NULL)
			{
				if (pMonster->GetAmount() < 50)
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10822));
					return;
				}
				if (pMonster->GetAmountLimit() >= g_objHero.GetLev() + 10
					|| g_objHero.GetCallPetAmount() >= (int)g_objHero.m_dwMaxPetCall
					|| g_objHero.GetLev() < pMonster->GetLevelRequired()
					|| (pMonster->GetProfessionRequired() != 0 && g_objHero.GetProfession() != pMonster->GetProfessionRequired()))
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10808));
					return;
				}
				g_objHero.CallEudenmon (idMonster);
			}
		}
	}
}

void CDlgMonsterHeads::ResetCallMonster()
{
	memset (m_setMonsterCall, 0, 8 * sizeof (OBJID));
}

BOOL CDlgMonsterHeads::KillMonster(OBJID idMonster)
{
	CItem* pMonster = g_objHero.GetItem (idMonster);
	if (pMonster && g_objHero.GetPetByItemID (idMonster) != NULL)
	{
		g_objHero.KillEudenmon (idMonster);
		return TRUE;
	}
	else
		return FALSE;
}

void CDlgMonsterHeads::HideAttachBtns()
{
	m_BtnAttach1.EnableWindow (false);
	m_BtnAttach2.EnableWindow (false);
	m_BtnAttach3.EnableWindow (false);
	m_BtnAttach4.EnableWindow (false);
	m_BtnGenius1.EnableWindow (false);
	m_BtnGenius2.EnableWindow (false);
	m_BtnGenius3.EnableWindow (false);
	m_BtnGenius4.EnableWindow (false);
}


void CDlgMonsterHeads::FlashMonsterStatus()
{
	if (!m_bExpand)
		return;
	int nAmount = m_setMonsterHead.size ();
	if (nAmount <=0)
		return;
	for(int i = m_nPage * 4, j = 0; i < nAmount && j < 4; i++, j++)
	{
		CItem* pMonster = g_objHero.GetItem (m_setMonsterHead[i]);
		if (pMonster != NULL)
		{
			int nIndex = i % 4;
			m_pStaName[nIndex]->SetWindowText (pMonster->GetMonsterName ());
			__int64 i64PetExp = g_objHero.GetNextLevelExp (pMonster->QueryEudemonInfo () ? pMonster->QueryEudemonInfo ()->m_dwData31C : 1, pMonster->GetAmountLimit ());
			(&m_Hp1)[nIndex] = pMonster->GetWarGhostExp ();
			__int64 i64Exp = 0;
			if (pMonster->QueryEudemonInfo ())
				i64Exp = ((__int64)pMonster->QueryEudemonInfo ()->m_dwData34 << 32) | pMonster->QueryEudemonInfo ()->m_dwData30;
			(&m_Exp1)[nIndex] = Int64MulDiv (i64Exp, i64PetExp, 100000);
			m_pPrgHp[nIndex]->ResetValue (0,pMonster->GetOriginalAmountLimit ());
			m_pPrgExp[nIndex]->ResetValue (0,100000);

			if (pMonster->GetRecord0A8 ())
			{
				if (((DWORD*)pMonster->GetRecord0A8 ())[2] + 600000 < ::TimeGet ())
					pMonster->FreeRecord0A8 ();
				else
					m_pImgBuy[nIndex]->EnableWindow ();
			}
			else
				m_pImgBuy[nIndex]->EnableWindow (false);

			CPet* pPet = g_objHero.GetPetByItemID (pMonster->GetID ());
			if (pPet)
			{
				(&m_Xp1)[nIndex] = pPet->GetPotential ();

				m_pBtnCall[nIndex]->ChangeImage ("MainPetRecall");
				if (!m_pBtnCall[nIndex]->IsWindowEnabled() && pMonster->GetAmount () >= 50)
					m_pBtnCall[nIndex]->EnableWindow ();

				if (!g_objHero.HasPetItem (pMonster->GetID ()) && pMonster->TestData270 (1) && g_objHero.GetLev () >= 10
					&& !pPet->TestStatus (USERSTATUS_GHOST))
				{
					if (!m_pBtnAttach[nIndex]->IsWindowEnabled())
						m_pBtnAttach[nIndex]->EnableWindow ();
					m_pBtnAttach[nIndex]->ChangeImage("MainPetCostar");
					m_pImgOrder[nIndex]->EnableWindow (false);
				}
				if (!pPet->TestStatus (USERSTATUS_GHOST) && pMonster->HasMagicSlot ())
					m_pBtnGenius[nIndex]->EnableWindow ();
			}
			else
			{
				(&m_Xp1)[nIndex] = 0;
				if (g_objHero.HasPetItem (pMonster->GetID()))
				{
					m_pBtnAttach[nIndex]->ChangeImage("MainPetDisjoint");
					m_pBtnAttach[nIndex]->EnableWindow ();
					if (pMonster->HasMagicSlot ())
						m_pBtnGenius[nIndex]->EnableWindow ();

					m_pBtnCall[nIndex]->EnableWindow (false);
					m_pImgOrder[nIndex]->EnableWindow ();
				}
				else
				{
					m_pBtnAttach[nIndex]->EnableWindow (false);
					m_pBtnGenius[nIndex]->EnableWindow (false);

					if (!m_pBtnCall[nIndex]->IsWindowEnabled() && pMonster->GetAmount () >= 50)
						m_pBtnCall[nIndex]->EnableWindow ();
					m_pBtnCall[nIndex]->ChangeImage ("MainPetBattle");
					m_pImgOrder[nIndex]->EnableWindow (false);
				}
			}
			m_pImgOrder[nIndex]->SetCurFrame (g_objHero.GetPetOrder (m_pHeadImg[nIndex]->GetImageRealID ()) - 1);

			DWORD dwLife = pMonster->GetWarGhostExp ();
			DWORD dwMaxLife = pMonster->GetOriginalAmountLimit ();
			if (dwLife >0 )
			{
				if (dwLife <= dwMaxLife*3/10
					&& dwLife > dwMaxLife*2/10)
				{
					if (!m_pEffectHead[nIndex]->TestEffect("interface001"))
						m_pEffectHead[nIndex]->Add("interface001");
					m_pPrgHp[nIndex]->SetProgressID("ProgressPetHp");
				}
				else if (dwLife <= dwMaxLife*2/10
					&& dwLife > dwMaxLife/10)
				{
					m_pPrgHp[nIndex]->SetProgressID("ProgressPetHp");
				}
				else if (dwLife <= dwMaxLife/10)
				{
					if (!m_pEffectHead[nIndex]->TestEffect("interface001"))
						m_pEffectHead[nIndex]->Add("interface001");
				}
				else
				{
					m_pEffectHead[nIndex]->DeleteByName("interface001");
					m_pPrgHp[nIndex]->SetProgressID("ProgressPetHp");
				}
			}
			else
			{
				m_pEffectHead[nIndex]->DeleteByName("interface001");
			}

			if(!pMonster->IsMonsterDie() && pMonster->GetWarGhostExp () > 0)
				m_pHeadImg[nIndex]->InsertImage (NULL, pMonster->GetID (),pMonster->GetTypeID (),2);
			else
			{
				m_pHeadImg[nIndex]->InsertImage (NULL, pMonster->GetID (),pMonster->GetTypeID (),3);
				m_pBtnAttach[nIndex]->EnableWindow (false);
				m_pBtnGenius[nIndex]->EnableWindow (false);
				m_pPrgHp[nIndex]->SetProgressID("ProgressPetSoul");
			}

			m_pPrgXp[nIndex]->ResetValue (0, 100);

			char szInfo[256]="";
			sprintf (szInfo,"%d",pMonster->GetAmountLimit ());
			m_pStaLev[nIndex]->SetWindowText (szInfo);

			sprintf (szInfo,"%d/%d",(&m_Hp1)[nIndex],pMonster->GetOriginalAmountLimit ());
			m_pStaHp[nIndex]->SetWindowText (szInfo);

			sprintf (szInfo,"%d/%d",(&m_Xp1)[nIndex],100);
			m_pStaXp[nIndex]->SetWindowText (szInfo);

			if (i64PetExp == 0)
			{
				int idMsg = 100168;
				strcpy(szInfo,(char*)GameDataSetQuery()->GetStr(idMsg));
			}
			else
			{
				double dRate = (double)(&m_Exp1)[nIndex]*0.001;
				sprintf(szInfo,"%0.2f%%",dRate);
			}
			m_pStaExp[nIndex]->SetWindowText (szInfo);

			if (pMonster->TestData270 (4))
			{
				m_pBtnRide[nIndex]->EnableWindow ();
				if (g_objHero.m_Info.dwData90 == pMonster->GetID () && g_objHero.GetMount () != 0)
					m_pBtnRide[nIndex]->ChangeImage ("MainPetDismount");
				else
					m_pBtnRide[nIndex]->ChangeImage ("MainPetrRide");
			}
			else
				m_pBtnRide[nIndex]->EnableWindow (false);
		}
	}
}

void CDlgMonsterHeads::ClearEffect()
{
	for ( int i = 0; i < 4; i++ )
		m_pEffectHead[i]->Clear () ;
}

void CDlgMonsterHeads::AddEffect(char* szEffect, OBJID idPet)
{
	if (!m_bExpand)
		return;
	if (idPet == 0)
	{
		CDlgMonsterHeads::ClearEffect () ;
		for (int k = 0; k < 4; k++)
		{
			m_pEffectHead[k]->Add (szEffect) ;
			m_pEffectHead[k]->EverPlay () ;
		}
		return;
	}
	CPet* pPet = g_objHero.GetPet(idPet);
	if (!pPet)
		return;
	int nAmount = m_setMonsterHead.size ();
	if (nAmount <=0)
		return;
	int i;
	for(i=0;i<nAmount;i++)
	{
		CItem* pMonster = g_objHero.GetItem (m_setMonsterHead[i]);
		if (pPet->GetItemID() == pMonster->GetID())
			break;
	}
	if (i == nAmount)
		return;
	if (m_nPage != (i + 1) / 4)
		return;
	int nIndex = i % 4;
	if (!m_pEffectHead[nIndex]->TestEffect (szEffect))
		m_pEffectHead[nIndex]->Add(szEffect);
}


int CDlgMonsterHeads::ShowProgressInfo ()
{
	POINT mousePnt ;
	GetCursorPos ( &mousePnt ) ;
	CRect PrgRect[12];

	int nAmount = 0;
	if(m_ImgHead1.GetImageLoadState ())
	{
		m_ProgressHp1.GetWindowRect(PrgRect[0]);
		m_ProgressXp1.GetWindowRect(PrgRect[1]);
		m_ProgressExp1.GetWindowRect (PrgRect[2]);
		nAmount +=3;
	}

	if(m_ImgHead2.GetImageLoadState ())
	{
		m_ProgressHp2.GetWindowRect(PrgRect[3]);
		m_ProgressXp2.GetWindowRect(PrgRect[4]);
		m_ProgressExp2.GetWindowRect (PrgRect[5]);
		nAmount +=3;
	}

	if(m_ImgHead3.GetImageLoadState ())
	{
		m_ProgressHp3.GetWindowRect(PrgRect[6]);
		m_ProgressXp3.GetWindowRect(PrgRect[7]);
		m_ProgressExp3.GetWindowRect (PrgRect[8]);
		nAmount +=3;
	}

	if(m_ImgHead4.GetImageLoadState ())
	{
		m_ProgressHp4.GetWindowRect(PrgRect[9]);
		m_ProgressXp4.GetWindowRect(PrgRect[10]);
		m_ProgressExp4.GetWindowRect (PrgRect[11]);
		nAmount +=3;
	}

	int nIndex = 0;
	for(int i=0;i<nAmount;i++)
	{
		if (PrgRect[i].PtInRect(mousePnt))
		{
			nIndex = i+1;
			break;
		}
	}
	return nIndex;
}

void CDlgMonsterHeads::AddCallMonster(OBJID idPet)
{
	int i =0 ;
	for(i=0;i<12;i++)
	{
		if (m_setMonsterCall[i] == idPet)
		{
			return;
		}
	}
	for(i=0;i<12;i++)
	{
		if (m_setMonsterCall[i] == 0)
		{
			m_setMonsterCall[i] = idPet;
			return;
		}
	}
}

void CDlgMonsterHeads::DelCallMonster(OBJID idPet)
{
	for(int i=0;i<12;i++)
	{
		if (m_setMonsterCall[i] == idPet)
		{
			m_setMonsterCall[i] = 0;
			return;
		}
	}
}

void CDlgMonsterHeads::UpdataCallMonster()
{
	for(int i=0;i< 12;i++)
	{
		if (m_setMonsterCall[i] != 0)
		{
			CItem* pPet  = g_objHero.GetItem(m_setMonsterCall[i]);
			if (pPet && pPet->GetWarGhostExp() > 0)
				continue;
			else
				m_setMonsterCall[i] = 0;
		}
	}
}

void CDlgMonsterHeads::OnBtnDisplay()
{
	m_bExpand = !m_bExpand ;
	if ( m_bExpand )
	{
		HdsPlayLayoutSound ( this, CDlgMonsterHeads::IDD, "SoundZoomOut" ) ;
		m_BtnDisplay.ChangeImage ( "PetIconZoomOut" ) ;
	}
	else
	{
		HdsPlayLayoutSound ( this, CDlgMonsterHeads::IDD, "SoundZoomIn" ) ;
		m_BtnDisplay.ChangeImage ( "PetIconZoomIn" ) ;
		m_BtnPageUp.EnableWindow ( false ) ;
		m_BtnPageDown.EnableWindow ( false ) ;
	}
	CDlgMonsterHeads::FlashMonsterHeads () ;
	if ( !m_bExpand )
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_LAYOUT, m_bExpand ) ;
}

void CDlgMonsterHeads::ArrangeMonsterHeads()
{
	CDlgMonsterHeads::HideAttachBtns () ;
	if ( m_setMonsterHead.size () == 0 )
		return ;
	CDlgMonsterHeads::SortMonsterHeads () ;

	std::vector<OBJID> setAttach ;
	std::vector<OBJID>::iterator it ;
	for ( it = m_setMonsterHead.begin (); it != m_setMonsterHead.end (); )
	{
		OBJID idMonster = *it ;
		if ( g_objHero.HasPetItem ( idMonster ) )
		{
			setAttach.push_back ( idMonster ) ;
			it = m_setMonsterHead.erase ( it ) ;
		}
		else
			it++ ;
	}
	if ( setAttach.size () )
	{
		std::sort ( setAttach.begin (), setAttach.end (), HdsLessOrder ) ;
		m_setMonsterHead.insert ( m_setMonsterHead.begin (), setAttach.begin (), setAttach.end () ) ;
	}
	int nFront = setAttach.size () ;

	CPet* pPet = ( CPet* ) g_objHero.GetPetRole ( g_objHero.m_idData5BB8 ) ;
	if ( pPet )
	{
		for ( it = m_setMonsterHead.begin (); it != m_setMonsterHead.end (); )
		{
			if ( *it == pPet->GetItemID () )
				it = m_setMonsterHead.erase ( it ) ;
			else
				it++ ;
		}
		OBJID idItem = pPet->GetItemID () ;
		m_setMonsterHead.insert ( m_setMonsterHead.begin () + nFront, 1, idItem ) ;
	}

	std::vector<OBJID> setCall ;
	for ( it = m_setMonsterHead.begin (); it != m_setMonsterHead.end (); )
	{
		OBJID idMonster = *it ;
		if ( g_objHero.GetPetByItemID ( idMonster ) )
		{
			setCall.push_back ( idMonster ) ;
			it = m_setMonsterHead.erase ( it ) ;
		}
		else
			it++ ;
	}
	if ( setCall.size () )
	{
		std::sort ( setCall.begin (), setCall.end (), HdsGreaterRank ) ;
		m_setMonsterHead.insert ( m_setMonsterHead.begin () + nFront, setCall.begin (), setCall.end () ) ;
	}
	CDlgMonsterHeads::UpdateTyroHelp () ;
}

void CDlgMonsterHeads::SplitTipText(char* pszText, int nWidth, int** ppLine, int nMax, int* pnLines)
{
	memset ( *ppLine, 0, nMax ) ;
	int nLine = 0 ;
	int nHalf = 0 ;
	char szText[256] ;
	sprintf ( szText, "%s%s", "  ", pszText ) ;
	UINT i = 0 ;
	if ( strlen ( szText ) != 0 )
	{
		for ( ; i < strlen ( szText ) && nLine < nMax - 1; i++ )
		{
			if ( CMyBitmap::IsDBCSLeadByte ( szText, i ) )
			{
				*pnLines += 2 ;
				i++ ;
			}
			else
			{
				nHalf++ ;
				*pnLines += 1 ;
			}
			if ( *pnLines >= nWidth )
			{
				if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
				{
					int nLow = i - nWidth ;
					for ( int k = i; k > nLow; k-- )
					{
						if ( szText[k] == ' ' )
						{
							i = k ;
							break ;
						}
					}
				}
				if ( nHalf % 2 == 0 )
				{
					nHalf = 0 ;
					*pnLines = 0 ;
					nLine++ ;
					(*ppLine)[nLine] = i + 1 ;
				}
				else
				{
					int nPos = i - *pnLines ;
					nHalf = 0 ;
					*pnLines = 0 ;
					nLine++ ;
					(*ppLine)[nLine] = nPos + 2 + nWidth ;
				}
			}
		}
	}
	if ( *pnLines < nWidth && *pnLines != 0 )
	{
		nLine++ ;
		(*ppLine)[nLine] = i ;
	}
	*pnLines = nLine ;
}

void CDlgMonsterHeads::ShowTipText(int x, int y, char* pszText, int* pLine, int nLines, int nWidth, int nFontSize, DWORD dwColor)
{
	char szText[256] ;
	sprintf ( szText, "%s%s", "  ", pszText ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	char szLine[256] = "" ;
	if ( nLines <= 0 )
		return ;
	int nStep = nFontSize * 3 / 2 ;
	for ( int i = 0; i < nLines; i++ )
	{
		strncpy ( szLine, szText + pLine[i], pLine[i + 1] - pLine[i] ) ;
		szLine[pLine[i + 1] - pLine[i]] = 0 ;
		CMyBitmap::ShowString ( x, y, dwColor, szLine, NULL, nFontSize ) ;
		y += nStep ;
	}
}

void CDlgMonsterHeads::ShowMonsterTip()
{
	int nHead ;
	for ( nHead = 0; nHead < 4; nHead++ )
	{
		if ( m_pImgHead[nHead]->IsWindowEnabled () && m_pImgHead[nHead]->IsMouseFocus () )
			break ;
	}
	if ( nHead == 4 )
	{
		m_dwTipTime = 0 ;
		return ;
	}
	OBJID idMonster = m_pImgHead[nHead]->GetImageRealID () ;
	if ( m_dwTipTime == 0 )
		m_dwTipTime = ::TimeGet () ;
	if ( ::TimeGet () < m_dwTipTime + 500 )
		return ;
	CRect rcHead ;
	m_pImgHead[nHead]->GetWindowRect ( rcHead ) ;
	CDlgMonsterHeads::ScreenToClient ( rcHead ) ;
	int nX = m_Pnt.x + rcHead.left + 10 ;
	int nY = rcHead.top + m_Pnt.y + 50 ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nLine[64] = { 0 } ;
	int nLines = 0 ;
	CItem* pMonster = g_objHero.GetItem ( idMonster ) ;
	if ( pMonster == NULL )
		return ;
	int nKind = pMonster->GetTypeID () % 10 ;
	int nLev = pMonster->GetAmountLimit () ;
	char* pszName = pMonster->GetMonsterName () ;
	bool bRanked = ( pMonster->GetData274 () != 0 || nKind != 0 ) ;
	BOOL bText = false ;
	DWORD dwRank = pMonster->GetData2B0 () ;
	char szText[256] ;
	if ( pMonster->IsMonsterDie () )
	{
		strcpy ( szText, GameDataSetQuery()->GetStr ( 140785 ) ) ;
		bText = true ;
	}
	else if ( pMonster->GetAmount () < 50 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 140789 ), pszName ) ;
		bText = true ;
	}
	else
	{
		double dRank = (double)(int)dwRank * (double)0.01f ;
		if ( ( dRank < 5.1 && nLev >= 50 ) || ( dRank >= 5.1 && dRank < 10.1 && nLev >= 70 ) || ( dRank >= 10.1 && nLev >= 80 ) )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 140788 ), pszName ) ;
			bText = true ;
		}
		else if ( nKind == 1 )
		{
			if ( nLev >= 40 )
			{
				sprintf ( szText, GameDataSetQuery()->GetStr ( 140787 ), pszName ) ;
				bText = true ;
			}
		}
		else if ( nKind < 1 )
		{
			if ( nLev >= 20 )
			{
				sprintf ( szText, GameDataSetQuery()->GetStr ( 140786 ), pszName ) ;
				bText = true ;
			}
		}
	}
	int* pLine = nLine ;
	if ( bText )
		CDlgMonsterHeads::SplitTipText ( szText, 20, &pLine, 32, &nLines ) ;
	int nHeight = nLines * 36 / 2 + rcHead.top + 93 ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rcSrc ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, nX - 10, nY - 5, &rcSrc, 140, nHeight ) ;
		}
	}
	char szLine[256] = { 0 } ;
	if ( bRanked )
		sprintf ( szLine, "%s%d/%d", GameDataSetQuery()->GetStr ( 140780 ), pMonster->GetMinAttack (), pMonster->GetMaxAttack () ) ;
	else
		sprintf ( szLine, "%s%s", GameDataSetQuery()->GetStr ( 140780 ), GameDataSetQuery()->GetStr ( 140001 ) ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szLine, NULL, 12 ) ;
	if ( bRanked )
		sprintf ( szLine, "%s%d", GameDataSetQuery()->GetStr ( 140781 ), pMonster->GetDefense () ) ;
	else
		sprintf ( szLine, "%s%s", GameDataSetQuery()->GetStr ( 140781 ), GameDataSetQuery()->GetStr ( 140001 ) ) ;
	CMyBitmap::ShowString ( nX, nY + 18, 0xffffffff, szLine, NULL, 12 ) ;
	if ( bRanked )
		sprintf ( szLine, "%s%d/%d", GameDataSetQuery()->GetStr ( 140782 ), pMonster->GetMagicAttackModify (), pMonster->GetMaxMagicAttack () ) ;
	else
		sprintf ( szLine, "%s%s", GameDataSetQuery()->GetStr ( 140782 ), GameDataSetQuery()->GetStr ( 140001 ) ) ;
	CMyBitmap::ShowString ( nX, nY + 36, 0xffffffff, szLine, NULL, 12 ) ;
	if ( bRanked )
		sprintf ( szLine, "%s%d", GameDataSetQuery()->GetStr ( 140783 ), pMonster->GetTypeMagicDefence () ) ;
	else
		sprintf ( szLine, "%s%s", GameDataSetQuery()->GetStr ( 140783 ), GameDataSetQuery()->GetStr ( 140001 ) ) ;
	CMyBitmap::ShowString ( nX, nY + 54, 0xffffffff, szLine, NULL, 12 ) ;
	if ( (int)dwRank >= 100 )
	{
		sprintf ( szLine, "%s%s %d", GameDataSetQuery()->GetStr ( 140784 ), GameDataSetQuery()->GetStr ( 10133 ), (int)dwRank / 100 ) ;
		if ( !m_EffectTip.TestEffect ( "PetStar" ) )
			m_EffectTip.Add ( "PetStar" ) ;
		CMyPos posWorld, posShow ;
		g_objGameMap.Screen2World ( strlen ( szLine ) * 12 / 2 + nX + 1, nY + 72, posWorld.x, posWorld.y ) ;
		g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posShow.x, posShow.y ) ;
		m_EffectTip.Process () ;
		m_EffectTip.Show ( posShow.x, posShow.y, NULL ) ;
	}
	else if ( bRanked )
		sprintf ( szLine, "%s%s", GameDataSetQuery()->GetStr ( 140784 ), pMonster->GetRankName () ) ;
	else
		sprintf ( szLine, "%s%s", GameDataSetQuery()->GetStr ( 140784 ), GameDataSetQuery()->GetStr ( 140001 ) ) ;
	CMyBitmap::ShowString ( nX, nY + 72, 0xffffffff, szLine, NULL, 12 ) ;
	if ( bText )
		CDlgMonsterHeads::ShowTipText ( nX, nY + 72 + 18, szText, nLine, nLines, 20, 12, 0xffffffff ) ;
}

void CDlgMonsterHeads::OnDblClkHead(int nIndex)
{
	CItem* pMonster = g_objHero.GetItem ( m_pImgHead[nIndex]->GetImageRealID () ) ;
	int nAmount = g_objHero.GetItemAmount ( PACKAGE_PET ) ;
	for ( int i = 0; i < nAmount; i++ )
	{
		if ( g_objHero.GetItemByIndex ( i, PACKAGE_PET ) == pMonster )
		{
			CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_PACKAGE, i ) ;
			return ;
		}
	}
}

BOOL CDlgMonsterHeads::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDBLCLK )
	{
		for ( int i = 0; i < 4; i++ )
		{
			if ( m_pImgHead[i]->IsWindowEnabled () && m_pImgHead[i]->IsMouseFocus () )
			{
				CDlgMonsterHeads::OnDblClkHead ( i ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgMonsterHeads::OnBtnGenius1()
{
	if ( m_ImgHead1.GetImageLoadState () )
	{
		OBJID idMonster = m_ImgHead1.GetImageRealID () ;
		m_idGenius = idMonster ;
		m_nGenius = 1 ;
		MonsterTalentRec* pRec = new MonsterTalentRec ;
		pRec->idMonster = idMonster ;
		pRec->nHead = 1 ;
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_GENIUS, ( LPARAM )pRec ) ;
	}
}

void CDlgMonsterHeads::OnBtnGenius2()
{
	if ( m_ImgHead2.GetImageLoadState () )
	{
		OBJID idMonster = m_ImgHead2.GetImageRealID () ;
		m_idGenius = idMonster ;
		m_nGenius = 2 ;
		MonsterTalentRec* pRec = new MonsterTalentRec ;
		pRec->idMonster = idMonster ;
		pRec->nHead = 2 ;
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_GENIUS, ( LPARAM )pRec ) ;
	}
}

void CDlgMonsterHeads::OnBtnGenius3()
{
	if ( m_ImgHead3.GetImageLoadState () )
	{
		OBJID idMonster = m_ImgHead3.GetImageRealID () ;
		m_idGenius = idMonster ;
		m_nGenius = 3 ;
		MonsterTalentRec* pRec = new MonsterTalentRec ;
		pRec->idMonster = idMonster ;
		pRec->nHead = 3 ;
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_GENIUS, ( LPARAM )pRec ) ;
	}
}

void CDlgMonsterHeads::OnBtnGenius4()
{
	if ( m_ImgHead4.GetImageLoadState () )
	{
		OBJID idMonster = m_ImgHead4.GetImageRealID () ;
		m_idGenius = idMonster ;
		m_nGenius = 4 ;
		MonsterTalentRec* pRec = new MonsterTalentRec ;
		pRec->idMonster = idMonster ;
		pRec->nHead = 4 ;
		CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_GENIUS, ( LPARAM )pRec ) ;
	}
}

void CDlgMonsterHeads::CheckGenius()
{
	if ( m_idGenius == 0 )
		return ;
	UINT i ;
	for ( i = 0; i < m_setMonsterHead.size (); i++ )
	{
		if ( m_idGenius == m_setMonsterHead[i] )
			break ;
	}
	if ( m_nGenius == (int)i + 1 )
		return ;
	if ( (int)i >= 4 )
	{
		m_nGenius = 0 ;
		m_idGenius = 0 ;
	}
	else
		m_nGenius = i + 1 ;
	MonsterTalentRec* pRec = new MonsterTalentRec ;
	pRec->idMonster = 0 ;
	pRec->nHead = m_nGenius ;
	CDlgMonsterHeads::GetParent ()->PostMessage ( WM_MY_MESSAGE, HDS_MSG_GENIUS, ( LPARAM )pRec ) ;
}

void CDlgMonsterHeads::ShowOrderTip()
{
	CMyImage* pImgOrder[4] = { &m_ImgOrder1, &m_ImgOrder2, &m_ImgOrder3, &m_ImgOrder4 } ;
	CRect rcOrder ;
	int i ;
	for ( i = 0; i < 4; i++ )
	{
		if ( pImgOrder[i]->IsWindowEnabled () )
		{
			POINT ptMouse ;
			::GetCursorPos ( &ptMouse ) ;
			pImgOrder[i]->GetWindowRect ( rcOrder ) ;
			if ( rcOrder.PtInRect ( ptMouse ) )
				break ;
		}
	}
	if ( i == 4 )
		return ;
	CDlgMonsterHeads::ScreenToClient ( rcOrder ) ;
	int nFrame = pImgOrder[i]->GetCurFrame () ;
	int nX = m_Pnt.x + rcOrder.left ;
	int nY = m_Pnt.y + rcOrder.bottom + 5 ;
	CItem* pMonster = g_objHero.GetItem ( m_pImgHead[i]->GetImageRealID () ) ;
	if ( pMonster == NULL )
		return ;
	char szText[255] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( nFrame + 141259 ), pMonster->GetMonsterName () ) ;
	std::vector<std::string> setLine ;
	CutText ( std::string ( szText ), 10, &setLine ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rcSrc ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, nX - 4, nY - 4, &rcSrc, sizeFont.iWidth * 20 + 8, setLine.size () * sizeFont.iHeight + 10 ) ;
		}
	}
	int nLineY = nY ;
	for ( std::vector<std::string>::iterator it = setLine.begin (); it != setLine.end (); it++ )
	{
		CMyBitmap::ShowString ( nX, nLineY, 0xffffffff, it->c_str () ) ;
		nLineY += 14 ;
	}
}

bool CDlgMonsterHeads::GetCallGuidePos(int* pX, int* pY)
{
	int nSize = m_setMonsterHead.size () ;
	int nFound = 0 ;
	int nIndex = 0 ;
	int i, j ;
	for ( i = m_nPage * 4, j = 0; i < nSize; i++, j++ )
	{
		if ( j > 3 )
			break ;
		CItem* pMonster = g_objHero.GetItem ( m_setMonsterHead[i] ) ;
		if ( pMonster && !g_objHero.HasPetItem ( pMonster->GetID () ) && pMonster->TestData270 ( 1 ) && g_objHero.GetLev () >= 10 )
		{
			CPet* pPet = g_objHero.GetPetByItemID ( pMonster->GetID () ) ;
			if ( pPet )
			{
				if ( !pPet->TestStatus ( USERSTATUS_GHOST ) )
				{
					nFound = 2 ;
					nIndex = j ;
					break ;
				}
			}
			else if ( pMonster->GetWarGhostExp () > 0 && nFound == 0 )
			{
				nFound = 1 ;
				nIndex = j ;
			}
		}
	}
	CRect rcBtn ;
	if ( nFound == 1 )
	{
		switch ( nIndex )
		{
		case 0:
			m_BtnCall1.GetWindowRect ( rcBtn ) ;
			break ;
		case 1:
			m_BtnCall2.GetWindowRect ( rcBtn ) ;
			break ;
		case 2:
			m_BtnCall3.GetWindowRect ( rcBtn ) ;
			break ;
		case 3:
			m_BtnCall4.GetWindowRect ( rcBtn ) ;
			break ;
		default:
			return false ;
		}
		*pX = ( rcBtn.left + rcBtn.right ) / 2 ;
		*pY = ( rcBtn.top + rcBtn.bottom ) / 2 ;
		return true ;
	}
	else if ( nFound == 2 )
	{
		switch ( nIndex )
		{
		case 0:
			m_BtnAttach1.GetWindowRect ( rcBtn ) ;
			break ;
		case 1:
			m_BtnAttach2.GetWindowRect ( rcBtn ) ;
			break ;
		case 2:
			m_BtnAttach3.GetWindowRect ( rcBtn ) ;
			break ;
		case 3:
			m_BtnAttach4.GetWindowRect ( rcBtn ) ;
			break ;
		default:
			return false ;
		}
		*pX = ( rcBtn.left + rcBtn.right ) / 2 ;
		*pY = rcBtn.bottom ;
		return true ;
	}
	return false ;
}

bool CDlgMonsterHeads::GetNextGuidePos(int* pX, int* pY)
{
	int nSize = m_setMonsterHead.size () ;
	int nFirst = -1 ;
	CRect rcBtn ;
	for ( int i = m_nPage * 4, j = 0; i < nSize && j <= 3; i++, j++ )
	{
		CItem* pMonster = g_objHero.GetItem ( m_setMonsterHead[i] ) ;
		if ( pMonster && !g_objHero.HasPetItem ( pMonster->GetID () ) && pMonster->TestData270 ( 1 ) && g_objHero.GetLev () >= 10 )
		{
			CPet* pPet = g_objHero.GetPetByItemID ( pMonster->GetID () ) ;
			if ( pPet )
			{
				if ( pPet->TestStatus ( USERSTATUS_GHOST ) )
					continue ;
				if ( nFirst >= 0 )
				{
					switch ( j )
					{
					case 0:
						m_BtnAttach1.GetWindowRect ( rcBtn ) ;
						break ;
					case 1:
						m_BtnAttach2.GetWindowRect ( rcBtn ) ;
						break ;
					case 2:
						m_BtnAttach3.GetWindowRect ( rcBtn ) ;
						break ;
					case 3:
						m_BtnAttach4.GetWindowRect ( rcBtn ) ;
						break ;
					default:
						return false ;
					}
					*pX = ( rcBtn.left + rcBtn.right ) / 2 ;
					*pY = rcBtn.bottom ;
					return true ;
				}
				nFirst = j ;
			}
			else if ( pMonster->GetWarGhostExp () > 0 )
			{
				if ( nFirst >= 0 )
				{
					switch ( j )
					{
					case 0:
						m_BtnCall1.GetWindowRect ( rcBtn ) ;
						break ;
					case 1:
						m_BtnCall2.GetWindowRect ( rcBtn ) ;
						break ;
					case 2:
						m_BtnCall3.GetWindowRect ( rcBtn ) ;
						break ;
					case 3:
						m_BtnCall4.GetWindowRect ( rcBtn ) ;
						break ;
					default:
						return false ;
					}
					*pX = ( rcBtn.left + rcBtn.right ) / 2 ;
					*pY = ( rcBtn.top + rcBtn.bottom ) / 2 ;
					return true ;
				}
				nFirst = j ;
			}
		}
	}
	return false ;
}

bool CDlgMonsterHeads::GetHeadPos(int* pX, int* pY, OBJID idMonster)
{
	int nSize = m_setMonsterHead.size () ;
	for ( int i = m_nPage * 4, j = 0; i < nSize && j <= 3; i++, j++ )
	{
		CItem* pMonster = g_objHero.GetItem ( m_setMonsterHead[i] ) ;
		if ( pMonster && pMonster->GetID () == idMonster )
		{
			CRect rcHead ;
			switch ( j )
			{
			case 0:
				m_ImgHead1.GetWindowRect ( rcHead ) ;
				break ;
			case 1:
				m_ImgHead2.GetWindowRect ( rcHead ) ;
				break ;
			case 2:
				m_ImgHead3.GetWindowRect ( rcHead ) ;
				break ;
			case 3:
				m_ImgHead4.GetWindowRect ( rcHead ) ;
				break ;
			}
			*pX = ( rcHead.left + rcHead.right ) / 2 ;
			*pY = rcHead.bottom + 5 ;
			return true ;
		}
	}
	return false ;
}

void CDlgMonsterHeads::UpdateTyroHelp()
{
	CDlgTyroHelp* pDlg = gpDlgShell->m_DlgMain.m_TyroHelpMgr.GetTyroHelp ( 0x2713 ) ;
	if ( pDlg != NULL && pDlg->m_bShow )
		pDlg->SetTyroHelp ( 0x2713, pDlg->m_dwData, 0, false ) ;
}
