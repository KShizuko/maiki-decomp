#include "stdafx.h"
#include "MyShell.h"
#include "DlgEidolonRequest.h"

#include "Hero.h"
#include "GameMsg.h"
#include "BaseFunc.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

const DWORD	ERQ_TEXT_COLOR	= 0xFFC69608 ;
const DWORD	ERQ_VALUE_COLOR	= 0xFF0000 ;
const int	ERQ_GOLD_PER_POINT	= 1000000 ;

CDlgEidolonRequest::CDlgEidolonRequest(CWnd* pParent )
	: CMyDialog(CDlgEidolonRequest::IDD, pParent)
{
	m_i64AutoPrice = 0 ;
	m_wType = 0 ;
	m_dwMinGold = 0 ;
	m_dwMinPoint = 0 ;
	m_nRbnRank = 0 ;
	m_nRate = 0 ;
	m_nPayMode = -1 ;
	m_nHoldButton = -1 ;
	m_btNumberTyped = 0 ;
}


void CDlgEidolonRequest::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3245, m_BtnMinus);
	DDX_Control(pDX, 1636, m_BtnPlus);
	DDX_Control(pDX, 1458, m_StaDays);
	DDX_Control(pDX, 1474, m_StaGold);
	DDX_Control(pDX, 1446, m_StaPoint);
	DDX_Control(pDX, 1440, m_ChkGold);
	DDX_Control(pDX, 1432, m_ChkPoint);
	DDX_Control(pDX, 1435, m_StaAttrib);
	DDX_Control(pDX, 1433, m_StaType);
	DDX_Control(pDX, 1117, m_ImgPoint);
	DDX_Control(pDX, 1116, m_ImgGold);
	DDX_Control(pDX, 2328, m_EdtValue);
	DDX_Control(pDX, 1495, m_EdtGold);
	DDX_Control(pDX, 2330, m_EdtPoint);
	DDX_Control(pDX, 1431, m_StaFee);
	DDX_Control(pDX, 1430, m_StaText);
	DDX_Control(pDX, 1427, m_StaTitle);
	DDX_Control(pDX, 1429, m_BtnCancel);
	DDX_Control(pDX, 1428, m_BtnOk);
	DDX_Control(pDX, 1426, m_BtnHelp);
	DDX_Control(pDX, 1425, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgEidolonRequest, CMyDialog)
	ON_BN_CLICKED(1425, OnBtnClose)
	ON_BN_CLICKED(1426, OnBtnHelp)
	ON_BN_CLICKED(1428, OnBtnOk)
	ON_EN_CHANGE(2330, OnChangeEdtPoint)
	ON_EN_CHANGE(1495, OnChangeEdtGold)
	ON_EN_SETFOCUS(2330, OnSetfocusEdtPoint)
	ON_EN_SETFOCUS(1495, OnSetfocusEdtGold)
	ON_BN_CLICKED(1429, OnBtnCancel)
	ON_WM_CHAR()
	ON_WM_TIMER()
	ON_BN_CLICKED(1432, OnChkPoint)
	ON_BN_CLICKED(1440, OnChkGold)
END_MESSAGE_MAP()

LRESULT CDlgEidolonRequest::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE && wParam)
		m_wType = 0;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgEidolonRequest::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CMyDialog::OnChar(nChar, nRepCnt, nFlags);
}

void CDlgEidolonRequest::OnBtnClose()
{
	EnableWindow(false);
}

void CDlgEidolonRequest::OnCancel()
{
	this->OnBtnClose();
}

void CDlgEidolonRequest::OnBtnCancel()
{
	this->OnCancel();
}

void CDlgEidolonRequest::OnBtnHelp()
{
}

