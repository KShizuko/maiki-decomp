#if !defined(AFX_MYSHELLDLG_H__61E22FCF_BADA_42B3_A353_20C540D23727__INCLUDED_)
#define AFX_MYSHELLDLG_H__61E22FCF_BADA_42B3_A353_20C540D23727__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"
#include "Ani.h"
#include "TestStatic.h"
#include "3DSimpleRole.h"
#include "RoleEffect.h"
#include <vector>
#include <string>
#include "NewsManager.h"
#include "MapItemManager.h"
#include "DlgLogin.h"
#include "DlgRoleCreate.h"
#include "DlgMain.h"
#include "DlgConfirm.h"
#include "DlgTask.h"
#include "DlgTitleBar.h"
#include "MySlider.h"
#include "DlgHelp.h"
#include "DlgMindCompete.h"
#include "DlgLog.h"
#include "DlgLogo.h"
#include "DlgDelay.h"
#include "DlgDecide.h"
#include "DlgCost.h"
#include "DlgCultivate.h"
#include "DlgConverge.h"
#include "DlgCourtship.h"
#include "DlgEudemonName.h"
#include "DlgBoothAdvertise.h"
#include "DlgCastleMapEnter.h"
#include "DlgCastleMapBuy.h"
#include "DlgRetrieveNotice.h"
#include "DlgDifferentPlace.h"
#include "DlgTotemCue.h"
#include "DlgFamilyWarPrompt.h"
#include "DlgShopAmount.h"
#include "DlgTotemPotency.h"
#include "DlgCodeEnter.h"
#include "DlgPwdCardActivate.h"
#include "DlgExitConfirm.h"
#include "DlgGmAppeal.h"
#include "DlgRoleResume.h"
#include "DlgRoleResumeErr.h"

class CPlayer ;
class CPet ;
class CMyShellDlg : public CDialog
{
public:
	void RealExit();
	void AttackMagic ( int nHotKey, BOOL bFlag ) ;
	void OnMonsterChoose ( int nIndex ) ;
	void AttackMagicXp () ;
	BOOL CloseCurDlg ( int nFlag, int nPost ) ;
	void SetQUseInfo ( int nPos, int nCell ) ;
	void SetDecideInfo ( int nType, const char* pszText, DWORD dwData, int nFlag ) ;
	void ShowMonsterMsg ( CItem* pItem, int x, int y ) ;
	void UseItemTo ( CPlayer* pTarget ) ;
	void UseItemToEudemon ( CItem* pItem, CPet* pPet ) ;
	BOOL ProcessHotkey ( int nKey );
	void MoveDlg();
	void SetQUseItemNum();
	void SetScreenMode( BYTE btType, BOOL bBegin = true );
	void OnIconQUse ( LPARAM lParam );
	int ShowMessage ( CItem* pItem, int nItemNum = 0, BOOL bShowDur = true, bool bAtStaticPnt = false, int nPosX = -1, int nPosY = -1 ) ;
	int ShowItemInfo ( CItem* pItem, int x, int y, int& nMaxLen, BOOL bCanShow = TRUE ) ;
	int ShowMaskInfo ( const char* pszText, int x, int y, int& nMaxLen, BOOL bCanShow, DWORD dwColor ) ;
	void ShowUseItemEffect () ;
	void ProcessMouseHold () ;
	void ShowAniCursor ( char* szCursorAni ) ;
	void SetCursorAni ( const char* szAni ) ;
	void SetMouseMove ( int nPosX, int nPosY ) ;
	void PlaySoundEvent ( int nEvent ) ;
	BOOL SetGameCursor () ;
	void ShowTalentMsg ( OBJID idItem, DWORD idTalent ) ;
	void PlayItemSound ( int nEvent, OBJID id, bool bType ) ;
	void PlayItemTypeSound ( int nEvent, OBJID idType ) ;
	void OpenInsHelpDlg () ;
	void OpenMipmap () ;
	void OpenBigmap () ;
	void ShowHelpDlg( LPARAM lParam );
	void OnIconBuy(LPARAM lParam );
	void OnIconUse ( LPARAM lParam );
	void UseHeroItem ( CItem* pItem ) ;
	void ConfirmBuyItemType ( OBJID idType, int nKind ) ;
	void OnIconUseGem ( OBJID IdGem ) ;
	void SetUseItemEffect ( int x, int y, OBJID id ) ;
	static void UseTeleportItem ( CItem* pItem ) ;
	static BOOL IsTeleportItem ( CItem* pItem ) ;
	void PickMapItem ( MapItemInfo* pMapItem, int nPosx, int nPosy);
	void DropMapItem( int nPosx, int nPosy, int nPackageType = 0 );
	void OnExit ( UINT uType = 0 );
	void OnMpcGoodsClose();
	void OnIconTrade( LPARAM lParam );
	void OnIconDrop( LPARAM lParam );
	void ShowPickUpIcon();
	void OnIconPickUp( LPARAM lParam );
	void ShowMsgDlg ();
	void CreateRole( BYTE btRoleType ) ;
	void StartGame();
	void FlashInsHelp();
	void SetCmd ( UINT uCmd ) ;
	void Process () ;
	void ProcessLoginAnswer () ;
	void ProcessDayNight () ;
	void NextDayNightMode () ;
	void ShowSeizedMoney ( struct FEATUREHUB_SEIZED* pInfo, int nPosX, int nPosY ) ;
	void ShowTextTip ( const char* pszText ) ;
	void ShowItem6288Faces () ;
	void ShowQueryTips () ;
	int GetDayBonus ( int nDay ) ;
	void OnMyMessageEx ( WPARAM wParam, LPARAM lParam ) ;
	void WindowProcEx ( WPARAM wParam, LPARAM lParam ) ;
	void ReturnToLogin () ;
	void ToggleMonsterHeads () ;
	void ShowDlg607 () ;
	void HideDlg607 () ;
	void ToggleCastleButtons () ;
	bool IsCastleButtonsEnabled () ;
	void ShowScreenShotEffect () ;
	void ShowCorpsWarWidgets () ;
	int GetPetScoreSum ( bool bGlobal, CItem* pItem ) ;
	void ShowCardNumber ( int nPosX, int nPosY, int nNumber ) ;
	void OpenNewsLink ( const char* pszLink ) ;
	void ResetMusic ( BOOL bActive ) ;

