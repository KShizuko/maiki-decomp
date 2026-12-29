#if !defined(MK_LOGINDATA_H__INCLUDED_)
#define MK_LOGINDATA_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>

BOOL	ParseLoginNumber	( const char* pszText, double& dValue ) ;
BOOL	ParseLoginColor		( const char* pszText, DWORD& dwColor ) ;

class CLoginIni
{
public:
	CLoginIni () ;
	BOOL		Load	( const char* pszFile ) ;
	void		Parse	( const char* pszText ) ;
	BOOL		IsReady	() const { return m_bReady ; }
	const char*	GetData	( const char* pszTitle, const char* pszName ) const ;
	const char*	GetValue ( const char* pszName ) const ;

private:
	struct LOGININISECTION
	{
		std::string		strName ;
		std::vector<std::string>	setKey ;
		std::vector<std::string>	setValue ;
	} ;
	static const LOGININISECTION*	FindSection ( const std::vector<LOGININISECTION>& setSection, const std::string& strName ) ;
	std::vector<LOGININISECTION>	m_setSection ;
	BOOL	m_bReady ;
} ;

int			GetLoginTextLength	( const std::string& str ) ;
std::string	SubLoginText		( const std::string& str, int nStart, int nEnd ) ;
int			FindLoginText		( const std::string& str, const char* pszFind, BOOL bLast ) ;

class CServerStateIni
{
public:
	CServerStateIni () ;
	void	Load ( const CLoginIni& ini ) ;
	BOOL	IsLoaded () const { return m_bLoaded ; }

	struct LOGINSTATE
	{
		std::string	strColor ;
		std::string	strPer ;
		std::string	strText ;
	} ;
	std::vector<LOGINSTATE>	m_setState ;

	enum
	{
		SOUND_BACKGROUND = 0,
		SOUND_SERVERPOP,
		SOUND_SERVERERROR,
		SOUND_SERVERROLLOVER,
		SOUND_SERVERPRESS,
		SOUND_SERVERRELEASE,
		SOUND_SERVERRETURNROLLOVER,
		SOUND_SERVERRETURNPRESS,
		SOUND_SERVERRETURNRELEASE,
		SOUND_SERVEREXITROLLOVER,
		SOUND_SERVEREXITPRESS,
		SOUND_SERVEREXITRELEASE,
		SOUND_SERVERPAGEROLLOVER,
		SOUND_SERVERPAGEPRESS,
		SOUND_SERVERPAGERELEASE,
		SOUND_AREAROLLOVER,
		SOUND_AREAPRESS,
		SOUND_AREARELEASE,
		SOUND_AREARETURNROLLOVER,
		SOUND_AREARETURNPRESS,
		SOUND_AREARETURNRELEASE,
		SOUND_AREAEXITROLLOVER,
		SOUND_AREAEXITPRESS,
		SOUND_AREAEXITRELEASE,
		SOUND_ENTERDELETEROLLOVER,
		SOUND_ENTERDELETEPRESS,
		SOUND_ENTERDELETERELEASE,
		SOUND_ENTERPOPMENUROLLOVER,
		SOUND_ENTERPOPMENUPRESS,
		SOUND_ENTERPOPMENURELEASE,
		SOUND_ENTERSAVEROLLOVER,
		SOUND_ENTERSAVEPRESS,
		SOUND_ENTERSAVERELEASE,
		SOUND_ENTERENTERROLLOVER,
		SOUND_ENTERENTERPRESS,
		SOUND_ENTERENTERRELEASE,
		SOUND_ENTERCANCELROLLOVER,
		SOUND_ENTERCANCELPRESS,
		SOUND_ENTERCANCELRELEASE,
		SOUND_ENTERRETURNROLLOVER,
		SOUND_ENTERRETURNPRESS,
		SOUND_ENTERRETURNRELEASE,
		SOUND_ENTEREXITROLLOVER,
		SOUND_ENTEREXITPRESS,
		SOUND_ENTEREXITRELEASE,
		SOUND_ENTERERROR,
		SOUND_MSGOKROLLOVER,
		SOUND_MSGOKPRESS,
		SOUND_MSGOKRELEASE,
		SOUND_MSGCANCELROLLOVER,
		SOUND_MSGCANCELPRESS,
		SOUND_MSGCANCELRELEASE,
		SOUND_AMOUNT
	} ;
	static BOOL	GetSoundKey ( int nSound, const char*& pszSection, const char*& pszKey, const char*& pszFolder ) ;
	BOOL	GetSoundFile ( int nSound, char* pszFile, int nSize ) const ;