BOOL CDlgEidolonRequest::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg(this);

	m_StaAttrib.Init(rect.left, rect.top);
	m_StaAttrib.SetFontColor(ERQ_VALUE_COLOR);
	m_StaType.Init(rect.left, rect.top);
	m_StaType.SetFontColor(ERQ_VALUE_COLOR);

	m_ImgPoint.Init(rect.left, rect.top, "gems", 2);
	m_ImgGold.Init(rect.left, rect.top, NULL, 9);

	m_EdtValue.Init(rect.left, rect.top);
	m_EdtValue.SetFontColor(ERQ_VALUE_COLOR);
	m_EdtGold.Init(rect.left, rect.top);
	m_EdtPoint.Init(rect.left, rect.top);
	m_EdtValue.SetLimitText(14);
	m_EdtValue.EnableWindow(TRUE);
	m_EdtGold.SetLimitText(14);
	m_EdtPoint.SetLimitText(14);

	m_StaFee.Init(rect.left, rect.top);
	m_StaFee.SetFontColor(ERQ_TEXT_COLOR);
	m_StaText.Init(rect.left, rect.top);
	m_StaText.SetFontColor(ERQ_VALUE_COLOR);
	m_StaText.SetWindowText("");
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129021));

	m_BtnCancel.Init(rect.left, rect.top, "eudwanCancel");
	m_BtnOk.Init(rect.left, rect.top, "eudwanConfirm");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");

	m_pSta[2] = &m_StaDays;
	m_pSta[0] = &m_StaPoint;
	m_pSta[1] = &m_StaGold;
	m_pChk[1] = &m_ChkGold;
	m_pChk[0] = &m_ChkPoint;
	m_pChk[0]->Init(rect.left, rect.top, "chooseg", 2);
	m_pChk[1]->Init(rect.left, rect.top, "chooseg", 2);
	m_pSta[0]->Init(rect.left, rect.top);
	m_pSta[0]->SetFontColor(ERQ_TEXT_COLOR);
	m_pSta[0]->SetStaticPosType(0);
	m_pSta[1]->Init(rect.left, rect.top);
	m_pSta[1]->SetFontColor(ERQ_TEXT_COLOR);
	m_pSta[1]->SetStaticPosType(0);
	m_pSta[2]->Init(rect.left, rect.top);
	m_pSta[2]->SetFontColor(ERQ_VALUE_COLOR);
	m_pSta[2]->SetStaticPosType(0);

	m_BtnPlus.Init(rect.left, rect.top, "Begb_PlusBtn");
	m_BtnMinus.Init(rect.left, rect.top, "Begb_ReduceBtn");

	m_strBg = "eudwantedxtBG";

	return TRUE;
}

DWORD CDlgEidolonRequest::FormatFee(int nType, char* pszPrice)
{
	if (strcmp(pszPrice, "") == 0)
		return 0;
	__int64 i64Price = _atoi64(pszPrice);
	DWORD dwPoint;
	__int64 i64Fee;
	if (nType == 1)
	{
		dwPoint = (DWORD)i64Price;
		i64Fee = (i64Price + 10) * 5 / 100;
		if (i64Fee <= 3)
			i64Fee = 3;
	}
	else
	{
		dwPoint = (DWORD)(i64Price / ERQ_GOLD_PER_POINT);
		i64Fee = (i64Price + 10) * 5 / 100;
		if (i64Fee <= 250000)
			i64Fee = 250000;
	}
	sprintf(pszPrice, "%u", i64Fee);
	InsertComma(pszPrice);
	return dwPoint;
}