	BYTE		m_btData60 ;
	CDlgLogin	m_DlgLogin ;
	CDlgRoleCreate m_DlgRoleCreate ;
	CDlgMain	m_DlgMain ;
	CDlgConfirm	m_DlgConfirm ;
	CDlgTask	m_DlgTask ;
	CDlgTitleBar m_DlgTitleBar ;
	CDlgHelp*	m_pDlgHelp ;
	CDlgMindCompete* m_pDlgMindCompete ;
	CDlgLog		m_DlgLog ;
	CDlgDelay	m_DlgDelay ;
	CDlgDecide	m_DlgDecide ;
	CDlgTotemPotency m_DlgTotemPotency ;
	CDlgCost	m_DlgCost ;
	CDlgTotemCue m_DlgTotemCue ;
	CDlgCultivate m_DlgCultivate ;
	CDlgConverge m_DlgConverge ;
	CDlgOccupyNotice m_DlgOccupyNotice ;
	CDlgCastleMapEnter m_DlgCastleMapEnter ;
	CDlgDifferentPlace m_DlgDifferentPlace ;
	CDlgGmAppeal m_DlgGmAppeal ;
	CDlgCastleMapBuy m_DlgCastleMapBuy ;
	CDlgCourtship m_DlgCourtship ;
	CDlgShopAmount m_DlgShopAmount ;
	CDlgFamilyWarPrompt m_DlgFamilyWarPrompt ;
	CDlgPwdCardActivate m_DlgPwdCardActivate ;
	CDlgCodeEnter m_DlgCodeEnter ;
	CDlgExitConfirm m_DlgExitConfirm ;
	CDlgBoothAdvertise m_DlgBoothAdvertise ;
	CDlgEudemonName m_DlgEudemonName ;
	CDlgRoleResume m_DlgRoleResume ;
	CDlgRoleResumeErr m_DlgRoleResumeErr ;
	BOOL		m_bLogin ;
	BOOL		m_bWait ;
	BOOL		m_bRoleCreate ;
	BOOL		m_bMsgDlg ;
	CPoint		m_MsgDlgPnt ;
	CPoint		m_StaticPoint[32] ;
	DWORD		m_dwData17BA38 ;
	DWORD		m_dwData17BA3C ;
	UINT		m_uMsgDlgType ;
	DWORD		m_dwMsgDlgOwner ;
	BYTE		m_btStaticID ;
	BOOL		m_bIconFix ;
	DWORD		m_dwData395E24 ;
	CRect		m_InitDlgRect ;
	BOOL		m_bDlgMove ;
	CPoint		m_MsgDlgOwnerPnt ;
	int			m_nScreenMode ;
	DEVMODE		m_OldDeviceMode ;
	CPoint		m_IconMousePnt ;
	CPoint		m_IconShowPnt ;
	OBJID		m_IconTypeID ;
	OBJID		m_IconRealID ;
	DWORD		m_IconIndex ;
	UINT		m_PickUpDlgID ;
	BYTE		m_btIconType ;
	OBJID		m_MagicID ;
	OBJID		m_DisMagicID ;
	OBJID		m_XpID ;
	UINT		m_uCurSkill ;
	char		m_strOwnerIni[128] ;
	static int	m_nHotkeyValue [32] ;
	DWORD		m_dwScale ;
	BOOL		m_bAutoMagicAtk ;
	OBJID		m_AutoMagicID ;
	OBJID		m_AutoTargetID ;
	int			m_nFacWordValue ;
	int			m_nImptIndex ;
	int			m_nDropIndex ;
	CPoint		m_DropPnt ;
	DWORD		m_dwData17BBE0 ;
	DWORD		m_dwData17BBE4 ;
	DWORD		m_dwData17BBE8 ;
	BOOL		m_bData17BBEC ;
	BOOL		m_bExpShow ;
	BOOL		m_bExit ;
	BOOL		m_bLbuttonDown ;
	BOOL		m_bLbuttonHold ;
	BOOL		m_bRbuttonDown ;
	BOOL		m_bRbuttonHold ;
	DWORD		m_dwLastBtnDTime ;
	BOOL		m_bInitSuc ;
	BOOL		m_bSysMsg ;
	BOOL		m_bHeadClosed ;
	DWORD		m_dwData17BC18 ;
	DWORD		m_dwData17BC1C ;
	C3DSimpleRole m_objSimpleRole ;
	DWORD		m_dwData39607C ;
	DWORD		m_dwData396080 ;
	DWORD		m_dwData17BCA8 ;
	DWORD		m_dwData17BCAC ;

