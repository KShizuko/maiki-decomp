#if !defined(MK_ROLEREGISTDATA_H__INCLUDED_)
#define MK_ROLEREGISTDATA_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>

enum { RRS_NAME_LIMIT = 15 } ;

enum { RRS_PANEL_NONE = 0, RRS_PANEL_READY, RRS_PANEL_AFFIRM, RRS_PANEL_ERROR, RRS_PANEL_EXIT, RRS_PANEL_AMOUNT } ;

struct CRegistFont
{
	DWORD	dwColor ;
	char	szFont[32] ;
	int		nSize ;
	int		nLeading ;
} ;

class CSelectPlayIni
{
public:
	CSelectPlayIni () ;
	BOOL	Load ( const char* pszFile ) ;

	enum
	{
		SOUND_ROLLOVER = 0,
		SOUND_PRESSBUT,
		SOUND_PROPERTYPL,
		SOUND_PROPERTYRI,
		SOUND_ERRORPLUS,
		SOUND_EXITPLUS,
		SOUND_READYPLUS,
		SOUND_LRBNTRO,
		SOUND_LRBNTPB,
		SOUND_REBNTRO,
		SOUND_REBNTPB,
		SOUND_CRBNTRO,
		SOUND_CRBNTPB,
		SOUND_EXOKBNTRO,
		SOUND_EXOKBNTPB,
		SOUND_EXNOBNTRO,
		SOUND_EXNOBNTPB,
		SOUND_READYOKP,
		SOUND_READYOKR,
		SOUND_READYNOP,
		SOUND_READYNOR,
		SOUND_AMOUNT
	} ;
	static const char*	GetSoundKey ( int nSound ) ;

	char		m_szMetierIntro[3][1024] ;
	CRegistFont	m_fontIntro ;
	CRegistFont	m_fontInfo ;
	CRegistFont	m_fontName ;
	CRegistFont	m_fontAffirm ;
	char		m_szAffirmTitle[256] ;
	CRegistFont	m_fontAffirmInfo ;
	CRegistFont	m_fontError ;
	char		m_szExitText[256] ;
	CRegistFont	m_fontExit ;
	char		m_szReadyText[256] ;
	CRegistFont	m_fontReady ;
	char		m_szSound[SOUND_AMOUNT][64] ;
	char		m_szChar[6][64] ;
	char		m_szCharID[6][64] ;
	char		m_szPList[2][1024] ;
	char		m_szIndex[2][1024] ;
} ;

class CRoleRegistLayout
{
public:
	CRoleRegistLayout () ;
	int		Load ( const char* pszGuiIni ) ;
	BOOL	GetRect ( int nID, RECT& rect ) const ;

	enum { LAYOUT_AMOUNT = 18 } ;
	static int	GetID ( int nIndex ) ;

	static void	GetPanelRect ( int nPanel, RECT& rect ) ;
	static void	GetPanelButtonRect ( int nPanel, int nButton, RECT& rect ) ;

private:
	RECT	m_rect[LAYOUT_AMOUNT] ;
	BOOL	m_bFound[LAYOUT_AMOUNT] ;
} ;

int			GetRegistCharIndex	( int nRoleType ) ;
int			GetRegistSex		( int nRoleType ) ;
int			GetRegistMetier		( int nRoleType ) ;
const char*	GetRegistClassText	( int nRoleType ) ;
const char*	GetRegistSexText	( int nRoleType ) ;
const char*	GetRegistClassPanel	( int nRoleType ) ;

BOOL		GetRegistPortraits	( const CSelectPlayIni& ini, int nRoleType, std::vector<std::string>& setFile, std::vector<std::string>& setID ) ;
int			PageRegistPortrait	( int nItem, int nAmount, BOOL bRight ) ;
const char*	GetRegistLook		( const std::vector<std::string>& setID, int nItem ) ;
BOOL		GetRegistFaceTitle	( const char* pszFile, char* pszTitle, int nSize ) ;
int			ClipRegistName		( char* pszName ) ;
int			SplitRegistField	( const char* pszText, int nLineBytes, int nMaxLine, std::vector<std::string>& setLine ) ;
int			WrapRegistText		( const char* pszText, int nLineBytes, std::vector<std::string>& setLine ) ;
DWORD		ParseRegistColor	( const char* pszColor, DWORD dwDefault ) ;
BOOL		GetStretchArtExtent	( const char* pszTitle, int& nWidth, int& nHeight ) ;

struct CRegistArt
{
	char	szTitle[32] ;
	int		x ;
	int		y ;
	RECT	rcSrc ;
} ;

enum { RRS_ART_INTRO = 0, RRS_ART_STATUS, RRS_ART_READY, RRS_ART_AFFIRM, RRS_ART_ERROR, RRS_ART_EXIT, RRS_ART_AMOUNT } ;
enum
{
	RRS_BTN_CREATE = 0, RRS_BTN_RESELECT, RRS_BTN_FACE_LEFT, RRS_BTN_FACE_RIGHT, RRS_BTN_READY_OK, RRS_BTN_READY_NO, RRS_BTN_ERROR_OK,
	RRS_BTN_EXIT_OK, RRS_BTN_EXIT_NO, RRS_BTN_AMOUNT
} ;
enum { RRS_STATE_UP = 0, RRS_STATE_OVER, RRS_STATE_DOWN } ;
enum
{
	RRS_TEXT_INTRO = 0, RRS_TEXT_CLASS, RRS_TEXT_SEX, RRS_TEXT_AVATAR, RRS_TEXT_NAME, RRS_TEXT_READY, RRS_TEXT_EXIT, RRS_TEXT_ERROR,
	RRS_TEXT_AFFIRM_TITLE, RRS_TEXT_AFFIRM_NAME, RRS_TEXT_AFFIRM_JOB, RRS_TEXT_AFFIRM_CLASS, RRS_TEXT_AFFIRM_SEXLABEL, RRS_TEXT_AFFIRM_SEX,
	RRS_TEXT_AMOUNT
} ;
enum { RRS_VEIL_COLOR = 0x5A898989 } ;

BOOL		GetRegistPanelArt	( int nArt, CRegistArt& art ) ;
BOOL		GetRegistButtonArt	( int nButton, int nState, CRegistArt& art ) ;
BOOL		GetRegistButtonRect	( int nButton, RECT& rect ) ;
int			GetRegistStill		( int nRoleType ) ;
BOOL		GetRegistTextRect	( int nText, RECT& rect, BOOL& bCentred ) ;
void		GetRegistFaceRect	( BOOL bAffirm, RECT& rcFace, RECT& rcShown ) ;

#endif