BOOL CDlgEidolonRequest::Show()
{
	CMyDialog::Show();
	if (!m_bShow)
		return TRUE;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return FALSE ;
	ShowAni->Show(0, m_Pnt.x, m_Pnt.y);

	m_StaAttrib.Show(m_Pnt.x, m_Pnt.y);
	m_StaType.Show(m_Pnt.x, m_Pnt.y);
	m_ImgPoint.Show(m_Pnt.x, m_Pnt.y);
	m_ImgGold.Show(m_Pnt.x, m_Pnt.y);
	if (m_btNumberTyped)
	{
		this->CheckValue();
		m_btNumberTyped = 0;
	}
	m_EdtValue.Show(m_Pnt.x, m_Pnt.y);
	m_EdtGold.Show(m_Pnt.x, m_Pnt.y);
	m_EdtPoint.Show(m_Pnt.x, m_Pnt.y);
	m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
	m_BtnOk.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
	m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	m_pChk[0]->Show(m_Pnt.x, m_Pnt.y);
	m_pChk[1]->Show(m_Pnt.x, m_Pnt.y);
	m_pSta[0]->Show(m_Pnt.x, m_Pnt.y);
	m_pSta[1]->Show(m_Pnt.x, m_Pnt.y);
	m_pSta[2]->Show(m_Pnt.x, m_Pnt.y);
	m_StaText.Show(m_Pnt.x, m_Pnt.y);

	char szFee[128] = "";
	char szPrice[64] = "";
	DWORD dwPoint = 0;
	if (m_nPayMode != -1)
	{
		if (m_nPayMode >= 1)
		{
			m_pSta[1]->GetWindowText(szPrice, 64);
			dwPoint = this->FormatFee(0, szPrice);
		}
		else
		{
			m_pSta[0]->GetWindowText(szPrice, 64);
			dwPoint = this->FormatFee(1, szPrice);
		}
		sprintf(szFee, "%s", szPrice);
	}
	else
	{
		if (m_btPriceType == 1)
			m_EdtPoint.GetWindowText(szPrice, 64);
		else
			m_EdtGold.GetWindowText(szPrice, 64);
		if (strlen(szPrice) == 0)
			strcpy(szPrice, "0");
		if (szPrice[0] != '0' && strlen(szPrice) >= 1)
		{
			RemoveChar(szPrice, ',');
			dwPoint = this->FormatFee(m_btPriceType, szPrice);
		}
		sprintf(szFee, "%s", szPrice);
	}
	if (dwPoint != 0 && m_i64AutoPrice <= (__int64)dwPoint && this->IsAutoFinish())
	{
		char szDays[64] = "";
		sprintf(szDays, GameDataSetQuery()->GetStr(127250), this->GetDays(dwPoint));
		m_StaText.SetWindowText(szDays);
	}
	m_StaFee.SetWindowText(szFee);
	m_StaFee.Show(m_Pnt.x, m_Pnt.y);
	m_BtnPlus.Show(m_Pnt.x, m_Pnt.y);
	m_BtnMinus.Show(m_Pnt.x, m_Pnt.y);

	if (m_objEffect.TestEffect("BoothPrice1"))
	{
		CMyPos posWorld, posBg ;
		g_objGameMap.Screen2World ( m_ptEffect.x + m_Pnt.x, m_ptEffect.y + m_Pnt.y, posWorld.x, posWorld.y ) ;
		g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
		m_objEffect.Process () ;
		m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
	}

	if (m_nTipEdit == 0)
	{
		CPoint ptMouse;
		::GetCursorPos(&ptMouse);
		CRect rcEdit;
		m_EdtGold.GetWindowRect(rcEdit);
		rcEdit.bottom = rcEdit.top + 18;
		rcEdit.right = rcEdit.left + 100;
		if (::PtInRect(&rcEdit, ptMouse))
			this->ShowTip(rcEdit.right, rcEdit.bottom);
	}
	else if (m_nTipEdit == 1)
	{
		CPoint ptMouse;
		::GetCursorPos(&ptMouse);
		CRect rcEdit;
		m_EdtPoint.GetWindowRect(rcEdit);
		rcEdit.bottom = rcEdit.top + 18;
		rcEdit.right = rcEdit.left + 100;
		if (::PtInRect(&rcEdit, ptMouse))
			this->ShowTip(rcEdit.right, rcEdit.bottom);
	}
	return TRUE;
}

bool CDlgEidolonRequest::IsAutoFinish()
{
	if (m_idRbnType == 0)
		return FeatureHubQuery()->GetFlag04();
	GlobalVariableInfo* pVar = RoleDataQuery()->GetGlobalVariableByData(60, m_idRbnType);
	if (pVar == NULL)
		return FeatureHubQuery()->GetFlag04();
	BOOL bReached = FALSE;
	int nKind = 0;
	const EudPurchaseTypeInfo* pAttrib = RoleDataQueryEx()->GetEudPurchaseType(m_idAttribType, 1);
	if (pAttrib)
		nKind = *(const WORD*)pAttrib->szName;
	switch (nKind)
	{
	case 0:
		if ((DWORD)pVar->nData[3] <= (DWORD)m_nRate)
			bReached = TRUE;
		break;
	case 1:
		if (pAttrib->idType == 0x10 && (DWORD)pVar->nData[4] > 0)
		{
			bReached = (DWORD)m_nRate >= (DWORD)pVar->nData[4];
			break;
		}
		if ((DWORD)pVar->nData[2] <= (DWORD)m_nRate)
			bReached = TRUE;
		break;
	}
	if (m_idAttribType != 0x11 && !bReached && FeatureHubQuery()->GetFlag04())
		return true;
	return false;
}

