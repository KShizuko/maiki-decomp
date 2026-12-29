#if !defined(AFX_DLGSKILL_H__6F4509F5_AAA5_48C1_B376_16D57C5AC541__INCLUDED_)
#define AFX_DLGSKILL_H__6F4509F5_AAA5_48C1_B376_16D57C5AC541__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MyStatic.h"
#include "MySlider.h"
#include "DlgSkill_SkillCombie.h"

struct SKILL_DESC_FRAME
{
	char	szText[64] ;
	CMySize	sizeFont ;

	char*	Text	()	{ return ( char* )this ; }
	void	Copy	( const char* pszText )
	{
		size_t nLen = strlen ( pszText ) ;
		if ( nLen > sizeof ( SKILL_DESC_FRAME ) - 1 )
			nLen = sizeof ( SKILL_DESC_FRAME ) - 1 ;
		memcpy ( Text (), pszText, nLen ) ;
		Text ()[nLen] = 0 ;
	}
} ;
struct SKILL_LINE_FRAME
{
	char				szTemp[64] ;
	SKILL_DESC_FRAME	desc ;

	int		CountLine	( int nStartX, int nStartY, int nWidth ) ;
} ;

inline int SKILL_LINE_FRAME::CountLine(int nStartX, int nStartY, int nWidth)
{
	char* Static = desc.Text () ;
	char* pszTemp = ( char* )this ;
	unsigned char ucSingle[2] = {'\0', '\0'};
	unsigned char ucDouble[3] = {'\0', '\0', '\0' };
	int nPosX  = nStartX;
	int nPosY  = nStartY;
	int nPos = 0;
	bool bShow = false;
	int  nLine = 1;
	const CMySize& psizeFont = desc.sizeFont ;
	while((ucSingle[0]=*pszTemp))
	{
		Static[nPos++] = ucSingle[0];
		if(ucSingle[0]<0x80)
		{
			nPosX += psizeFont.iWidth;
			if(((nPosX - nStartX) > (nWidth - psizeFont.iWidth * 2)
				|| ucSingle[0] == '#')
				&& *(pszTemp+1) != '\0')
			{
				nPosX = nStartX;
				nPosY += psizeFont.iHeight+2;
				bShow = true;
				nLine++;
			}
		}
		else
		{
			if(ucDouble[0]=='\0')
			{
				ucDouble[0] = ucSingle[0];
			}
			else
			{
				nPosX = nPosX + psizeFont.iWidth * 2;
				if((nPosX - nStartX) > (nWidth - psizeFont.iWidth * 2)
					&& *(pszTemp+1) != '\0')
				{
					nPosX = nStartX;
					nPosY += psizeFont.iHeight+2;

					bShow = true;
					nLine++;
				}
				ucDouble[0] = '\0';
			}
		}
		if(bShow)
		{
			nPos = 0;
			bShow = false;
		}
		pszTemp++;
	}
	return nLine;
}

class CDlgSkill : public CMyDialog
{
public:
	int GetSkillDescLine(int nStartX, int nStartY, int nWidth,const char* szString);
	void ShowSkillDesc(int x, int y, int nWidth , const char* szString, DWORD dwColor=0xffffff);
	void ShowSkillInfo(int x, int y);
	void SetTeamMagicHotKeys(int nIndex);
	int GetMouseInMagicIndex();
	void SetTeamMagicSkill();
	void SetMagicHotKeys(int nIndex);
	void ClearMagicSkill();
	void SetMagicSkill();
	void SetLifeSkill();
	void Show (int x,int y);
	CDlgSkill(CWnd* pParent = NULL);
	void SetData6980 ( int nData ) ;
	int GetCurTab () { return m_nCurTab ; }

	CDlgSkill_SkillCombie	m_DlgSkillCombie ;
	int					m_nSkillListMode;
	int					m_nAppTime ;
	BYTE				m_bQueryCombie ;
	int					m_nData54AC ;
private:
	CRect				m_PrgRect[6];

