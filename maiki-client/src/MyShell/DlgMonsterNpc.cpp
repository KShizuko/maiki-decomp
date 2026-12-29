#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterNpc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NPC_ON_MONSTER_HATCH	= 0x98 ;
const int	NPC_ON_MONSTER_DEPOT	= 0x99 ;
const int	NPC_ON_MONSTER_IMP		= 0x9A ;
const int	NPC_ON_MONSTER_ALIVE	= 0x9B ;

BEGIN_MESSAGE_MAP(CDlgMonsterNpc, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1613, OnBtnAlive)
	ON_BN_CLICKED(1612, OnBtnImprove)
	ON_BN_CLICKED(1611, OnBtnOpendepot)
	ON_BN_CLICKED(1610, OnBtnOpenhatch)
END_MESSAGE_MAP()

void CDlgMonsterNpc::OnBtnClose()
{
	CDlgMonsterNpc::EnableWindow(false);
}

void CDlgMonsterNpc::OnBtnAlive()
{
	CDlgMonsterNpc::GetParent()->PostMessage(WM_MY_MESSAGE,NPC_ON_MONSTER_ALIVE,m_IdNpc);
	CDlgMonsterNpc::OnBtnClose();
}

void CDlgMonsterNpc::OnBtnImprove()
{
	CDlgMonsterNpc::GetParent()->PostMessage(WM_MY_MESSAGE,NPC_ON_MONSTER_IMP,m_IdNpc);
	CDlgMonsterNpc::OnBtnClose();
}

void CDlgMonsterNpc::OnBtnOpendepot()
{
	CDlgMonsterNpc::GetParent()->PostMessage(WM_MY_MESSAGE,NPC_ON_MONSTER_DEPOT,m_IdNpc);
	CDlgMonsterNpc::OnBtnClose();
}

void CDlgMonsterNpc::OnBtnOpenhatch()
{
	CDlgMonsterNpc::GetParent()->PostMessage(WM_MY_MESSAGE,NPC_ON_MONSTER_HATCH,m_IdNpc);
	CDlgMonsterNpc::OnBtnClose();
}