void CDlgEidolonRequest::ShowTip(int x, int y)
{
	CPoint pt(x, y);
	::ScreenToClient(CDlgEidolonRequest::GetParent()->GetSafeHwnd(), &pt);
	char szTip[256] = "";
	strcpy(szTip, GameDataSetQuery()->GetStr(129028));
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if (pAni == NULL)
		return;
	CMyBitmap* pBmp = pAni->GetFrame(0);
	if (pBmp)
	{
		int nHeight = pBmp->GetHeight();
		int nWidth = pBmp->GetWidth();
		CRect rcSrc(0, 0, nWidth, nHeight);
		pAni->ShowEx(0, pt.x, pt.y - 4, &rcSrc, strlen(szTip) * 7 / 2 + 4, 36);
	}
	char szLine[128] = "";
	if (IsDBCSLeadByte(szTip, strlen(szTip) / 2))
	{
		strncpy(szLine, szTip, strlen(szTip) / 2);
		CMyBitmap::ShowString(pt.x + 2, pt.y - 2, 0xffffffff, szLine, GameDataSetQuery()->GetStr(5000), 14);
		CMyBitmap::ShowString(pt.x + 2, pt.y + 14, 0xffffffff, szTip + strlen(szTip) / 2, GameDataSetQuery()->GetStr(5000), 14);
	}
	else
	{
		strncpy(szLine, szTip, strlen(szTip) / 2 - 1);
		CMyBitmap::ShowString(pt.x + 2, pt.y - 2, 0xffffffff, szLine, GameDataSetQuery()->GetStr(5000), 14);
		CMyBitmap::ShowString(pt.x + 2, pt.y + 14, 0xffffffff, szTip + strlen(szTip) / 2 - 1, GameDataSetQuery()->GetStr(5000), 14);
	}
}

void CDlgEidolonRequest::SetImageType(DWORD dwType)
{
	m_dwImageType = dwType;
	if (dwType > 0)
		m_ImgGold.InsertImage(NULL, 0, dwType, 1, 0xFF);
}

void CDlgEidolonRequest::SetType(WORD wType)
{
	m_wType = wType;
}

void CDlgEidolonRequest::ResetInfo(int nIndex, const char* pszValue)
{
	if (!m_bCreated)
		return;
	m_StaAttrib.SetWindowText("");
	m_StaType.SetWindowText("");
	m_EdtValue.SetWindowText("");
	m_StaText.SetWindowText("");
	m_wAttrib = (WORD)nIndex;
	m_btPriceType = 1;
	m_ImgPoint.InsertImage("gems", 0, 0, 0, 0xFF);
	m_ImgGold.RemoveImage();
	m_nTipEdit = -1;
	m_EdtValue.SetLimitText(7);
	m_i64AutoPrice = 0;
	m_dwMinGold = 0;
	m_dwMinPoint = 0;
	m_nRbnRank = 0;
	m_nPayMode = -1;
	m_nRate = 0;
	m_idRbnType = 0;
	m_idAttribType = 0;
	this->ResetPayMode();
	m_pChk[0]->EnableWindow(TRUE);
	m_pChk[1]->EnableWindow(TRUE);
	m_pSta[0]->EnableWindow(TRUE);
	m_pSta[1]->EnableWindow(TRUE);
	m_pSta[2]->EnableWindow(TRUE);
	const EudPurchaseTypeInfo* pType = RoleDataQueryEx()->GetEudPurchaseTypeByIndex(m_wType, 0);
	if (pType)
	{
		m_StaType.SetWindowText(pType->szName + 2);
		m_dwMinGold = pType->dwData[1];
		m_dwMinPoint = pType->dwData[2];
		m_ImgGold.InsertImage(NULL, 0, pType->dwData[0], 1, 0xFF);
		m_idRbnType = pType->dwData[0];
	}
	const EudPurchaseTypeInfo* pAttrib = RoleDataQueryEx()->GetEudPurchaseTypeByIndex(nIndex, 1);
	m_bDecimal = 0;
	if (pAttrib)
	{
		m_idAttribType = pAttrib->idType;
		m_StaAttrib.SetWindowText(pAttrib->szName + 2);
		if (pAttrib->dwData[0] == 0)
			m_bDecimal = 1;
		const EudRbnTypeInfo* pRbn = RoleDataQueryEx()->GetEudRbnType(m_idRbnType, 0);
		if (pRbn)
		{
			m_nRbnRank = pRbn->dwData[16];
			double dValue = atof(pszValue);
			double dBase = (double)(__int64)pRbn->dwData[1 + nIndex];
			if (nIndex == 8)
				m_nRate = (int)(__int64)(dValue * 100.0f / dBase * 100.0f);
			else if (nIndex > 8)
				m_nRate = (int)(__int64)(dValue * 1000.0f / dBase * 100.0f);
			else
				m_nRate = (int)(__int64)(dValue / dBase * 100.0f);
			if (!this->IsAutoFinish())
			{
				m_pChk[0]->EnableWindow(FALSE);
				m_pChk[1]->EnableWindow(FALSE);
				m_pSta[0]->EnableWindow(FALSE);
				m_pSta[1]->EnableWindow(FALSE);
				m_pSta[2]->EnableWindow(FALSE);
			}
			m_i64AutoPrice = this->GetAutoPrice(pAttrib->idType);
			if (this->IsAutoFinish())
			{
				char szText[64] = "";
				sprintf(szText, "%u", m_i64AutoPrice);
				m_pSta[0]->SetWindowText(szText);
				sprintf(szText, "%I64d", m_i64AutoPrice * ERQ_GOLD_PER_POINT);
				m_pSta[1]->SetWindowText(szText);
				sprintf(szText, GameDataSetQuery()->GetStr(127250), this->GetDays((DWORD)m_i64AutoPrice));
				m_pSta[2]->SetWindowText(szText);
			}
			else
			{
				char szText[64] = "";
				sprintf(szText, "--");
				m_pSta[0]->SetWindowText(szText);
				sprintf(szText, "--");
				m_pSta[1]->SetWindowText(szText);
				sprintf(szText, GameDataSetQuery()->GetStr(127251));
				m_pSta[2]->SetWindowText(szText);
			}
		}
	}
	if (m_objEffect.TestEffect("BoothPrice1"))
		m_objEffect.Clear();
	m_bResetGold = 0;
	m_bResetPoint = 0;
	m_nSkipGold = 0;
	m_nSkipPoint = 0;
	m_btDropList = 0;
}

