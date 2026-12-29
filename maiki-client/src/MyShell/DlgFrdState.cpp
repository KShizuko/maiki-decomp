#include "stdafx.h"
#include "myshell.h"
#include "DlgFrdState.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	FST_ON_FRDSTATE_DEL	= 0x48 ;

BEGIN_MESSAGE_MAP(CDlgFrdState, CMyDialog)
	ON_BN_CLICKED(1200, OnFrdstateBtnClose)
	ON_BN_CLICKED(1205, OnFrdstateBtnDel)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

void CDlgFrdState::OnFrdstateBtnClose()
{
	CMyDialog::ShowWindow ( SW_HIDE ) ;
}

void CDlgFrdState::OnFrdstateBtnDel()
{
	CDlgFrdState::GetParent ()->PostMessage ( WM_MY_MESSAGE, FST_ON_FRDSTATE_DEL ) ;
}

void CDlgFrdState::OnBtnHelp()
{
}