	std::string	m_strFontColor ;
	std::string	m_strFontFont ;
	std::string	m_strFontSize ;
	std::string	m_strServerColor[4] ;
	std::string	m_strServerFont ;
	std::string	m_strServerSize ;
	std::string	m_strUpButton ;
	std::string	m_strMiButton ;
	std::string	m_strDoButton ;
	std::string	m_strDelRecordTip ;
	std::string	m_strRecordMenuTip ;
	std::string	m_strVersionX ;
	std::string	m_strVersionY ;
	std::string	m_strVersionFont ;
	std::string	m_strVersionSize ;
	std::string	m_strVersionColor ;

	std::string	m_strSound[SOUND_AMOUNT] ;

private:
	BOOL		m_bLoaded ;
} ;

class CLoginServerList
{
public:
	CLoginServerList () ;
	void	SetArea ( const char* pszText ) ;
	void	AddServers ( const char* pszText ) ;
	BOOL	IsListComplete () const ;
	int		GetGroupAmount () const { return ( int ) m_setGroup.size () ; }
	const char*	GetGroupName ( int nGroup ) const ;
	const char*	GetServerName ( int nGroup, int nServer ) const ;

private:
	struct LOGINNAME
	{
		BOOL		bDefined ;
		std::string	strName ;
	} ;
	static void	SplitNames ( const char* pszText, double& dAmount, std::vector<LOGINNAME>& setName ) ;
	std::vector<LOGINNAME>	m_setGroup ;
	std::vector< std::vector<LOGINNAME> >	m_setServer ;
	double	m_dMaxRegion ;
} ;

BOOL	IsLoginNameOpen ( const char* pszName ) ;

struct CLoginServerStatus
{
	BOOL	bSet ;
	double	dPercent ;
	double	dOpen ;
} ;

int		ParseLoginStatus ( const char* pszLine, std::vector<CLoginServerStatus>& setStatus ) ;

struct CLoginServerState
{
	BOOL		bEnabled ;
	std::string	strTip ;
	BOOL		bFill ;
	DWORD		dwColor ;
	double		dWidth ;
} ;
void	GetLoginServerState ( const CServerStateIni& ini, BOOL bServer, const CLoginServerStatus* pStatus, CLoginServerState& state ) ;
std::string	FormatLoginNumber ( double dValue ) ;

int		SplitLoginAccounts	( const char* pszRecord, std::vector<std::string>& setAccount ) ;
int		GetLoginMenuLines	( int nAmount ) ;
void	FormatLoginVersion	( const char* pszText, char* pszVersion, int nSize, UINT uCodePage = CP_ACP ) ;
int		GetLoginPageAmount	( int nGroups ) ;
const char*	GetLoginMsgLine	( int nMsg, int nLine ) ;

enum { LGN_PANEL_NONE = 0, LGN_PANEL_GROUP, LGN_PANEL_SERVER, LGN_PANEL_ACCOUNT } ;
enum { LGN_MSG_NONE = 0, LGN_MSG_DELETE, LGN_MSG_SAVE, LGN_MSG_EXIT, LGN_MSG_ERROR } ;
enum { LGN_GROUP_SLOTS = 16, LGN_SERVER_SLOTS = 15, LGN_MENU_LINES = 10 } ;