void CDlgEidolonRequest::OnBtnOk()
{
	char szText[64] = "";
	DWORD dwPriceType = 0;
	DWORD dwPrice;
	if (m_nPayMode != -1)
	{
		if (m_nPayMode >= 1)
			m_pSta[1]->GetWindowText(szText, 64);
		else
		{
			dwPriceType = 1;
			m_pSta[0]->GetWindowText(szText, 64);
		}
		dwPrice = atol(szText);
	}
	else
	{
		m_EdtGold.GetWindowText(szText, 64);
		RemoveChar(szText, ',');
		dwPrice = atol(szText);
		if (dwPrice == 0)
		{
			dwPriceType = 1;
			m_EdtPoint.GetWindowText(szText, 64);
			RemoveChar(szText, ',');
			dwPrice = atol(szText);
		}
	}
	if (dwPrice == 0)
	{
		this->OnBtnClose();
		return;
	}
	if (dwPriceType == 0)
	{
		DWORD dwFee = ((dwPrice > 250000 ? dwPrice : 250000) / 100) * 105;
		if (dwPrice < m_dwMinGold)
		{
			g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129113));
			::PostCmd(CMD_NORMAL + 86, 0);
			this->OnBtnClose();
			return;
		}
		if (dwFee > 4000000000u)
		{
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(129109), 4000000000u);
			g_objGameMsg.AddMsg(szMsg);
			this->OnBtnClose();
			return;
		}
		if (g_objHero.GetMoney() < dwFee)
		{
			g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129111));
			::PostCmd(CMD_NORMAL + 86, 0);
			this->OnBtnClose();
			return;
		}
	}
	else
	{
		DWORD dwFee = dwPrice > 3 ? dwPrice : 3;
		if (dwPrice < m_dwMinPoint)
		{
			g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129113));
			::PostCmd(CMD_NORMAL + 86, 0);
			this->OnBtnClose();
			return;
		}
		if (dwPrice > 45000)
		{
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(129108), 45000);
			g_objGameMsg.AddMsg(szMsg);
			this->OnBtnClose();
			return;
		}
		if (g_objHero.GetEmoney() < (dwFee / 100) * 105)
		{
			g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129112));
			::PostCmd(CMD_NORMAL + 86, 0);
			this->OnBtnClose();
			return;
		}
	}

	char szValue[64] = "";
	m_EdtValue.GetWindowText(szValue, 64);
	DWORD dwValue;
	if (m_bDecimal)
		dwValue = (DWORD)(__int64)(atof(szValue) * 1000.0);
	else
		dwValue = atol(szValue) * 1000;
	if (dwValue == 0)
	{
		this->OnBtnClose();
		return;
	}

	const EudPurchaseTypeInfo* pType = RoleDataQueryEx()->GetEudPurchaseTypeByIndex(m_wType, 0);
	if (pType == NULL)
		return;
	DWORD dwType = pType->idType;
	const EudPurchaseTypeInfo* pAttrib = RoleDataQueryEx()->GetEudPurchaseTypeByIndex(m_wAttrib, 1);
	if (pAttrib == NULL)
		return;
	g_objHero.SendDataArray60(1, dwType, dwPriceType, dwPrice, pAttrib->idType, dwValue);
	this->OnBtnClose();
}

