#if !defined(AFX_DLGCASTLEDECORATION_H__INCLUDED_)
#define AFX_DLGCASTLEDECORATION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include "MyImage.h"
#include "MySlider.h"
#include "MyTreeList.h"
#include "3DSimpleRole.h"
#include "CastleUnitSet.h"
#include <map>
#include <string>

const int	CASTLEDECORATION_ITEMS	= 6 ;
const int	CASTLEDECORATION_MODES	= 2 ;

typedef std::map<std::string, VECTOR_CASTLEUNIT>	MAP_CASTLEDECORATION;

class CDlgCastleDecoration : public CMyDialog
{
public:
	void Show(int x, int y);
	void Refresh();
	OBJID GetFocusType();
	void SelectUnit(OBJID idUnit);
	CDlgCastleDecoration(CWnd* pParent = NULL);

	enum { IDD = 629 };
	CMyStatic	m_StaPage;
	CMyStatic	m_StaNameBg;
	CMyButton	m_BtnRotate;
	CMySlider	m_SliList;
	CMyButton	m_BtnPrev;
	CMyStatic	m_StaTypeText;
	CMyStatic	m_StaType;
	CMyStatic	m_StaPosText;
	CMyStatic	m_StaPos;
	CMyStatic	m_StaName;
	CMyStatic	m_StaAreaText;
	CMyStatic	m_StaArea;
	CMyTreeList	m_LstUnit;
	CMyImage	m_ImgView;
	CMyButton	m_BtnMove;
	CMyButton	m_BtnGo;
	CMyButton	m_BtnRemove;
	CMyButton	m_BtnNext;
	CMyStatic	m_StaLine;
	CMyImage	m_ImgItem6;
	CMyImage	m_ImgItem5;
	CMyImage	m_ImgItem4;
	CMyImage	m_ImgItem3;
	CMyImage	m_ImgItem2;
	CMyImage	m_ImgItem1;
	CMyCheck	m_ChkRemove;
	CMyCheck	m_ChkBuy;
	CMyButton	m_BtnGoldBuy6;
	CMyButton	m_BtnGoldBuy5;
	CMyButton	m_BtnGoldBuy4;
	CMyButton	m_BtnGoldBuy3;
	CMyButton	m_BtnGoldBuy2;
	CMyButton	m_BtnGoldBuy1;
	CMyButton	m_BtnStoneBuy6;
	CMyButton	m_BtnStoneBuy5;
	CMyButton	m_BtnStoneBuy4;
	CMyButton	m_BtnStoneBuy3;
	CMyButton	m_BtnStoneBuy2;
	CMyButton	m_BtnStoneBuy1;
	CMyStatic	m_StaMaxText;
	CMyStatic	m_StaMax;
	CMyStatic	m_StaKindText;
	CMyStatic	m_StaKind;
	CMyStatic	m_StaTotalText;
	CMyStatic	m_StaTotal;
	CMyStatic	m_StaTypesText;
	CMyStatic	m_StaTypes;
	CMyStatic	m_StaPlacedText;
	CMyStatic	m_StaPlaced;
	int					m_nMode;
	CMyImage*			m_pImgItem[CASTLEDECORATION_ITEMS];
	CMyButton*			m_pBtnStoneBuy[CASTLEDECORATION_ITEMS];
	CMyButton*			m_pBtnGoldBuy[CASTLEDECORATION_ITEMS];
	CMyCheck*			m_pChkMode[CASTLEDECORATION_MODES];
	MAP_CASTLEDECORATION	m_mapUnit;
	int					m_nSel;
	int					m_nPage;
	DWORD				m_dwColorTotal;
	DWORD				m_dwColorText;
	OBJID				m_idViewType;
	bool				m_bViewRole;
	int					m_nViewLook;
	OBJID				m_idUnit;
	bool				m_bKeepSel;
	C3DSimpleRole		m_objRole;
	DWORD				m_dwColorItem;
	DWORD				m_dwColorChild;
	DWORD				m_dwColorAmount;
	DWORD				m_dwColorUnused;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ClearInfo();
	int GetTypeAmount();
	void SelectItem(CastleUnit* pUnit);
	void SetMode(int nMode);
	void ClearMap();
	void BuildMap();
	void EnableMode(int nMode, bool bEnable);
	void ShowRemoveList();
	void ShowBuyPage();
	int FindLine(OBJID idUnit);

	virtual BOOL OnInitDialog();
	afx_msg void OnChkBuy();
	afx_msg void OnChkRemove();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnGo();
	afx_msg void OnBtnMove();
	afx_msg void OnBtnRemove();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnRotate();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleDecorationProbe ;
};

#endif