	CMyShellDlg(CWnd* pParent = NULL);

	DWORD m_dwGameLoop;

	enum {CMD_NORMAL=0, CMD_MARRIAGE, CMD_DIVORCE,
			CMD_ATK, CMD_FRDMAKE, CMD_FRDBREAK,
				CMD_TEMJOIN, CMD_TEMINVITE,
					CMD_FACJOIN, CMD_FACINVITE,
						CMD_TALK,
							CMD_FREEZE, CMD_UNFREEZE, CMD_SELFUNFREEZE,
								CMD_TRADE, CMD_LAY, CMD_MPCCOURT, CMD_DELNPC,
									CMD_NPCEQUIP,
										CMD_TEACHERREQ,CMD_STUDENTREQ,
											CMD_USEITEMTO,
												CMD_ADDALLY,
													CMD_FLOWER, CMD_COMBAT,
														CMD_DATA25, CMD_DATA26, CMD_DATA27, CMD_DATA28, CMD_DATA29,
															CMD_DATA30, CMD_DATA31, CMD_DATA32, CMD_DATA33, CMD_DATA34, CMD_DATA35};
	UINT m_uCmd;

	HCURSOR		m_hCursorPoint ;
	HCURSOR		m_hCursorPointDown ;
	std::string	m_strData39609C ;
	std::string	m_strData3960AC ;
	std::string	m_strData3960BC ;
	std::string	m_strData3960CC ;
	std::string	m_strData3960DC ;
	std::string	m_strData3960EC ;
	std::string	m_strData3960FC ;
	std::string	m_strData39610C ;
	std::string	m_strData39611C ;
	std::string	m_strData39612C ;
	std::string	m_strData39613C ;
	std::string	m_strData39614C ;
	std::string	m_strData39615C ;
	std::string	m_strData39616C ;
	std::string	m_strData39617C ;
	std::string	m_strData39618C ;
	std::string	m_strData39619C ;
	std::string	m_strData3961AC ;
	std::string	m_strData3961BC ;
	std::string	m_strData3961CC ;
	std::string	m_strData3961DC ;
	std::string	m_strData3961EC ;
	int			m_nData17BD04 ;
	int			m_nData17BD08 ;
	DWORD		m_dwData396204 ;
	DWORD		m_dwData396208 ;
	DWORD		m_dwData39620C ;
	DWORD		m_dwData396210 ;
	DWORD		m_dwData396214 ;
	DWORD		m_dwData396218 ;
	CMyButton	m_BtnData39621C ;
	CMyButton	m_BtnData3964C0 ;
	CMyButton	m_BtnData396764 ;
	CMyButton	m_BtnData396A08 ;
	CMyButton	m_BtnData396CAC ;
	CMyButton	m_BtnData396F50 ;
	CMyButton	m_BtnData3971F4 ;
	CMyButton	m_BtnData397498 ;
	CMyButton	m_BtnData39773C ;
	CMyImage	m_ImgData3979E0 ;
	CMyImage	m_ImgData397B7C ;
	CMyStatic	m_StcData397D18 ;
	CMyStatic	m_StcData397E68 ;
	CMyButton	m_BtnData397FB8 ;
	CMyProgress	m_PrgData39825C ;
	CMyProgress	m_PrgData398328 ;
	CMyButton	m_BtnData3983F4 ;
	CMyButton	m_BtnData398698 ;
	CMyButton	m_BtnData39893C ;
	CMyButton	m_BtnData398BE0 ;
	CMyButton	m_BtnData398E84 ;
	CMyButton	m_BtnData399128 ;
	CMyImage	m_ImgData3993CC ;
	CMyButton	m_BtnData399568 ;
	CMyButton	m_BtnCapitulate ;
	CMyButton	m_BtnDropGoods ;
	CMyButton	m_BtnMainCombat ;
private:
	enum { IDD = IDD_MYSHELL_DIALOG };
	CTestStatic	m_stcBg;
public:
	DWORD m_dwData39A038 ;
	DWORD m_dwDayOffset ;
	DWORD m_dwData3C4324 ;
	BYTE m_btDayNotice[3] ;
	__int64 m_i64DayTime ;
	BYTE m_btDayColor ;
	DWORD m_dwDayColor ;
	int  m_nDayMode ;
	int  m_MusicVolume;
	int  m_SoundVolume;
	BOOL m_bPopWindows;
	struct SHELL_EFFECT_INFO
	{
		DWORD		dwData[8] ;
		CRoleEffect	objEffect ;
	} ;
	std::vector<SHELL_EFFECT_INFO*>	m_setData17C574 ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
protected:
	bool	m_bProgressHold;
	INT		m_dwProgressNumber;
	INT		m_HoldX;
	INT		m_HoldY;
	bool	m_bInJustNow;
	DWORD	m_dwInTime;
	DWORD				m_dwData39A070 ;
	BOOL				m_bUseItem;
	CRoleEffect			m_EffectExItem ;
	CMyPos				m_EffectExItemPos;
	CRoleEffect			m_EffectEx17C5B4 ;
	DWORD				m_dwData39A0A8 ;
	CNewsManager		m_objNewsManager ;
	char m_szCursorAni[64];
	HICON m_hIcon;
public:
	CFont*		m_pGameFont ;

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg LRESULT OnMyMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnBtnDropGoods();
	afx_msg void OnBtnMainCombat();
	afx_msg void OnBtnCapitulate();
	afx_msg void OnBtnVipSign();
	afx_msg void OnImgFaceColor();
	afx_msg void OnBtnMindCompete();
	afx_msg void OnBtnAlcCb();
	afx_msg void OnBtnAlcZoom();
	afx_msg void OnBtnAlcLkcb();
	afx_msg void OnBtnDragon();
	afx_msg void OnBtnCorpsWar();
	afx_msg void OnBtnHailFellow();
	afx_msg void OnBtnTodoList();
	afx_msg void OnBtnEquipLost();
	afx_msg void OnBtnAntiquityMagic();
	afx_msg void OnBtnPathDisplay();
	afx_msg void OnBtnData4AC();
	afx_msg void OnBtnAntiquityMagic2();
	DECLARE_MESSAGE_MAP()

