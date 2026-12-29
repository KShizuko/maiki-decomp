#if !defined(AFX_GAMEMSG_H__8DCDC868_325E_4751_9C6B_4277BC598AEA__INCLUDED_)
#define AFX_GAMEMSG_H__8DCDC868_325E_4751_9C6B_4277BC598AEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif


#include <deque>
#include <vector>
#include <string>
using namespace std;

#include "basefunc.h"
#include "txtMsgSet.h"
#include "NetworkDef.h"
#include "ChatLog.h"
const int _MAX_EMOTIONSIZE			= 16;

const int _AREA_NUMBER				= 3 ;
const int _NORAREA_MSG_LINE			= 20 ;
const int _SYSAREA_MSG_LINE			= 3 ;
const int _MANAREA_MSG_LINE			= 1 ;
const DWORD _COLOR_SYSTEM_SPEAKER     = 0XFFFE00FB;
const DWORD _COLOR_SELF				  = 0XFF00FF;
const DWORD _COLOR_SYSTEM_MESSAGE     = 0XFF0000;
const DWORD _COLOR_PLAYER_SPEAKER     = 0XAAFFAA;
const DWORD _COLOR_RECEIVER           = 0XAAFFAA;
const DWORD _COLOR_EMOTION            = 0X00FF00;
const DWORD _COLOR_NORMAL             = 0XFFFFFF;
const DWORD _COLOR_TIME               = 0XFFFFFF;
class CMyBitmap;
struct MSGAREA_INFO
{
	CMyPos	pos;
	WORD	wFontWidth;
	WORD	wFontHeight;
	WORD	wArea;
	string	strFont;
};
typedef vector<MSGAREA_INFO> VECTOR_MSGAREAINFO;
struct MSG_EXTRAINFO
{
	DWORD	dwData[4];
	string	strData;
};
struct MSGTEXT_INFO
{
	string	strText;
	DWORD	dwColor;
	bool	bLink;
};
typedef deque<MSGTEXT_INFO>		DEQUE_MSGTEXT;
typedef deque<MSG_EXTRAINFO>	DEQUE_MSGLINK;
class CRoleEffect;
class CGameMsgUnit
{
public:
	CGameMsgUnit(void);
	virtual ~CGameMsgUnit(void);
	char*	Show(int nStartX, int nStartY, BOOL bCapture, int nScreenWidth, BOOL bExtra, int nFontWidth, int nFontHeight, const char* pszFont, bool bLink);
	int		GetLines(int nStartX, int nScreenWidth, int nFontWidth, int nFontHeight);
	void	SetStartX(int nPosX) { m_nStartX = nPosX; }
	BOOL	GetText(char* pszText, BOOL bTimes = true );
	const char* GetMsg(void) const {return m_strMsg.c_str();}
	CMyPos ShowColorStr(int nPosX, int nPosY, DWORD dwColor, const char* pszString, int nScreenWidth, BOOL bUnused, const char* pszFont);
	int		GetFontWidth(void);
	int		GetFontHeight(void)	{return m_sizeFont.iHeight;}
	int		GetRichType(void);
	BOOL	SetIcon(const char* pszMsg);
	CMyPos	ShowIcon(const CMyPos& pos);

private:
	void	Init(int nFontWidth, int nFontHeight);
	int		GetStrLenInWidth(const char* pszString, int nWidth);
	int		ShowChannelIcon(const CMyPos& pos, const char* pszIcon, bool bHover);
	void	GetDateTimeStr(DWORD dwDateTime, char* pszStr);
	BOOL	ParseRichText(void);
	CMyPos	ShowRichText(int nPosX, int nPosY, int nScreenWidth, BOOL bUnused, const char* pszFont, DWORD dwColor, BOOL bColor);
public:
	static BOOL HasIconTail(const char* pszMsg);
public:
	char	m_szSender[_MAX_NAMESIZE + 1];
	char	m_szReceiver[_MAX_NAMESIZE + 1];
	char	m_szEmotion[_MAX_NAMESIZE + 1];
	string	m_strMsg;
	string	m_strExtra;
	unsigned short	m_unTxtAttribute;
	unsigned short	m_unTxtStyle;
	DWORD	m_dwWordsColor;
	int		m_nStartX;
	int		m_nDragStep;
	int		m_nQuakeFlag;
	BOOL	m_bSuper;
	DWORD	m_dwTime, m_dwBeginTime;
	int		m_nRichType;
	bool	m_bTip;
	CRoleEffect*	m_pIconEffect;
	int		m_nIconWidth;
	string	m_strIconAni;
	BOOL	m_bIconAni;
	BOOL	m_bHasIcon;
	OBJID	m_idIcon;
	DEQUE_MSGTEXT	m_dequeText;
	DEQUE_MSGLINK	m_dequeLink;
private:
	CMySize m_sizeFont;
	CMySize m_sizeScreen;
public:
	BYTE	m_ucFlag;
private:
	int		m_nStrReturnCounter;
	DWORD	m_dwWordsColorFlash;
	DWORD	m_dwSystemColor;
	DWORD	m_dwSystemMessageColor;
	DWORD	m_dwSenderColor;
	DWORD	m_dwNormalColor;
	DWORD	m_dwReceiverColor;
	DWORD	m_dwEmotionColor;
	int		m_nPrevPosX, m_nPrevPosY;
	int		m_nLines;
	BOOL	m_bShowIcon;
	bool	m_bMouseIn;
	POINT	m_posMouse;

};
typedef deque<CGameMsgUnit*> DEQUE_MSGUNIT;
struct BLACKNAME_INFO
{
	string	strName;
	DWORD	dwData;
};
typedef vector<BLACKNAME_INFO> VECTOR_BLACKNAME;
typedef deque<DWORD> DEQUE_SHOWINDEX;

