#if !defined(AFX_DLGCASTLEBUILDINGINFO_H__INCLUDED_)
#define AFX_DLGCASTLEBUILDINGINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MySlider.h"
#include "MyTreeList.h"
#include "RoleEffect.h"
#include "CastleObjSet.h"
#include <map>
#include <string>

typedef std::map<std::string, VECTOR_CASTLEOBJ>	MAP_CASTLEBUILDING;

class CDlgCastleBuildingInfo : public CMyDialog
{
public:
	void Show(int x, int y);
	void Refresh();
	void SelectObj(OBJID idObj);
	bool TestObj(OBJID idObj);
	void AddEffect(const char* pszEffect);
	CDlgCastleBuildingInfo(CWnd* pParent = NULL);

	enum { IDD = 628 };
	CMyButton	m_BtnUse;
	CMyStatic	m_StaEffectAdd;
	CMyImage	m_ImgLine;
	CMyStatic	m_StaRequire;
	CMySlider	m_SliList;
	CMyTreeList	m_LstBuilding;
	CMyStatic	m_StaLogsText;
	CMyStatic	m_StaLogs;
	CMyStatic	m_StaDetails;
	CMyStatic	m_StaStoneText;
	CMyStatic	m_StaStone;
	CMyStatic	m_StaOthersText;
	CMyStatic	m_StaOthers;
	CMyStatic	m_StaGoldText;
	CMyStatic	m_StaGold;
	CMyStatic	m_StaEmoneyText;
	CMyStatic	m_StaEmoney;
	CMyStatic	m_StaCastleLevText;
	CMyStatic	m_StaCastleLev;
	CMyStatic	m_StaTypeText;
	CMyStatic	m_StaType;
	CMyStatic	m_StaNextLevText;
	CMyStatic	m_StaNextLev;
	CMyStatic	m_StaNextEffectText;
	CMyStatic	m_StaNextEffect;
	CMyStatic	m_StaEffectText;
	CMyStatic	m_StaEffect;
	CMyStatic	m_StaLevText;
	CMyStatic	m_StaLev;
	CMyStatic	m_StaUpgradable;
	CMyStatic	m_StaName;
	CMyImage	m_ImgNext;
	CMyImage	m_ImgBuilding;
	CMyButton	m_BtnUpgrade;
	CMyButton	m_BtnGo;
	CMyButton	m_BtnEnter;
	MAP_CASTLEBUILDING	m_mapObj;
	CRoleEffect			m_objEffect;
	int					m_nSel;
	bool				m_bKeepSel;
	OBJID				m_idKeepObj;
	DWORD				m_dwColorName;
	DWORD				m_dwColorText;
	OBJID				m_idObj;
	OBJID				m_idNextType;
	OBJID				m_idType;
	DWORD				m_dwColorKind;
	DWORD				m_dwColorChild;
	DWORD				m_dwColorAmount;
	DWORD				m_dwColorLevel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ClearInfo();
	void ShowList();
	void SelectItem(CastleObj* pObj);
	void ClearMap();
	void BuildMap();
	void EnableMode(int nMode, bool bEnable);
	int FindLine(OBJID idObj);

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnEnter();
	afx_msg void OnBtnGo();
	afx_msg void OnBtnUpgrade();
	afx_msg void OnBtnUse();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleBuildingInfoProbe ;
};

#endif