	int					m_nSelIndex ;
	int					m_nCurIndex ;
public:
	int					m_idPickSkill ;
private:
	int					m_nTMagicIndex;
public:
	int					m_nCurTab ;
private:
	CMyImage*			m_pImgKey[6] ;
	CMyStatic*			m_pStaName[6] ;
	CMyStatic*			m_pStaExp[6] ;
	CMyStatic*			m_pStaDesc[6] ;
	CMyImage*			m_pImg[6] ;
	CMyButton*			m_pBtnAddExp[6] ;
	CMyImage*			m_pImgState[6] ;
	CMyImage*			m_pImgMark[6] ;
	int					m_nData6980 ;
	int					m_nData6984[6] ;
	enum { IDD = IDD_DIALOG_SKILL };
	CMyImage	m_ImgMark6;
	CMyImage	m_ImgMark5;
	CMyImage	m_ImgMark4;
	CMyImage	m_ImgMark3;
	CMyImage	m_ImgMark2;
	CMyImage	m_ImgMark1;
	CMyButton	m_BtnAddExp6;
	CMyButton	m_BtnAddExp5;
	CMyButton	m_BtnAddExp4;
	CMyButton	m_BtnAddExp3;
	CMyButton	m_BtnAddExp2;
	CMyButton	m_BtnAddExp1;
	CMyImage	m_ImgState6;
	CMyImage	m_ImgState5;
	CMyImage	m_ImgState4;
	CMyImage	m_ImgState3;
	CMyImage	m_ImgState2;
	CMyImage	m_ImgState1;
	CMyStatic	m_StaPage;
	CMySlider	m_SliPage;
	CMyCheck	m_ChkEspecial;
	CMyCheck	m_ChkGeneral;
	CMyCheck	m_ChkCombination;
	CMyCheck	m_ChkLife;
	CMyImage	m_SkillKey1Img;
	CMyImage	m_SkillKey2Img;
	CMyImage	m_SkillKey3Img;
	CMyImage	m_SkillKey4Img;
	CMyImage	m_SkillKey5Img;
	CMyImage	m_SkillKey6Img;
	CMyButton	m_BtnCombie;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaExp6;
	CMyStatic	m_StaExp5;
	CMyStatic	m_StaExp4;
	CMyStatic	m_StaExp3;
	CMyStatic	m_StaExp2;
	CMyStatic	m_StaExp1;
	CMyStatic	m_StaDesc6;
	CMyStatic	m_StaDesc5;
	CMyStatic	m_StaDesc4;
	CMyStatic	m_StaDesc3;
	CMyStatic	m_StaDesc2;
	CMyStatic	m_StaDesc1;
	CMyImage	m_Img6;
	CMyImage	m_Img1;
	CMyImage	m_Img2;
	CMyImage	m_Img3;
	CMyImage	m_Img4;
	CMyImage	m_Img5;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void OnImgState ( int nIndex ) ;
	void OnBtnAddExp ( int nIndex ) ;
	virtual BOOL OnInitDialog();
	afx_msg void OnSkillBtnDown();
	afx_msg void OnSkillImg1();
	afx_msg void OnSkillImg2();
	afx_msg void OnSkillImg3();
	afx_msg void OnSkillImg4();
	afx_msg void OnSkillImg5();
	afx_msg void OnSkillImg6();
	afx_msg void OnSkillBtnUp();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	afx_msg void OnButton3();
	afx_msg void OnButton4();
	afx_msg void OnButton5();
	afx_msg void OnButton6();
	afx_msg void OnBtnCombie();
	afx_msg void OnBtnAddExp1();
	afx_msg void OnBtnAddExp2();
	afx_msg void OnBtnAddExp3();
	afx_msg void OnBtnAddExp4();
	afx_msg void OnBtnAddExp5();
	afx_msg void OnBtnAddExp6();
	afx_msg void OnImgState1();
	afx_msg void OnImgState2();
	afx_msg void OnImgState3();
	afx_msg void OnImgState4();
	afx_msg void OnImgState5();
	afx_msg void OnImgState6();
	afx_msg void OnChkGeneral();
	afx_msg void OnChkCombination();
	afx_msg void OnChkEspecial();
	afx_msg void OnChkLife();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSkillProbe ;
};

#endif