class CGameMsg {
public:
	CGameMsg(void);
	virtual ~CGameMsg(void);
	BOOL	AddMsg(const char* pszSender, char* pszReceiver, char* pszEmotion, char* pszMsg, DWORD dwWordsColor, unsigned short unTxtStyle, unsigned short unTxtAttribute, DWORD dwTime, bool bForce = false);
	BOOL	AddMsg(const char* pszMsg, DWORD dwChannel=_TXTATR_SYSTEM, DWORD dwWordsColor=_COLOR_SYSTEM_MESSAGE, DWORD dwStyle=_TXT_NORMAL, BOOL bSuper=false, bool bTip=false);
	BOOL	AddMsg(DWORD dwChannel, const char* fmt, ...);
	void    ClearMsg(BOOL bSystem = true);
	void	Show(BOOL bCapture = false, BOOL bSystem = true );
	void	ShowEx(BOOL bCapture, BOOL bSystem) {}
	void	ShowHornMsg(int nPosX, int nPosY, BOOL bCapture, BOOL* pbCaptured);
	void	ShowTopMsg(int nPosX, int nPosY);
	void	SetTopMsg(BOOL bKeep);
	void	SetShowLines(int nMaxLines);
	UINT	GetShowLines(void)	{return m_nMaxLine;}
	void	SetCurShowChannel( unsigned short usCurChannel ) ;
	int		GetCurChannelMsgAmount();
	void	SetNorAreaShowStates( const CMyPos &pos, int nWidth ) ;
	void	SetShowLinesEx(UINT uMaxUpLines,UINT uMaxDownLines);
	int		ShowEmotionWnd(int x, int y,int nPage, int nXAmount = 8, int nYAmount = 4);

	void	ProcessArea ( int& nCurAmount, int nMsgAmount, int nDequeIndex, int nDequeSize, int* pIndex, BOOL bFull ) ;

	BOOL	GetLeaveWordByIndexName( int nIndex, char* szName,char *strTxt,char *strTime, int nType);
	BOOL	GetLeaveWordByIndex( int nIndex, char *szName,char *strTxt,char *strTime, int nType);
	int		GetLeaveWordAmount(int nType) ;
	int		GetLeaveWordAmountByName(const char* pszName, int nType);
	void	DelLeaveWordByIndexName(int nIndex, char* strName, int nType);
	void	MarkLeaveWordRead(int nIndex, const char* pszName, int nUnused, int nType);
	int		GetUnreadLeaveWordAmount(const char* pszName, int nType);
	void	DestroyLeaveWord() ;
	char*	GetLeaveWord2LastSender();
	char*	GetLeaveWordLastSender();

	BOOL	GetWhisperByIndexName(int nIndex, const char* pszName, char* pszText, bool bDelete);
	bool	HasNewWhisper(const char* pszName);
	void	DelReadWhisper();
	BOOL	GetWhisperByIndex(int nIndex, char* pszName, char* pszText, bool bDelete);
	int		GetWhisperAmount();
	int		GetWhisperAmountByName(const char* pszName);
	void	DelWhisper(int nIndex);
	void	DestroyWhisper();
	void	ShowWhisper(int nIndex);

	MSGAREA_INFO*	GetAreaInfo(WORD wArea);
	int		GetNorAeroTop();
	int		GetNorAreaWidth()	{return m_nNorAreaWidth;}
	void	SetQueryPos(int nIndex, int nPosX, int nPosY);
	CMyPos	GetQueryPos(int nIndex);
	void	SetShowOffsetX(int nOffsetX)	{m_nShowOffsetX = nOffsetX;}
	void	SetCaptureName(const char* pszName)	{strcpy(m_szCaptureName, pszName);}
	CGameMsgUnit*	GetShowMsg(int nIndex);
	int		GetShowExtraLines()	;
	void	SetMaxShowLine(int nLines);
	int		GetMaxShowLine();
	void	SetAreaInfo(WORD wArea, const MSGAREA_INFO& info);