enum
{
	LGN_CTRL_NONE = 0,
	LGN_CTRL_GROUP = 100,
	LGN_CTRL_PAGE_LEFT = 200,
	LGN_CTRL_PAGE_RIGHT,
	LGN_CTRL_GROUP_RETURN,
	LGN_CTRL_GROUP_EXIT,
	LGN_CTRL_SERVER = 300,
	LGN_CTRL_BAR = 320,
	LGN_CTRL_SERVER_RETURN = 340,
	LGN_CTRL_SERVER_EXIT,
	LGN_CTRL_ACCOUNT = 400,
	LGN_CTRL_PASSWORD,
	LGN_CTRL_MENU,
	LGN_CTRL_DELETE,
	LGN_CTRL_SAVE,
	LGN_CTRL_ENTER,
	LGN_CTRL_RETURN = 407,
	LGN_CTRL_EXIT,
	LGN_CTRL_MENU_ITEM = 420,
	LGN_CTRL_MSG_OK = 500,
	LGN_CTRL_MSG_CANCEL,
	LGN_CTRL_MSG_MASK,
} ;

class CLoginLayout
{
public:
	static BOOL	GetRect ( int nCtrl, RECT& rect ) ;
	static BOOL	GetArtRect ( int nCtrl, RECT& rect ) ;
	static BOOL	GetTextRect ( int nCtrl, RECT& rect ) ;
	static BOOL	GetBarRect ( int nSlot, RECT& rect ) ;
	static void	GetPanelRect ( int nPanel, RECT& rect ) ;
	static void	GetMsgRect ( int nMsg, RECT& rect ) ;
	static void	GetMsgTextRect ( int nMsg, RECT& rect ) ;
	static BOOL	GetMsgButtonRect ( int nMsg, int nCtrl, RECT& rect ) ;
	static void	GetTitleRect ( int nPanel, RECT& rect ) ;
	static void	GetPageTextRect ( RECT& rect ) ;

	static int	HitTest ( int nPanel, int nMsg, int nMenuLines, BOOL bPages, POINT pt, BOOL bBars = TRUE ) ;
} ;

enum { LGN_ART_UP = 0, LGN_ART_OVER, LGN_ART_DOWN, LGN_ART_DISABLED } ;
enum { LGN_ART_BACKGROUND = 245, LGN_ART_MSG = 57, LGN_ART_MENU = 111, LGN_ART_BAR = 171, LGN_ART_PLATE = 81 } ;

struct CLoginArtPart
{
	int		nArt ;
	POINT	pt ;
	RECT	rcSrc ;
} ;

int		GetLoginArt			( int nCtrl, int nState ) ;
int		GetLoginPanelArt	( int nPanel, CLoginArtPart* pPart, int nMax ) ;
int		GetLoginSlotParts	( int nCtrl, CLoginArtPart* pPart, int nMax ) ;
enum { LGN_SLOT_NONE = 0, LGN_SLOT_ALPHA, LGN_SLOT_COMPUTED } ;
int		GetLoginSlotSprite	( int nCtrl ) ;
int		GetLoginSlotFrame	( BOOL bOver, DWORD dwElapsed ) ;
int		GetLoginSlotPlate	( int nFrame, int& nAlpha ) ;
DWORD	GetLoginSlotNameColor	( int nFrame, DWORD dwColor ) ;
int		GetLoginArtTop		( int nArt ) ;
BOOL	IsLoginArtTurned	( int nCtrl ) ;
BOOL	GetLoginBarTrackPart	( int nPart, RECT& rcDest, RECT& rcSrc ) ;
BOOL	GetLoginArtSize		( int nArt, int& nWidth, int& nHeight ) ;