	friend struct MyShellDlgProbe ;
	friend class CDlgMain ;
	friend class CDlgNewsList ;
	friend class CDlgNewsChannel ;
};

extern CFont*	g_pGameFont ;

const int	DAY_CHANGE_TIME	= 90000 ;

inline DWORD MixDayColor ( DWORD dwFrom, DWORD dwTo, __int64 i64Time )
{
	double fTo = ( double )i64Time * ( 1.0f / 90000.0f ) ;
	double fFrom = 1.0f - fTo ;
	BYTE btRed = ( BYTE )( int )( ( ( dwFrom >> 16 ) & 0xFF ) * fFrom + ( ( dwTo >> 16 ) & 0xFF ) * fTo ) ;
	BYTE btAlpha = ( BYTE )( int )( ( fFrom + fTo ) * 255.0f ) ;
	BYTE btGreen = ( BYTE )( int )( ( ( dwFrom >> 8 ) & 0xFF ) * fFrom + ( ( dwTo >> 8 ) & 0xFF ) * fTo ) ;
	BYTE btBlue = ( BYTE )( int )( ( dwFrom & 0xFF ) * fFrom + ( dwTo & 0xFF ) * fTo ) ;
	return ( ( DWORD )btAlpha << 24 ) | ( ( DWORD )btRed << 16 ) | ( ( DWORD )btGreen << 8 ) | btBlue ;
}