	CTxtMsgSet		m_setMsg;
	int				m_nShowOffsetX;
	VECTOR_MSGAREAINFO	m_setAreaInfo;
	int				m_nShowExtraLines;
	CMyPos			m_posQuery[2];
	vector<string>	m_setText68;

private:
	DEQUE_MSGUNIT	m_dequeMsg[14] ;
	int				m_nMaxMsgLine[14] ;
	int				m_nLastShowLineIndex[14] ;
	unsigned short	m_usCurShowChannel ;

	DEQUE_MSGUNIT	m_dequeHornMsg ;
	DEQUE_MSGUNIT	m_dequeLeaveMsg ;
	DEQUE_MSGUNIT	m_dequeLeaveMsg2 ;
	DEQUE_MSGUNIT	m_dequeUnknown41C ;
	DEQUE_MSGUNIT	m_dequeLeaveMsg3 ;
	DEQUE_MSGUNIT	m_dequeWhisperMsg ;

	int				m_nNorAreaShowIndex[_NORAREA_MSG_LINE * 2] ;
	int				m_nUnknown4A0[4] ;
	DEQUE_SHOWINDEX	m_dequeShowAll ;
	DEQUE_SHOWINDEX	m_dequeShowMy ;
	DEQUE_SHOWINDEX	m_dequeShowTalk ;
	DEQUE_SHOWINDEX	m_dequeShowSystem ;
	int				m_nNorAreaAmount ;
	CMyPos			m_NorAreaShowPos ;
	int				m_nNorAreaWidth ;
	int				m_nSysAreaShowIndex[_SYSAREA_MSG_LINE * 2] ;
	int				m_nSysAreaAmount ;
	CMyPos			m_SysAreaShowPos ;
	int				m_nSysAreaWidth ;
	int				m_nManAreaShowIndex[_MANAREA_MSG_LINE * 2] ;
	int				m_nManAreaAmount ;
	CMyPos			m_ManAreaShowPos ;
	int				m_nManAreaWidth ;

	int				m_nMaxLine;
public:
	int				m_nShowOffset;
private:

	DWORD			m_dwTime;

	BOOL			m_bChannelTalk;
	BOOL			m_bChannelSyndicate;
	BOOL			m_bChannelFriend;
	BOOL			m_bChannelTeam;
	BOOL			m_bChannelAction;
	BOOL			m_bChannelServe;
	BOOL			m_bChannelPrivateExceptFriend;
	BOOL			m_bChannelPrivateFriend;
	int				m_nUnknown5EC;

	DWORD			m_colorChannelTalk;
	DWORD			m_colorChannelSyndicate;
	DWORD			m_colorChannelFriend;
	DWORD			m_colorChannelTeam;
	DWORD			m_colorChannelPrivate;
	DWORD			m_colorChannelAction;
	DWORD			m_colorChannelServe ;

	char			m_szCaptureName[_MAX_NAMESIZE];
	int				m_nUnknown61C;
	CGameMsgUnit*	m_pTopMsg;
	int				m_nMaxShowLine;
private:
	int m_nMaxDownLine;
	int m_nMaxUpLine;
	VECTOR_BLACKNAME	m_setBlackName;
	BOOL			m_bHasExtraInfo;
	MSG_EXTRAINFO	m_infoExtra;

public:
	void	DestroyBlackName();
	void	AddBlackName(char* pszName, DWORD dwData);
	void	DelBlackNameWithData();
	void	DelBlackName(int nIndex);
	int		GetBlackNameAmount();
	char*	GetBlackNameByIndex(int nIndex);
	BOOL	IsBlackName(char* pszName);
	const char*	MakeSystemLine(const char* pszWords);
	MSG_EXTRAINFO*	GetExtraInfo();
	void	SetExtraInfo(const MSG_EXTRAINFO* pInfo);
	const char*	GetText68(int nIndex);
	const char*	GetNote();
	void	SetNote(const char* pszNote);
public:
	void	SetChannelColor(unsigned short usChannel, DWORD dwColor);
	void	GetChannelColor(unsigned short usChannel, DWORD& dwColor);

	void	SetChannelStatus(unsigned short usChannel, BOOL bOn);
	void	SetPrivateChannelStatusExceptFriend(BOOL bOn);
	BOOL	TestPriveteChannel(char* pszName);
	BOOL	GetChannelStatus(unsigned short usChannel);

	char*	GetCaptureName(){return m_szCaptureName;}

	CChatLog		m_objChatLog;

	int m_nWarningTime;
	DWORD m_dwShowWarning;
	char m_szWarning[_MAX_WORDSSIZE];

	char			m_szHoverName[256];
	unsigned short	m_usHoverChannel;
	int				m_nCompatible10000;
	string			m_strNote;
};
extern CGameMsg		g_objGameMsg;
#ifdef _ANALYSIS_ON
extern DWORD g_dwTxtMsgTimeCost;
#endif
#endif