void CDlgEidolonRequest::ResetPayMode()
{
	if (m_EdtGold.GetSafeHwnd())
		m_EdtGold.SetWindowText("");
	if (m_EdtPoint.GetSafeHwnd())
		m_EdtPoint.SetWindowText("");
	if (m_nPayMode == 1)
	{
		m_pChk[0]->SetCheckValue(0);
		m_pChk[1]->SetCheckValue(1);
	}
	else if (m_nPayMode == 0)
	{
		m_pChk[0]->SetCheckValue(1);
		m_pChk[1]->SetCheckValue(0);
	}
	else if (m_nPayMode == -1)
	{
		m_pChk[0]->SetCheckValue(0);
		m_pChk[1]->SetCheckValue(0);
	}
	if (m_nPayMode == -1)
		return;
	if (this->IsAutoFinish())
	{
		char szDays[64] = "";
		m_pSta[0]->GetWindowText(szDays, 64);
		sprintf(szDays, GameDataSetQuery()->GetStr(127250), this->GetDays(atol(szDays)));
		m_StaText.SetWindowText(szDays);
	}
	if (m_nPayMode < 1)
		m_ImgPoint.InsertImage("gems", 0, 0, 0, 0xFF);
	else
		m_ImgPoint.InsertImage("yellowboys", 0, 0, 0, 0xFF);
}