enum
{
	LGN_KB_NONE = -1,
	LGN_KB_LETTER_BG = 0,
	LGN_KB_OTHER_BG,
	LGN_KB_TOP_BG,
	LGN_KB_EXIT,
	LGN_KB_LETTER,
	LGN_KB_LOCK = LGN_KB_LETTER + 26,
	LGN_KB_OTHER,
	LGN_KB_BACKSPACE = LGN_KB_OTHER + 13,
	LGN_KB_ENTER,
	LGN_KB_PARTS
} ;
enum { LGN_KB_LETTERS = 26, LGN_KB_OTHERS = 13 } ;
enum { LGN_KB_DO_NONE = 0, LGN_KB_DO_CLICK, LGN_KB_DO_CLOSE, LGN_KB_DO_DRAG_OVER } ;

typedef double ( *LGN_RANDOM ) () ;

class CLoginSoftKeyboard
{
public:
	CLoginSoftKeyboard () ;
	void	Create () ;
	void	SetInitPos ( double dX, double dY ) ;
	void	Show ( LGN_RANDOM pfnRandom ) ;
	void	Close () ;
	void	ReleaseDrag () ;
	BOOL	IsVisible () const { return m_bVisible ; }
	BOOL	IsLocked () const { return m_bLock ; }
	BOOL	IsDragging () const { return m_bDrag ; }

	void	RollOver ( int nPart ) ;
	void	RollOut ( int nPart ) ;
	void	Press ( int nPart, double dMouseX, double dMouseY ) ;
	int		Release ( int nPart, std::string& strKey ) ;
	void	DragOut ( int nPart ) ;
	void	Drag ( double dMouseX, double dMouseY ) ;

	int		HitTest ( POINT pt ) const ;
	BOOL	GetPartRect ( int nPart, RECT& rect ) const ;
	BOOL	GetHitRect ( int nPart, RECT& rect ) const ;
	BOOL	GetTextRect ( int nPart, RECT& rect ) const ;
	int		GetFrame ( int nPart ) const ;
	int		GetArt ( int nPart ) const ;
	std::string	GetKeyText ( int nPart ) const ;
	DWORD	GetKeyColor ( int nPart ) const ;
	DWORD	GetArrowColor () const ;
	const char*	GetCaseText () const ;
	void	GetBorder ( RECT& rect ) const ;
	double	GetX () const { return m_dX ; }
	double	GetY () const { return m_dY ; }
	double	GetMaxSize () const { return m_dMaxSize ; }
	const std::vector<std::string>&	GetOtherData () const { return m_setOtherData ; }
	void	GetKeyPos ( int nPart, double& dX, double& dY ) const ;

private:
	void	InitKeyboard () ;
	void	InitPos ( LGN_RANDOM pfnRandom ) ;
	void	ChangeLock () ;
	void	GetPartOrigin ( int nPart, double& dX, double& dY ) const ;

	BOOL	m_bVisible ;
	BOOL	m_bLock ;
	std::vector<std::string>	m_setOtherData ;
	double	m_dMaxSize ;
	double	m_dInitX, m_dInitY ;
	double	m_dX, m_dY ;
	double	m_dKeyX[LGN_KB_PARTS], m_dKeyY[LGN_KB_PARTS] ;
	double	m_dLetterBgX, m_dLetterBgY, m_dLetterBgWidth, m_dLetterBgHeight ;
	double	m_dOtherBgX, m_dOtherBgY, m_dOtherBgWidth, m_dOtherBgHeight ;
	double	m_dTopX, m_dTopY, m_dImageWidth ;
	double	m_dExitX ;
	int		m_nFrame[LGN_KB_PARTS] ;
	BOOL	m_bSecondColor[LGN_KB_PARTS] ;
	BOOL	m_bDrag ;
	double	m_dDragX, m_dDragY ;
} ;

std::vector<std::string>	MixLoginKeyData ( std::vector<std::string>& setData, LGN_RANDOM pfnRandom ) ;
std::string	GetLoginLetterKey ( int nLetter, BOOL bLock ) ;
std::string	GetLoginKeyboardString ( const char* pszKey, double dFocus, const char* pszAccount, double dStartToVC ) ;

#endif