inline DWORD GetDayColor ( __int64 i64Now, __int64 i64SunRise, __int64 i64SunSet, DWORD dwNight, DWORD dwDawn, DWORD dwDay, DWORD dwNightFall, BOOL& bRest )
{
	bRest = FALSE ;
	if ( i64Now < i64SunRise || i64Now >= i64SunSet + 2 * DAY_CHANGE_TIME )
	{
		bRest = TRUE ;
		return 0xFF000000 | dwNight ;
	}
	if ( i64Now >= i64SunRise + 2 * DAY_CHANGE_TIME && i64Now < i64SunSet )
	{
		bRest = TRUE ;
		return 0xFF000000 | dwDay ;
	}
	if ( i64Now < i64SunRise + DAY_CHANGE_TIME )
		return MixDayColor ( dwNight, dwDawn, i64Now - i64SunRise ) ;
	if ( i64Now >= i64SunRise + DAY_CHANGE_TIME && i64Now < i64SunRise + 2 * DAY_CHANGE_TIME )
		return MixDayColor ( dwDawn, dwDay, i64Now - i64SunRise - DAY_CHANGE_TIME ) ;
	if ( i64Now >= i64SunSet && i64Now < i64SunSet + DAY_CHANGE_TIME )
		return MixDayColor ( dwDay, dwNightFall, i64Now - i64SunSet ) ;
	return MixDayColor ( dwNightFall, dwNight, i64Now - i64SunSet - DAY_CHANGE_TIME ) ;
}

inline int SeizedLineTexts ( int nList, DWORD dwDays, DWORD dwLost, DWORD dwTaken, BOOL bMask, int* pnText, DWORD* pdwColor )
{
	if ( nList == 2 || nList == 4 )
	{
		if ( dwDays <= 7 )
		{
			pnText[0] = 190038 ; pdwColor[0] = 0xff0000 ;
			pnText[1] = 190036 ; pdwColor[1] = 0xffffff ;
			pnText[2] = 190039 ; pdwColor[2] = 0xffff00 ;
			return 3 ;
		}
		if ( dwLost == 0 )
		{
			pnText[0] = 190033 ; pdwColor[0] = 0xff0000 ;
			pnText[1] = 190040 ; pdwColor[1] = 0xffff00 ;
			return 2 ;
		}
		if ( dwTaken == 0 )
		{
			pnText[0] = 190033 ; pdwColor[0] = 0xff0000 ;
			pnText[1] = 190034 ; pdwColor[1] = 0xffff00 ;
			pnText[2] = 190041 ; pdwColor[2] = 0xffff00 ;
			return 3 ;
		}
	}
	else if ( nList == 1 || nList == 3 )
	{
		if ( dwDays <= 7 )
		{
			pnText[0] = 190038 ; pdwColor[0] = 0xff0000 ;
			pnText[1] = 190042 ; pdwColor[1] = 0xffff00 ;
			pnText[2] = bMask ? 190046 : 190044 ; pdwColor[2] = 0xffff00 ;
			return 3 ;
		}
		if ( dwLost != 0 && dwTaken == 0 )
		{
			pnText[0] = 190042 ; pdwColor[0] = 0xffff00 ;
			pnText[1] = bMask ? 190046 : 190043 ; pdwColor[1] = 0xffff00 ;
			return 2 ;
		}
	}
	return 0 ;
}

#endif