BOOL CDlgEidolonRequest::PreTranslateMessage(MSG* pMsg)
{
	if (m_bShow)
	{
		if (pMsg->message == WM_LBUTTONUP)
		{
			CPoint pt;
			::GetCursorPos(&pt);
			for (int i = 0; i < 2; i++)
			{
				CRect rect;
				::GetWindowRect(m_pChk[i]->m_hWnd, rect);
				if (::PtInRect(rect, pt))
				{
					m_pChk[i]->IsWindowEnabled();
					break;
				}
			}
			::KillTimer(m_hWnd, 1);
			m_nHoldButton = -1;
		}
		if (pMsg->message == WM_LBUTTONDOWN)
		{
			if (m_BtnPlus.IsMouseFocus())
			{
				m_nHoldButton = 1;
				this->StepValue();
				::SetTimer(m_hWnd, 1, 60, NULL);
			}
			else if (m_BtnMinus.IsMouseFocus())
			{
				m_nHoldButton = 2;
				this->StepValue();
				::SetTimer(m_hWnd, 1, 60, NULL);
			}
		}
		else if (pMsg->message == WM_CHAR)
		{
			if (CWnd::GetFocus()->GetSafeHwnd() == m_EdtValue.GetSafeHwnd() && !this->TestValueChar(pMsg->wParam))
				return TRUE;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgEidolonRequest::OnTimer(UINT nIDEvent)
{
	if (nIDEvent == 1)
		this->StepValue();
	CMyDialog::OnTimer(nIDEvent);
}

void CDlgEidolonRequest::OnChkPoint()
{
	m_pChk[1]->SetCheckValue(0);
	m_pChk[0]->SetCheckValue(1);
	m_nPayMode = 0;
	this->ResetPayMode();
}

void CDlgEidolonRequest::OnChkGold()
{
	m_pChk[1]->SetCheckValue(1);
	m_pChk[0]->SetCheckValue(0);
	m_nPayMode = 1;
	this->ResetPayMode();
}

void CDlgEidolonRequest::StepValue()
{
	if (m_nHoldButton == -1)
		return;
	bool bAdd = m_nHoldButton == 1;
	char szValue[256] = "";
	m_EdtValue.GetWindowText(szValue, 256);
	float fValue = (float)atof(szValue);
	const EudRbnTypeInfo* pRbn = RoleDataQueryEx()->GetEudRbnType(m_idRbnType, 0);
	if (pRbn == NULL)
		return;
	float fMax;
	float fStep;
	double dBase = (double)(__int64)pRbn->dwData[1 + m_wAttrib];
	if (m_wAttrib <= 7)
	{
		fMax = (float)dBase;
		fStep = 1.0f;
	}
	else if (m_wAttrib <= 8)
	{
		fMax = (float)(dBase * 0.01f);
		fStep = 0.01f;
	}
	else
	{
		fMax = (float)(dBase * 0.001f);
		fStep = 0.01f;
	}
	double dNew;
	if (bAdd)
	{
		dNew = (double)fStep + fValue;
		if (dNew >= fMax)
			dNew = fMax;
	}
	else
	{
		dNew = (double)fValue - fStep;
		if (!(dNew >= 0.0f))
			dNew = 0.0f;
	}
	if (m_wAttrib <= 7)
		sprintf(szValue, "%d", (int)(__int64)dNew);
	else if (m_wAttrib <= 8)
		sprintf(szValue, "%.3f", dNew);
	else
		sprintf(szValue, "%.3f", dNew);
	this->ResetInfo(m_wAttrib, szValue);
	m_EdtValue.SetWindowText(szValue);
	m_EdtValue.SetSel((int)strlen(szValue), (int)strlen(szValue));
}

void CDlgEidolonRequest::CheckValue()
{
	const EudRbnTypeInfo* pRbn = RoleDataQueryEx()->GetEudRbnType(m_idRbnType, 0);
	if (pRbn == NULL)
		return;
	char szValue[256] = "";
	m_EdtValue.GetWindowText(szValue, 256);
	float fValue = (float)atof(szValue);
	double dMax = (double)(__int64)pRbn->dwData[1 + m_wAttrib];
	if (m_wAttrib <= 7)
		;
	else if (m_wAttrib <= 8)
		dMax = dMax * 0.01f;
	else
		dMax = dMax * 0.001f;
	if (fValue >= dMax)
	{
		if (m_wAttrib <= 7)
			sprintf(szValue, "%d", (int)(__int64)dMax);
		else
		{
			sprintf(szValue, "%.3f", dMax);
			char* pszPoint = strchr(szValue, '.');
			if (pszPoint == NULL || strlen(pszPoint) < 3)
				return;
		}
	}
	this->ResetInfo(m_wAttrib, szValue);
	m_EdtValue.SetWindowText(szValue);
	m_EdtValue.SetSel((int)strlen(szValue), (int)strlen(szValue));
}

BOOL CDlgEidolonRequest::TestValueChar(UINT nChar)
{
	DWORD dwSel = (DWORD)::SendMessage(m_EdtValue.m_hWnd, EM_GETSEL, 0, 0);
	int nBegin = LOWORD(dwSel);
	int nEnd = HIWORD(dwSel);
	char szText[64];
	m_EdtValue.GetWindowText(szText, 64);
	if (!EidolonRequestTakesChar(nChar, szText, nBegin, nEnd, m_wAttrib <= 7))
		return FALSE;
	if (nChar != 8)
		m_btNumberTyped = 1;
	return TRUE;
}

void CDlgEidolonRequest::OnChangeEdtPoint()
{
	char szGold[64] = "";
	m_EdtGold.GetWindowText(szGold, 64);
	if ((m_EdtGold.GetWindowTextLength() > 1 || (m_EdtGold.GetWindowTextLength() == 1 && szGold[0] != '0')) && m_bResetGold)
	{
		m_bResetGold = 0;
		m_EdtGold.SetWindowText("0");
		if (m_objEffect.TestEffect("BoothPrice1"))
			m_objEffect.Clear();
		m_objEffect.Add("BoothPrice1", 0, 0, 0, true);
		CRect rect;
		m_EdtGold.GetWindowRect(rect);
		CPoint pt(rect.left, rect.top);
		::ScreenToClient(CDlgEidolonRequest::GetParent()->GetSafeHwnd(), &pt);
		m_ptEffect = pt;
		m_nTipEdit = 0;
	}

	char szText[64];
	m_EdtPoint.GetWindowText(szText, 64);
	if (m_EdtPoint.GetWindowTextLength() > 0)
	{
		if (szText[0] == '0' && strlen(szText) > 1)
		{
			m_EdtPoint.SetWindowText(szText + 1);
			return;
		}
		m_nSkipPoint++;
		if (m_nSkipPoint % 2 == 0)
			return;
		RemoveChar(szText, ',');
		if (_atoi64(szText) > 4000000000)
			szText[strlen(szText) - 1] = 0;
		InsertComma(szText);
		m_EdtPoint.SetWindowText(szText);
		m_EdtPoint.SetSel(m_EdtPoint.GetWindowTextLength(), m_EdtPoint.GetWindowTextLength());
	}
}

BYTE CDlgEidolonRequest::GetDropList()
{
	if (!m_bShow)
		return 0;
	return m_btDropList;
}

BOOL CDlgEidolonRequest::TestDropList()
{
	return 0;
}

void CDlgEidolonRequest::OnChangeEdtGold()
{
	char szPoint[64] = "";
	m_EdtPoint.GetWindowText(szPoint, 64);
	if ((m_EdtPoint.GetWindowTextLength() > 1 || (m_EdtPoint.GetWindowTextLength() == 1 && szPoint[0] != '0')) && m_bResetPoint)
	{
		m_bResetPoint = 0;
		m_EdtPoint.SetWindowText("0");
		if (m_objEffect.TestEffect("BoothPrice1"))
			m_objEffect.Clear();
		m_objEffect.Add("BoothPrice1", 0, 0, 0, true);
		CRect rect;
		m_EdtPoint.GetWindowRect(rect);
		CPoint pt(rect.left, rect.top);
		::ScreenToClient(CDlgEidolonRequest::GetParent()->GetSafeHwnd(), &pt);
		m_ptEffect = pt;
		m_nTipEdit = 1;
	}

	char szText[64];
	m_EdtGold.GetWindowText(szText, 64);
	if (m_EdtGold.GetWindowTextLength() > 0)
	{
		if (szText[0] == '0' && strlen(szText) > 1)
		{
			m_EdtGold.SetWindowText(szText + 1);
			return;
		}
		m_nSkipGold++;
		if (m_nSkipGold % 2 == 0)
			return;
		RemoveChar(szText, ',');
		if (_atoi64(szText) > 4000000000)
			szText[strlen(szText) - 1] = 0;
		InsertComma(szText);
		m_EdtGold.SetWindowText(szText);
		m_EdtGold.SetSel(m_EdtGold.GetWindowTextLength(), m_EdtGold.GetWindowTextLength());
	}
}

void CDlgEidolonRequest::OnSetfocusEdtPoint()
{
	m_nPayMode = -1;
	this->ResetPayMode();
	m_bResetGold = 1;
	m_btPriceType = 1;
	m_ImgPoint.InsertImage("gems", 0, 0, 0, 0xFF);
	m_nSkipGold = 0;
	m_StaText.SetWindowText(GameDataSetQuery()->GetStr(127251));
}

void CDlgEidolonRequest::OnSetfocusEdtGold()
{
	m_nPayMode = -1;
	this->ResetPayMode();
	m_nSkipPoint = 0;
	m_btPriceType = 0;
	m_ImgPoint.InsertImage("yellowboys", 0, 0, 0, 0xFF);
	m_bResetPoint = 1;
	m_StaText.SetWindowText(GameDataSetQuery()->GetStr(127251));
}

void CDlgEidolonRequest::AfterCreate()
{
	m_EdtValue.SetFont(g_pGameFont);
	m_EdtGold.SetFont(g_pGameFont);
	m_EdtPoint.SetFont(g_pGameFont);
}

BOOL CDlgEidolonRequest::IsCaptureKey()
{
	if (m_bShow)
	{
		if (CWnd::GetFocus() == &m_EdtValue || CWnd::GetFocus() == &m_EdtGold || CWnd::GetFocus() == &m_EdtPoint)
			return true;
	}
	return false;
}

DWORD CDlgEidolonRequest::GetAutoPrice(DWORD idType)
{
	int nBase = EidolonRequestBase(m_nRate);
	int nFactor;
	if (m_nRbnRank >= 4)
		nFactor = 200;
	else if (m_nRbnRank >= 3)
		nFactor = 180;
	else if (m_nRbnRank >= 2)
		nFactor = 150;
	else
		nFactor = m_nRbnRank < 1 ? 100 : 120;
	DWORD dwPrice = (DWORD)(nFactor * nBase) / 100;
	const AutoFinishTypeInfo* pInfo = RoleDataQueryEx()->GetAutoFinishTypeEx(m_idRbnType, idType);
	if (pInfo == NULL)
		pInfo = RoleDataQueryEx()->GetAutoFinishType(m_nRbnRank, idType);
	if (pInfo == NULL)
		return dwPrice;
	return (DWORD)(pInfo->nData[2] * dwPrice) / 100;
}

int CDlgEidolonRequest::GetDays(DWORD )
{
	int nHours;
	if (m_nRate >= 100)
		nHours = 336;
	else if (m_nRate >= 80)
		nHours = 240;
	else if (m_nRate >= 70)
		nHours = 192;
	else
		nHours = m_nRate < 60 ? 72 : 120;
	return nHours / 24 + (nHours % 24 != 0 ? 1 : 0);
}
