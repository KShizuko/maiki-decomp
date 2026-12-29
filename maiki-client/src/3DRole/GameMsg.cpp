#include "basefunc.H"
#include "nd_bitmap.H"
#include "GameMsg.h"
#include "Player.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "3droledata.h"
#include "SayHello.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "RoleEffect.h"
#include "3DGameMap.h"
#include "Nobility.h"
#include "FeatureHub.h"
const int  FONT_EDGE_COLOR				= 0x000000;

const OBJID STRING_PREFIX_GLOBAL		= 100005;
const OBJID STRING_PREFIX_SYSTEM		= 100006;
const OBJID STRING_PREFIX_ACTION		= 100007;
const OBJID STRING_PREFIX_WHISPER		= 100008;
const OBJID STRING_PREFIX_TEAM			= 100009;
const OBJID STRING_PREFIX_CLAN			= 100010;
const OBJID STRING_PREFIX_FAMILY		= 100011;
const OBJID STRING_PREFIX_TALK			= 100012;
const OBJID STRING_PREFIX_YELP			= 100013;
const OBJID STRING_PREFIX_FRIEND		= 100014;
const OBJID STRING_PREFIX_GM			= 100015;
const OBJID STRING_PREFIX_GHOST			= 100016;
const OBJID STRING_PREFIX_LEAVEWORD		= 100119;
const OBJID STRING_PREFIX_SERVE			= 100157;

const OBJID STRING_TO					= 100017;
const OBJID STRING_SAY					= 100018;

const OBJID STR_SYSTEM					= 100020;
const OBJID STR_ALLUSERS				= 100026;

const char STRING_SYSTEM[]				= "SYSTEM";
const char STRING_ALL_USERS[]			= "ALLUSERS";

const int	LAST_SHOWLINE_INDEX			= 17;
const int	FONT_NAME					= 10049;
const int  MSGFONT_WIDTH				= 7;
const int  MSGFONT_HEIGHT				= 14;
const int  WARNING_CHAR1				= 100300;
const int  WARNING_CHAR2				= 100301;
const int  WARNING_CHAR3				= 100302;
const int  WARNING_CHAR4				= 100303;
const OBJID STRING_CAPTURE_PROMPT		= 100130;
const OBJID STRING_SAY_TO_YOU			= 100411;
const OBJID STRING_TIME_FORMAT			= 110030;
const OBJID STRING_ICON_WIDTH			= 151000;
const OBJID STRING_ICON_HEIGHT			= 151001;
const char	CHANNEL_ANI_FILE[]			= "ani//control.ani";
const unsigned short _TXTATR_HORN		= _TXTATR_NORMAL + 17;
const OBJID STRING_LEAVEWORD_TIME		= 110031;
const OBJID STRING_BLACKNAME_EXIST		= 20001;
const unsigned short _TXTATR_TOPMSG		= _TXTATR_NORMAL + 18;

CGameMsg	g_objGameMsg;
#ifdef _ANALYSIS_ON
DWORD g_dwTxtMsgTimeCost	= 0;
#endif

static int GetChannelIconWidth(void)
{
	const char* pszWidth = GameDataSetQuery()->GetStr(STRING_ICON_WIDTH);
	int nWidth;
	if (!pszWidth || (nWidth = atoi(pszWidth)) == 0)
		nWidth = 16;
	return nWidth;
}
static int GetChannelIconHeight(void)
{
	const char* pszHeight = GameDataSetQuery()->GetStr(STRING_ICON_HEIGHT);
	int nHeight;
	if (!pszHeight || (nHeight = atoi(pszHeight)) == 0)
		nHeight = 16;
	return nHeight;
}
CGameMsgUnit::CGameMsgUnit(void)
{
	this->Init(MSGFONT_WIDTH, MSGFONT_HEIGHT);
}
void CGameMsgUnit::Init(int nFontWidth, int nFontHeight)
{
	this->m_nPrevPosX	= 0;
	this->m_nPrevPosY	= 0;
	this->m_nStartX		= 0;
	this->m_nDragStep	= 0;
	this->m_nQuakeFlag	= 1;
	this->m_bSuper		= false;
	this->m_ucFlag		= 0;

	memset(m_szSender, 0L, sizeof(m_szSender));
	memset(m_szReceiver, 0L, sizeof(m_szReceiver));
	memset(m_szEmotion, 0L, sizeof(m_szEmotion));

	m_sizeFont.iWidth = nFontWidth;
	m_sizeFont.iHeight = nFontHeight;
	this->m_dwTime		= 0;
	this->m_dwBeginTime	= 0;
	CMyBitmap::GetScreenSize(m_sizeScreen.iWidth, m_sizeScreen.iHeight);
	m_bShowIcon	= true;
	m_nRichType	= 0;
	m_bHasIcon	= false;
	m_pIconEffect	= NULL;
	m_dequeText.erase(m_dequeText.begin(), m_dequeText.end());
	m_bMouseIn	= false;
}
CGameMsgUnit::~CGameMsgUnit(void)
{
	if (m_bMouseIn)
	{
		g_objGameMsg.m_szHoverName[0] = '\0';
		::PostCmd(CMD_NORMAL + 230, -1);
	}
	if (m_pIconEffect)
		delete m_pIconEffect;
	m_pIconEffect = NULL;
}
int CGameMsgUnit::GetFontWidth(void)
{
	return m_sizeFont.iWidth;
}
void CGameMsgUnit::GetDateTimeStr(DWORD dwDateTime, char* pszStr)
{
	char szTemp[256];
	int nHour, nMinute;
	nHour	= (dwDateTime/100)%100;
	nMinute	= dwDateTime%100;
	sprintf(szTemp, GameDataSetQuery()->GetStr(STRING_TIME_FORMAT), nHour, nMinute);
	strcpy(pszStr, szTemp);
}
BOOL CGameMsgUnit::HasIconTail(const char* pszMsg)
{
	int nLen = strlen(pszMsg);
	if (nLen >= 3 && pszMsg[nLen - 3] == '@'
			&& pszMsg[nLen - 1] >= '0' && pszMsg[nLen - 1] <= '9'
			&& pszMsg[nLen - 2] >= '0' && pszMsg[nLen - 2] <= '9')
		return true;
	return false;
}
BOOL CGameMsgUnit::SetIcon(const char* pszMsg)
{
	int nLen = strlen(pszMsg);
	if (nLen < 3 || !CGameMsgUnit::HasIconTail(pszMsg))
		return false;
	char szId[3];
	szId[0] = pszMsg[nLen - 2];
	szId[1] = pszMsg[nLen - 1];
	szId[2] = '\0';
	OBJID idIcon = atoi(szId);
	ChatEffectInfo* pInfo = RoleDataQueryEx()->GetChatEffectInfo(idIcon);
	if (!pInfo)
		return true;
	if (pInfo->bShow)
	{
		if (!m_pIconEffect)
			m_pIconEffect = new (std::nothrow) CRoleEffect;
		m_pIconEffect->Add(pInfo->str3DEffect.c_str(), false, 0, 0, true);
	}
	else
	{
		m_strIconAni = pInfo->strAniTitle;
	}
	m_bIconAni	= (pInfo->bShow == 0);
	m_nIconWidth	= pInfo->nWidth;
	m_idIcon	= idIcon;
	m_bHasIcon	= true;
	return true;
}
CMyPos CGameMsgUnit::ShowIcon(const CMyPos& pos)
{
	if (!m_bHasIcon)
		return pos;
	int nWidth = m_nIconWidth;
	if (m_bShowIcon)
	{
		if (m_bIconAni)
		{
			IAni* pAni = GameDataSetQuery()->GetDataAni("ani/ChatEffect.ani", m_strIconAni.c_str(), EXIGENCE_IMMEDIATE, 30000);
			if (pAni)
			{
				pAni->GetFrameAmount();
				::TimeGet();
				CMyBitmap* pBmp = pAni->GetFrame(0);
				if (pBmp)
				{
					int nBmpWidth, nBmpHeight;
					pBmp->GetSize(nBmpWidth, nBmpHeight);
					pBmp->ShowEx(pos.x, pos.y, NULL, nBmpWidth, nBmpHeight, 0, 0, 0);
				}
			}
		}
		else
		{
			int nWorldX, nWorldY, nBgX, nBgY;
			g_objGameMap.Screen2World(pos.x, pos.y, nWorldX, nWorldY);
			g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
			if (m_pIconEffect)
				m_pIconEffect->Show(nBgX, nBgY, NULL);
		}
	}
	CMyPos posNext;
	posNext.x = pos.x + nWidth;
	posNext.y = pos.y;
	return posNext;
}
int CGameMsgUnit::ShowChannelIcon(const CMyPos& pos, const char* pszIcon, bool bHover)
{
	if (m_bShowIcon)
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni(CHANNEL_ANI_FILE, pszIcon, EXIGENCE_IMMEDIATE, 30000);
		if (pAni)
			pAni->Show(0, pos.x + 13, pos.y, 0, 0);
		if (bHover)
		{
			if (m_posMouse.x >= pos.x + 13 && m_posMouse.x < GetChannelIconWidth() + pos.x + 13
					&& m_posMouse.y >= pos.y && m_posMouse.y < GetChannelIconHeight() + pos.y)
			{
				if (!m_bMouseIn)
				{
					m_bMouseIn = true;
					if (m_unTxtAttribute != _TXTATR_SYSTEM && 0 != strcmp(m_szSender, g_objHero.GetName()) && 0 != strcmp(m_szSender, STRING_SYSTEM))
						strcpy(g_objGameMsg.m_szHoverName, m_szSender);
					else
						strcpy(g_objGameMsg.m_szHoverName, STRING_SYSTEM);
					g_objGameMsg.m_usHoverChannel = m_unTxtAttribute;
					::PostCmd(CMD_NORMAL + 230, 8);
				}
			}
			else if (m_bMouseIn)
			{
				m_bMouseIn = false;
				g_objGameMsg.m_szHoverName[0] = '\0';
				g_objGameMsg.m_usHoverChannel = m_unTxtAttribute;
				::PostCmd(CMD_NORMAL + 230, -1);
			}
		}
	}
	return GetChannelIconWidth() + 15;
}
char* CGameMsgUnit::Show(int nStartX, int nStartY, BOOL bCapture, int nScreenWidth, BOOL bExtra, int nFontWidth, int nFontHeight, const char* pszFont, bool bLink)
{
	if (g_objHero.QueryNobility()->GetDataD8())
		return (char*)"";
	char szFont[128] = "";
	SafeStrcpy(szFont, 128, pszFont ? pszFont : GameDataSetQuery()->GetStr(FONT_NAME));
	pszFont = szFont;

	m_sizeFont.iWidth = nFontWidth;
	m_sizeFont.iHeight = nFontHeight;
	if(m_nDragStep == 0)
	{
		m_nStartX = nScreenWidth;
		m_nDragStep = 1;
	}

	if(this->m_unTxtStyle & 0x0001)
	{
		if(nStartX < m_nStartX)
			m_nStartX = m_nStartX - 6;
		else
			m_nStartX = nStartX;
	}
	else
	{
		m_nStartX = nStartX;
	}
	::GetCursorPos(&m_posMouse);
	::ScreenToClient(g_hGameWnd, &m_posMouse);

	DWORD dwWordsColor = this->m_dwWordsColor;
	BOOL bFlash = false;
	if(this->m_unTxtStyle & 0x0002 && (::TimeGet() - this->m_dwBeginTime) <=  3000)
	{
		this->m_dwWordsColorFlash += 0x00000500;
		if(this->m_dwWordsColorFlash > 0xFF00FF00)
			this->m_dwWordsColorFlash = _COLOR_SYSTEM_SPEAKER;
		bFlash = true;
		this->m_dwSystemColor			= this->m_dwWordsColorFlash;
		this->m_dwSystemMessageColor	= this->m_dwWordsColorFlash;
		this->m_dwSenderColor			= this->m_dwWordsColorFlash;
		this->m_dwEmotionColor			= this->m_dwWordsColorFlash;
		this->m_dwNormalColor			= this->m_dwWordsColorFlash;
		this->m_dwReceiverColor			= this->m_dwWordsColorFlash;
		dwWordsColor					= this->m_dwWordsColorFlash;
	}
	else
	{
		this->m_dwSystemColor			= _COLOR_SYSTEM_SPEAKER;
		this->m_dwSystemMessageColor	= _COLOR_SYSTEM_MESSAGE;
		this->m_dwSenderColor			= _COLOR_PLAYER_SPEAKER;
		this->m_dwEmotionColor			= _COLOR_EMOTION;
		this->m_dwNormalColor			= _COLOR_NORMAL;
		this->m_dwReceiverColor			= _COLOR_RECEIVER;
	}

	if(this->m_unTxtStyle & 0x0008)
	{
		if(this->m_nQuakeFlag<0)
		{
			if(this->m_nQuakeFlag++>0)
				this->m_nStartX += 2;
		}
		else
		{
			this->m_nQuakeFlag = (-10);
			this->m_nStartX -= 2;
		}
	}
	DWORD dwColorTitle = this->m_dwSystemColor;
	if(strstr(this->m_strMsg.c_str(), g_objHero.GetName()))
	{
		dwColorTitle = _COLOR_SELF;
	}
	else if(strstr(this->m_szSender, g_objHero.GetName()))
	{
		dwColorTitle = _COLOR_SELF;
	}
	else if(strstr(this->m_szReceiver, g_objHero.GetName()))
	{
		dwColorTitle = _COLOR_SELF;
	}
	CMyPos pos;
	pos.x = m_nStartX;
	pos.y = nStartY;
	m_nLines = 1;
	BOOL bEnglish;
	switch(this->m_unTxtAttribute)
	{
	case _TXTATR_SYSTEM:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne200" : "ChatChannel00", true);
		if(!(this->m_unTxtStyle & 0x0002) || (::TimeGet() - this->m_dwBeginTime) > 3000)
			this->m_dwWordsColor = 0XFFFFFF00;
		break;
	case _TXTATR_ACTION:
		pos = ShowColorStr(pos.x, pos.y, 0xFFB9FFC0, GameDataSetQuery()->GetStr(STRING_PREFIX_ACTION), nScreenWidth, true, pszFont);
		break;
	case _TXTATR_PRIVATE:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne202" : "ChatChannel02", true);
		break;
	case _TXTATR_TEAM:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne203" : "ChatChannel03", true);
		break;
	case _TXTATR_SYNDICATE:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne205" : "ChatChannel05", true);
		break;
	case _TXTATR_NORMAL+22:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChannel10" : "ChatChannel10", true);
		break;
	case _TXTATR_FAMILY:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne209" : "ChatChannel09", true);
		break;
	case _TXTATR_NORMAL:
		if (0 != strcmp(m_szSender, STRING_SYSTEM))
		{
			if (!m_bTip)
			{
				bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
				pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne201" : "ChatChannel01", true);
			}
			else
			{
				bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
				pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChannel10" : "ChatChannel10", true);
			}
		}
		else
		{
			if(!(this->m_unTxtStyle & 0x0010))
				this->m_dwWordsColor = 0xFFFFFF00;
			if(!(this->m_unTxtStyle & 0x0002))
				dwWordsColor = this->m_dwWordsColor;
			if (!m_bTip)
			{
				bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
				pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne200" : "ChatChannel00", true);
			}
			else
			{
				bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
				pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChannel10" : "ChatChannel10", true);
			}
		}
		break;
	case _TXTATR_TALK:
		if (0 != strcmp(m_szSender, STRING_SYSTEM))
		{
			bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
			pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne201" : "ChatChannel01", true);
		}
		else
		{
			if(!(this->m_unTxtStyle & 0x0010))
				this->m_dwWordsColor = 0xFFFFFF00;
			if(!(this->m_unTxtStyle & 0x0002))
				dwWordsColor = this->m_dwWordsColor;
			bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
			pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne200" : "ChatChannel00", true);
		}
		break;
	case _TXTATR_YELP:
		pos = ShowColorStr(pos.x, pos.y, dwColorTitle, GameDataSetQuery()->GetStr(STRING_PREFIX_YELP), nScreenWidth, true, pszFont);
		break;
	case _TXTATR_FRIEND:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne204" : "ChatChannel04", true);
		break;
	case _TXTATR_GLOBAL:
		pos = ShowColorStr(pos.x, pos.y, dwColorTitle, GameDataSetQuery()->GetStr(STRING_PREFIX_GLOBAL), nScreenWidth, true, pszFont);
		break;
	case _TXTATR_GM:
		pos = ShowColorStr(pos.x, pos.y, dwColorTitle, GameDataSetQuery()->GetStr(STRING_PREFIX_GM), nScreenWidth, true, pszFont);
		break;
	case _TXTATR_GHOST:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne208" : "ChatChannel08", true);
		break;
	case _TXTATR_LEAVEWORD:
		pos = ShowColorStr(pos.x, pos.y, dwColorTitle, GameDataSetQuery()->GetStr(STRING_PREFIX_LEAVEWORD), nScreenWidth, true, pszFont);
		break;
	case _TXTATR_SERVE:
		pos = ShowColorStr(pos.x, pos.y, dwColorTitle, GameDataSetQuery()->GetStr(STRING_PREFIX_SERVE), nScreenWidth, true, pszFont);
		break;
	case _TXTATR_HORN:
	case _TXTATR_TOPMSG:
		break;
	default:
		bEnglish = (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0);
		pos.x += this->ShowChannelIcon(pos, bEnglish ? "ChatChanne200" : "ChatChannel00", true);
		break;
	}
	if (this->m_unTxtAttribute == _TXTATR_TOPMSG)
	{
		int nRichType = this->GetRichType();
		if (nRichType == 2 || (nRichType == 1 && this->m_unTxtAttribute == _TXTATR_SYSTEM))
		{
			pos = ShowRichText(pos.x, pos.y, nScreenWidth, true, pszFont, dwWordsColor, bFlash);
			CMyBitmap::ShowBlock(nStartX - 2, nStartY - 2, pos.x + 2, nStartY + CMyBitmap::GetFontSize() + 4, 0x7F5A5A5A);
			pos = ShowRichText(nStartX, pos.y, nScreenWidth, true, pszFont, dwWordsColor, bFlash);
		}
		else
		{
			pos = ShowColorStr(pos.x, pos.y, dwWordsColor, this->m_strMsg.c_str(), nScreenWidth, true, pszFont);
			CMyBitmap::ShowBlock(nStartX - 2, nStartY - 2, pos.x + 2, nStartY + CMyBitmap::GetFontSize() + 4, 0x7F5A5A5A);
			pos = ShowColorStr(nStartX, pos.y, dwWordsColor, this->m_strMsg.c_str(), nScreenWidth, true, pszFont);
		}
	}
	else if (this->m_unTxtAttribute == _TXTATR_HORN)
	{
		g_objGameMsg.SetNote(this->m_szSender);
		CMyBitmap::GetFontSize();
		int nScreenW = CMyBitmap::GetScreenWidth();
		pos = ShowColorStr(nStartX, nStartY, 0xFF0000FF, this->m_szSender, nScreenW, bExtra, pszFont);
		pos = ShowColorStr(pos.x, pos.y, 0xFFFFFF00, GameDataSetQuery()->GetStr(STRING_SAY), nScreenW, bExtra, pszFont);
		int nRichType = this->GetRichType();
		if (nRichType == 2 || nRichType == 1)
			pos = ShowRichText(pos.x, pos.y, nScreenW, bExtra, pszFont, 0xFFFFFF00, bFlash);
		else
			pos = ShowColorStr(pos.x, pos.y, 0xFFFFFF00, this->m_strMsg.c_str(), nScreenW, bExtra, pszFont);
		if (this->m_strExtra.size() > 0)
			pos = ShowColorStr(pos.x, pos.y, 0xFFFFFF00, this->m_strExtra.c_str(), nScreenW, bExtra, pszFont);
		CMyBitmap::ShowBlock(nStartX - 2, nStartY - 2, pos.x + 2, nStartY + CMyBitmap::GetFontSize() + 4, 0x7F5A5A5A);
		pos = ShowColorStr(nStartX, nStartY, 0xFF0000FF, this->m_szSender, nScreenW, bExtra, pszFont);
		pos = ShowColorStr(pos.x, pos.y, 0xFFFFFF00, GameDataSetQuery()->GetStr(STRING_SAY), nScreenW, bExtra, pszFont);
		if (nRichType == 2 || nRichType == 1)
			pos = ShowRichText(pos.x, pos.y, nScreenW, bExtra, pszFont, 0xFFFFFF00, bFlash);
		else
			pos = ShowColorStr(pos.x, pos.y, 0xFFFFFF00, this->m_strMsg.c_str(), nScreenW, bExtra, pszFont);
		if (this->m_strExtra.size() > 0)
		{
			DWORD dwExtraColor = 0xFFFF00FF;
			if (this->m_unTxtAttribute == _TXTATR_FAMILY)
				dwExtraColor = 0xFF0000;
			else if (this->m_unTxtAttribute == _TXTATR_HORN)
				dwExtraColor = 0xFFFF008A;
			pos = ShowColorStr(pos.x, pos.y, dwExtraColor, this->m_strExtra.c_str(), nScreenW, bExtra, pszFont);
		}
	}
	else
	{
		if (strlen(this->m_szEmotion)>0)
		{
			char szTemp[_MAX_WORDSSIZE * 2];
			int nIndex=0;
			nIndex = atoi(this->m_szEmotion);
			if(m_unTxtAttribute != _TXTATR_ACTION && m_unTxtAttribute!= _TXTATR_SYSTEM && m_unTxtAttribute != _TXTATR_LEAVEWORD)
				sprintf(szTemp,	RoleDataQuery()->GetTextAction(nIndex),
				this->m_szSender,
				this->m_szReceiver);
			pos = ShowColorStr(pos.x, pos.y, m_dwEmotionColor, szTemp, nScreenWidth, true, pszFont);
		}
		else
		{
			const OBJID idStrSystem=100020;
			if (_TXTATR_ACTION != m_unTxtAttribute &&
					_TXTATR_SYSTEM != m_unTxtAttribute &&
						0 != strcmp(m_szSender, GameDataSetQuery()->GetStr(idStrSystem)) &&
							0 != strcmp(m_szSender, STRING_SYSTEM))
			{
				pos = ShowColorStr(pos.x, pos.y, (0 == strcmp(m_szSender, g_objHero.GetName())) ? 0xFFFFFF00 : 0xFFB9FFC0, m_szSender, nScreenWidth, true, pszFont);
				pos = ShowColorStr(pos.x, pos.y, 0xFFFFFFFF, GameDataSetQuery()->GetStr(STRING_TO), nScreenWidth, true, pszFont);
				pos = ShowColorStr(pos.x, pos.y, (0 == strcmp(m_szReceiver, g_objHero.GetName())) ? 0xFFFFFF00 : 0xFFB9FFC0, m_szReceiver, nScreenWidth, true, pszFont);
				pos = ShowColorStr(pos.x, pos.y, 0xFFFFFFFF, GameDataSetQuery()->GetStr(STRING_SAY), nScreenWidth, true, pszFont);
			}
		}
		if (this->m_bHasIcon)
		{
			pos = this->ShowIcon(pos);
			if (this->m_pIconEffect)
				this->m_pIconEffect->Process();
		}
		DWORD dwColor;
		if (bLink && 0 != strcmp(STRING_SYSTEM, this->m_szSender)
				&& (0 == strcmp(this->m_szSender, g_objHero.GetName()) || 0 == strcmp(this->m_szReceiver, g_objHero.GetName())))
			dwColor = 0xFFFF0000;
		else
			dwColor = dwWordsColor;
		int nRichType = this->GetRichType();
		if (nRichType == 2 || (nRichType == 1 && (this->m_unTxtAttribute == _TXTATR_SYSTEM || (this->m_unTxtAttribute == _TXTATR_NORMAL && this->m_bTip))))
			pos = ShowRichText(pos.x, pos.y, nScreenWidth, true, pszFont, dwColor, bFlash);
		else
			pos = ShowColorStr(pos.x, pos.y, dwColor, this->m_strMsg.c_str(), nScreenWidth, true, pszFont);
		if (this->m_strExtra.size() > 0)
		{
			DWORD dwExtraColor = 0xFFFF00FF;
			if (this->m_unTxtAttribute == _TXTATR_FAMILY)
				dwExtraColor = 0xFF0000;
			else if (this->m_unTxtAttribute == _TXTATR_HORN)
				dwExtraColor = 0xFFFF008A;
			pos = ShowColorStr(pos.x, pos.y, dwExtraColor, this->m_strExtra.c_str(), nScreenWidth, bExtra, pszFont);
		}
	}
	if (this->m_bHasIcon)
		this->ShowIcon(pos);

	CMyPos posMouse;
	::MouseCheck(posMouse.x, posMouse.y);
	OBJID idStrAllUser = 100026;
	if(this->m_unTxtAttribute != _TXTATR_SYSTEM && 0 != strcmp(m_szSender, STRING_SYSTEM) && bCapture)
	{
		if ( 0 == strcmp(g_objHero.GetName(), this->m_szSender) && 0 == strcmp(this->m_szReceiver, GameDataSetQuery()->GetStr(idStrAllUser)))
			return NULL;
		CMySize sizeFont;
		sizeFont.iWidth = this->GetFontWidth();
		sizeFont.iHeight = this->GetFontHeight();

		CMyPos posRectBegin, posRectEnd;
		posRectBegin.x = m_nStartX;
		posRectBegin.y = nStartY;
		posRectEnd.x = m_nStartX + nScreenWidth - 2;
		posRectEnd.y = pos.y+sizeFont.iHeight+1;
		if(posMouse.x > posRectBegin.x && posMouse.y > posRectBegin.y && posMouse.x < posRectEnd.x && posMouse.y < posRectEnd.y)
		{
			static DWORD dwFrame = 0;
			dwFrame ++;
			DWORD dwCurrentFrame = dwFrame%31;
			DWORD dwR, dwG, dwB;
			if(dwCurrentFrame <= 15)
			{
				dwR = 0x11*dwCurrentFrame;
				dwG = 0x11*dwCurrentFrame;
				dwB = 0xff - 0x11*dwCurrentFrame;
			}
			else
			{
				dwR = 0xff - 0x11*(31-dwCurrentFrame);
				dwG = 0xff - 0x11*(31-dwCurrentFrame);
				dwB = 0x11*(31-dwCurrentFrame);
			}
			DWORD dwColor = 0xff000000 + (dwR << 16) + (dwG << 8) + dwB;

			CMyBitmap::ShowRect(posRectBegin.x, posRectBegin.y, posRectEnd.x, posRectEnd.y, dwColor);
			if ( 0 != strcmp(g_objHero.GetName(), this->m_szSender) )
				return this->m_szSender;
			else
				return this->m_szReceiver ;
		}
	}

	return NULL;

}
int CGameMsgUnit::GetLines(int nStartX, int nScreenWidth, int nFontWidth, int nFontHeight)
{
	BOOL bShowIcon = m_bShowIcon;
	m_bShowIcon = false;
	this->Show(nStartX, 0, false, nScreenWidth, true, nFontWidth, nFontHeight, NULL, false);
	int nLines = m_nLines;
	m_bShowIcon = bShowIcon;
	return nLines;
}
int CGameMsgUnit::GetStrLenInWidth(const char* pszString, int nWidth)
{
	int nLen = strlen(pszString);
	int nTotal = 0;
	int i = 0;
	for (; i < nLen && nTotal < nWidth; i++)
	{
		if (pszString[i] == '#' && i + 2 < nLen
				&& pszString[i + 1] >= '0' && pszString[i + 1] <= '9'
				&& pszString[i + 2] >= '0' && pszString[i + 2] <= '9')
		{
			i += 2;
			nTotal += 24;
		}
		else if (::IsDBCSLeadByte((BYTE)pszString[i]))
		{
			nTotal += this->GetFontHeight();
			i++;
		}
		else
		{
			nTotal += (int)((this->GetFontHeight() + 1.0f) * 0.5f);
		}
	}
	return i;
}
int CGameMsgUnit::GetRichType(void)
{
	if (m_dequeText.size() == 0)
	{
		if (m_strMsg.size() > 5
				&& strstr(m_strMsg.c_str(), "[/")
				&& strchr(m_strMsg.c_str(), ']'))
		{
			this->ParseRichText();
			m_nRichType = 2;
			return 2;
		}
		if (m_strMsg.size() > 3
				&& m_strMsg[0] == '<'
				&& m_strMsg[1] == '/'
				&& strchr(m_strMsg.c_str(), '>'))
		{
			this->ParseRichText();
			m_nRichType = 1;
			return 1;
		}
	}
	return m_nRichType;
}
BOOL CGameMsgUnit::ParseRichText(void)
{
	if (m_strMsg.size() > 3
			&& m_strMsg[0] == '<'
			&& m_strMsg[1] == '/'
			&& strchr(m_strMsg.c_str(), '>'))
	{
		m_dequeText.clear();

		MSGTEXT_INFO info = { "", 0, false };

		const char* pszBegin = strstr(m_strMsg.c_str(), "</");
		char szText[1024] = "";
		if (pszBegin)
		{
			do
			{
				const char* pszEnd = strstr(pszBegin, ">");
				if (!pszEnd)
				{
					info.strText = pszBegin;
					m_dequeText.push_back(info);
					break;
				}
				char szColor[256] = "";
				SafeStrncpy(szColor, 256, pszBegin + strlen("</"), pszEnd - pszBegin - 2);
				sscanf(szColor, "%x", &info.dwColor);
				SafeStrcpy(szText, 1024, pszEnd + 1);
				char* pszNext = strstr(szText, "</");
				if (pszNext)
					*pszNext = '\0';
				info.strText = szText;
				pszBegin = strstr(pszEnd + 1, "</");
				m_dequeText.push_back(info);
			}
			while (pszBegin);
		}

		for (UINT i = 0; i < m_dequeText.size(); i++)
		{
			const char* pszLeft = strchr(m_dequeText[i].strText.c_str(), '[');
			if (!pszLeft)
				continue;
			char szShow[256] = "";
			SafeStrcpy(szShow, 256, m_dequeText[i].strText.c_str());
			const char* pszRight = strchr(pszLeft, ']');
			if (!pszRight)
				continue;
			int nData0 = 0, nData1 = 0;
			szShow[1] = '\0';
			if (2 != sscanf(pszLeft, "[/%d/%d=", &nData0, &nData1))
				continue;
			const char* pszEqual = strchr(pszLeft, '=');
			if (pszEqual)
			{
				int nLen = pszRight - pszEqual + 1;
				if (nLen <= 0)
					continue;
				m_dequeText[i].bLink = true;
				MSG_EXTRAINFO infoLink = { 0 };
				infoLink.dwData[0] = nData0;
				infoLink.dwData[1] = nData1;
				infoLink.dwData[2] = 0;
				infoLink.dwData[3] = nLen;
				char szName[256] = "";
				SafeStrncpy(szName, 256, pszEqual + 1, nLen - 1);
				infoLink.strData = szName;
				m_dequeLink.push_back(infoLink);
				SafeStrcat(szShow, 256, pszEqual + 1);
			}
			else
			{
				SafeStrcpy(szShow, 256, pszLeft);
			}
			m_dequeText[i].strText = szShow;
		}
		return true;
	}
	return false;
}
CMyPos CGameMsgUnit::ShowRichText(int nPosX, int nPosY, int nScreenWidth, BOOL bUnused, const char* pszFont, DWORD dwColor, BOOL bColor)
{
	CMyPos pos;
	pos.x = nPosX;
	pos.y = nPosY;
	UINT nLink = 0;
	for (UINT i = 0; i < m_dequeText.size(); i++)
	{
		DWORD dwPieceColor = m_dequeText[i].dwColor;
		if (bColor)
			dwPieceColor = dwColor;
		const char* pszText = m_dequeText[i].strText.c_str();
		if (m_dequeText[i].bLink
				&& strchr(pszText, '[')
				&& strchr(pszText, ']')
				&& nLink < m_dequeLink.size())
		{
			int nMouseX, nMouseY;
			::MouseCheck(nMouseX, nMouseY);
			int nLineX1 = this->GetFontWidth() * m_dequeLink[nLink].dwData[2] + pos.x;
			int nLineX2 = this->GetFontWidth() * m_dequeLink[nLink].dwData[3] + pos.x;
			int nLineY = this->GetFontHeight() + pos.y;
			if (m_bShowIcon)
			{
				if (nMouseX > nLineX1 && nMouseX < nLineX2 && nMouseY > pos.y && nMouseY < nLineY)
				{
					CMyBitmap::ShowLine(nLineX1, nLineY, nLineX2, nLineY, 0xFFFFFFFF);
					g_objGameMsg.SetExtraInfo(&m_dequeLink[nLink]);
				}
				else
				{
					CMyBitmap::ShowLine(nLineX1, nLineY, nLineX2, nLineY, 0xFF4040DC);
				}
			}
			nLink++;
		}
		pos = this->ShowColorStr(pos.x, pos.y, dwPieceColor, m_dequeText[i].strText.c_str(), nScreenWidth, bUnused, pszFont);
	}
	return pos;
}
CMyPos CGameMsgUnit::ShowColorStr(int nPosX, int nPosY
								, DWORD dwColor, const char* pszString, int nScreenWidth, BOOL bUnused, const char* pszFont)
{
	CMyPos posReturn;
	posReturn.x = nPosX;
	posReturn.y = nPosY;

	if (!pszString || strlen(pszString) < 1)
		return posReturn;

	const char* buf = pszString;
	while(true)
	{
		int nLineLen = this->GetStrLenInWidth(buf, nScreenWidth - m_sizeFont.iWidth * 2 - posReturn.x);
		if (nLineLen <= 0)
		{
			posReturn.x = m_nStartX;
			posReturn.y += m_sizeFont.iHeight + 6;
			m_nLines++;
			continue;
		}

		int nStrLen = strlen(buf);
		if (nLineLen >= nStrLen)
		{
			int nIconSize = 32;
			if (::TimeGet() > m_dwBeginTime + 1000)
				nIconSize = 22;
			::ShowEmotionText(posReturn.x+1, posReturn.y+1, FONT_EDGE_COLOR, buf, NULL, nIconSize, nIconSize, pszFont, this->GetFontHeight(), m_bShowIcon);
			posReturn.x += ::ShowEmotionText(posReturn.x, posReturn.y, dwColor, buf, GameDataSetQuery()->QueryInterface(0), nIconSize, nIconSize, pszFont, this->GetFontHeight(), m_bShowIcon);
			break;
		}

		if (CMyBitmap::IsDBCSLeadByte(buf, nLineLen - 1))
			nLineLen --;

		if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
		{
			for ( int i = nLineLen - 1; i >= 0; i-- )
			{
				if ( buf[i] == ' ' )
				{
					nLineLen -= nLineLen - i - 1;
					break;
				}
			}
		}
		char szFace[3] = "";
		strncpy(szFace, buf + nLineLen-1, 3);
		if (szFace[0] == '#'
			&& (szFace[1] >= '0' && szFace[1] <= '9')
			&&(szFace[1] >= '0' && szFace[1] <= '9'))
		{
			nLineLen = nLineLen - 1;
		}
		strncpy(szFace, buf + nLineLen-2, 3);
		if (szFace[0] == '#'
			&& (szFace[1] >= '0' && szFace[1] <= '9')
			&&(szFace[1] >= '0' && szFace[1] <= '9'))
		{
			nLineLen = nLineLen - 2;
		}
		char szMsg[2048] = "";
		strncpy(szMsg, buf, nLineLen);

		int nIconSize = 32;
		if (::TimeGet() > m_dwBeginTime + 1000)
			nIconSize = 22;
		if (m_bShowIcon)
		{
			::ShowEmotionText(posReturn.x+1, posReturn.y+1, FONT_EDGE_COLOR, szMsg, NULL, nIconSize, nIconSize, pszFont, this->GetFontHeight(), 1);
			::ShowEmotionText(posReturn.x, posReturn.y, dwColor, szMsg, GameDataSetQuery()->QueryInterface(0), nIconSize, nIconSize, pszFont, this->GetFontHeight(), 1);
		}

		buf += nLineLen;
		posReturn.x = m_nStartX;
		posReturn.y += m_sizeFont.iHeight + 6;
		m_nLines++;
	}

	return posReturn;


}
BOOL CGameMsgUnit::GetText(char* pszText, BOOL bTimes)
{
	if(pszText == NULL)
		return false;
	char szTemp[_MAX_WORDSSIZE * 2]="";
	if (strlen(this->m_szEmotion)>0)
	{
		int nIndex = 0;
		nIndex = atoi(this->m_szEmotion);
		if(m_unTxtAttribute != _TXTATR_ACTION && m_unTxtAttribute!= _TXTATR_SYSTEM && m_unTxtAttribute != _TXTATR_LEAVEWORD)
			sprintf(szTemp,	RoleDataQuery()->GetTextAction(nIndex),
			this->m_szSender,
			this->m_szReceiver);
	}
	else
	{
		switch(m_unTxtAttribute)
		{
		case _TXTATR_SYSTEM:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_SYSTEM));
			break;
		case _TXTATR_ACTION:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_ACTION));
			break;
		case _TXTATR_PRIVATE:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_WHISPER));
			break;
		case _TXTATR_TEAM:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_TEAM));
			break;
		case _TXTATR_SYNDICATE:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_CLAN));
			break;
		case _TXTATR_FAMILY:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_FAMILY));
			break;
		case _TXTATR_NORMAL:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_TALK));
			break;
		case _TXTATR_TALK:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_TALK));
			break;
		case _TXTATR_YELP:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_YELP));
			break;
		case _TXTATR_FRIEND:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_FRIEND));
			break;
		case _TXTATR_GLOBAL:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_GLOBAL));
			break;
		case _TXTATR_GM:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_GM));
		break;
		case _TXTATR_GHOST:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_GHOST));
			break;
		case _TXTATR_LEAVEWORD:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_LEAVEWORD));
			break;
		case _TXTATR_SERVE:
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_SERVE));
			break ;

		default:
			this->m_unTxtAttribute = _TXTATR_SYSTEM;
			strcpy(szTemp, GameDataSetQuery()->GetStr(STRING_PREFIX_SYSTEM));
			break;
		}
		if(m_unTxtAttribute != _TXTATR_ACTION && m_unTxtAttribute!= _TXTATR_SYSTEM)
		{
			if (0 == strcmp(this->m_szSender, g_objHero.GetName()))
				sprintf(szTemp, "%s%s%s%s%s",
					szTemp,
					this->m_szSender,
					GameDataSetQuery()->GetStr(STRING_TO),
					this->m_szReceiver,
					GameDataSetQuery()->GetStr(STRING_SAY));
			else
				sprintf(szTemp, "%s%s%s%s%s",
					szTemp,
					this->m_szSender,
					GameDataSetQuery()->GetStr(STRING_TO),
					this->m_szReceiver,
					GameDataSetQuery()->GetStr(STRING_SAY));
		}
	}

	sprintf(szTemp, "%s%s", szTemp, this->m_strMsg.c_str());
	szTemp[_MAX_WORDSSIZE - 1] = '\0' ;
	strcpy(pszText, szTemp);
	if ( bTimes )
	{
		GetDateTimeStr(m_dwTime, szTemp);
		sprintf(pszText, "%s%s", pszText, szTemp);
	}
	return true;
}
CGameMsg::CGameMsg()
{
	memset(m_infoExtra.dwData, 0, sizeof(m_infoExtra.dwData));
	m_setMsg.SetMaxMsg(2048);
	m_dwTime	= 0;
	m_bChannelTalk			=	true;
	m_bChannelSyndicate		=	true;
	m_bChannelFriend		=	true;
	m_bChannelTeam			=	true;
	m_bChannelAction        =   true;
	m_bChannelServe			=   true;
	m_bChannelPrivateExceptFriend	=	true;
	m_bChannelPrivateFriend			=	true;
	strcpy(m_szCaptureName, "");

	m_colorChannelTalk			=	0xffffffff;
	m_colorChannelSyndicate		=	0xffffff00;
	m_colorChannelFriend		=	0xffffff00;
	m_colorChannelTeam			=	0xffffff00;
	m_colorChannelPrivate		=	0xffffff00;
	m_colorChannelAction		=	0xffffff00;
	m_colorChannelServe			=	0xffff0000;

	m_usCurShowChannel = _TXTATR_NORMAL ;

	m_nMaxMsgLine[0] = 128 ;
	m_nMaxMsgLine[1] = 16 ;
	m_nMaxMsgLine[2] = 128 ;
	m_nMaxMsgLine[3] = 128 ;
	m_nMaxMsgLine[4] = 3 ;
	m_nMaxMsgLine[5] = 16 ;
	m_nMaxMsgLine[6] = 128 ;
	m_nMaxMsgLine[7] = 16 ;
	m_nMaxMsgLine[8] = 128 ;
	m_nMaxMsgLine[9] = 16 ;
	m_nMaxMsgLine[10] = 1 ;
	m_nMaxMsgLine[11] = 16 ;
	m_nMaxMsgLine[12] = 16 ;
	m_nMaxMsgLine[13] = 20 ;

	m_nLastShowLineIndex[0] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[1] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[2] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[3] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[4] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[5] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[6] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[7] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[8] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[9] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[10] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[11] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[12] = LAST_SHOWLINE_INDEX ;
	m_nLastShowLineIndex[13] = LAST_SHOWLINE_INDEX ;

	m_nNorAreaAmount = 0 ;
	m_NorAreaShowPos.x = 0;
	m_NorAreaShowPos.y = 0;
	m_nNorAreaWidth = 0 ;
	m_nSysAreaAmount = 0 ;
	m_SysAreaShowPos.x = 2;
	m_SysAreaShowPos.y = MSGFONT_HEIGHT * m_nMaxMsgLine[4] + 108;
	m_nSysAreaWidth = 0 ;
	m_nManAreaAmount = 0 ;
	m_ManAreaShowPos.x = 100;
	m_ManAreaShowPos.y = (CMyBitmap::GetScreenHeight() - MSGFONT_HEIGHT - 130) / 2;
	m_nManAreaWidth = 0 ;
	m_nShowOffset = 0;

	m_dequeShowAll.clear();
	m_dequeShowMy.clear();
	m_dequeShowTalk.clear();
	m_dequeShowSystem.clear();
	m_dequeHornMsg.clear();
	m_nMaxShowLine = 20;
	memset(m_szHoverName, 0, sizeof(m_szHoverName));
	memset(m_szWarning, 0, sizeof(m_szWarning));
	m_usHoverChannel = _TXTATR_TALK;
	m_nShowOffsetX = 0;
	m_pTopMsg = NULL;
	RoleDataQueryEx()->GetCompatible("10000", &m_nCompatible10000);
	m_strNote = "";
}
CGameMsg::~CGameMsg()
{
	this->ClearMsg(true);
	this->DestroyBlackName();
	this->DestroyLeaveWord();
	this->DestroyWhisper();
}
void CGameMsg::Show(BOOL bCapture, BOOL bSystem)
{
#ifdef _ANALYSIS_ON
	DWORD dwTimeBegin = ::TimeGet();
#endif

	int nScrWidth, nScrHeight;
	CMyBitmap::GetScreenSize(nScrWidth, nScrHeight);

	int nFontWidth, nFontHeight;
	nFontHeight	= MSGFONT_HEIGHT;
	nFontWidth	= MSGFONT_WIDTH;

	int i;
	CMyPos pos;

	if ( bSystem )
	{
		MSGAREA_INFO* pInfo = this->GetAreaInfo(1);
		MSGAREA_INFO info;
		if (!pInfo)
		{
			info.pos.x = 2;
			info.pos.y = 150;
			info.wArea = 1;
			info.strFont = GameDataSetQuery()->GetStr(FONT_NAME);
			info.wFontWidth = MSGFONT_WIDTH;
			info.wFontHeight = MSGFONT_HEIGHT;
			pInfo = &info;
		}
		pos.x = m_SysAreaShowPos.x;
		pos.y = m_SysAreaShowPos.y;
		if (pInfo)
		{
			pos.x = pInfo->pos.x;
			pos.y = pInfo->pos.y;
			nFontHeight = pInfo->wFontHeight;
			nFontWidth = pInfo->wFontWidth;
		}
		pos.y += m_nShowOffsetX;
		for ( i = m_nSysAreaAmount - 1; i >= 0; i-- )
		{
			CGameMsgUnit* pMsg = m_dequeMsg[m_nSysAreaShowIndex[i * 2]][m_nSysAreaShowIndex[i * 2 + 1]] ;
			if( pMsg )
			{
				if ( ::TimeGet() > pMsg->m_dwBeginTime + 15 * 1000 )
				{
					m_dequeMsg[m_nSysAreaShowIndex[i * 2]].erase ( m_dequeMsg[m_nSysAreaShowIndex[i * 2]].begin() + i ) ;
					SAFE_DELETE(pMsg);
					m_nSysAreaAmount-- ;

					for ( int j = i;  j < m_nSysAreaAmount; j++ )
					{
						m_nSysAreaShowIndex[j * 2] = m_nSysAreaShowIndex[( j + 1 ) * 2]  ;
						m_nSysAreaShowIndex[j * 2 + 1] = m_nSysAreaShowIndex[( j + 1 ) * 2 + 1]  ;

						m_nSysAreaShowIndex[j * 2 + 1]-- ;
					}

					break;
				}

				int nLines = pMsg->GetLines(pos.x, CMyBitmap::GetScreenWidth(), nFontWidth, nFontHeight);
				pos.y = pos.y - (nFontHeight+2) * nLines;
				pMsg->Show(pos.x, pos.y, false, CMyBitmap::GetScreenWidth(), true, nFontWidth, nFontHeight, pInfo->strFont.c_str(), false);
			}
		}

		pos.x = m_ManAreaShowPos.x;
		pos.y = m_ManAreaShowPos.y;
		for ( i = m_nManAreaAmount - 1; i >= 0; i-- )
		{
			CGameMsgUnit* pMsg = m_dequeMsg[m_nManAreaShowIndex[i * 2]][m_nManAreaShowIndex[i * 2 + 1]] ;
			if ( pMsg )
			{
				if ( ::TimeGet() > pMsg->m_dwBeginTime + 15 * 1000 )
				{
					m_dequeMsg[m_nManAreaShowIndex[i * 2]].erase ( m_dequeMsg[m_nManAreaShowIndex[i * 2]].begin() + i ) ;
					SAFE_DELETE(pMsg);
					m_nManAreaAmount-- ;

					for ( int j = i;  j < m_nManAreaAmount; j++ )
					{


						m_nManAreaShowIndex[j * 2] = m_nManAreaShowIndex[( j + 1 ) * 2]  ;
						m_nManAreaShowIndex[j * 2 + 1] = m_nManAreaShowIndex[( j + 1 ) * 2 + 1]  ;
						m_nManAreaShowIndex[j * 2 + 1]-- ;
					}
					break;
				}

				int nLines = pMsg->GetLines(pos.x, CMyBitmap::GetScreenWidth(), nFontWidth, nFontHeight);
				pos.y = pos.y - (nFontHeight+2) * nLines;
				pMsg->Show(pos.x, pos.y, false, CMyBitmap::GetScreenWidth(), true, nFontWidth, nFontHeight, pInfo->strFont.c_str(), false);
			}
		}
	}
	else
	{
		int nTotalLines = 0;
		pos.x = m_NorAreaShowPos.x;
		pos.y = m_NorAreaShowPos.y;
		MSGAREA_INFO* pInfo = this->GetAreaInfo(2);
		MSGAREA_INFO info;
		if (!pInfo)
		{
			info.pos.x = 20;
			info.pos.y = 620;
			info.strFont = GameDataSetQuery()->GetStr(FONT_NAME);
			info.wFontWidth = MSGFONT_WIDTH;
			info.wFontHeight = MSGFONT_HEIGHT;
			info.wArea = 2;
			pInfo = &info;
		}
		if (pInfo)
		{
			pos.x = pInfo->pos.x;
			pos.y = pInfo->pos.y;
			nFontHeight = pInfo->wFontHeight;
			nFontWidth = pInfo->wFontWidth;
		}
		BOOL bGetCapturename = false;
		m_nShowExtraLines = 0;
		for (int j = 0; j < m_nNorAreaAmount; j++)
		{
			CGameMsgUnit* pMsg = NULL;
			switch (m_usCurShowChannel)
			{
			case _TXTATR_PRIVATE:
			case _TXTATR_TEAM:
			case _TXTATR_SYNDICATE:
			case _TXTATR_FRIEND:
				{
					DEQUE_MSGUNIT& dequeMsg = m_dequeMsg[m_usCurShowChannel - _TXTATR_NORMAL - 1];
					int nLast = (int)dequeMsg.size() - 1;
					int nPlace = nLast - m_nShowOffset - j;
					if (nPlace >= 0 && nLast >= 0 && m_nShowOffset >= 0)
						pMsg = dequeMsg[nPlace];
				}
				break;
			case _TXTATR_SYSTEM:
			case _TXTATR_TALK:
			case _TXTATR_MY:
			default:
				{
					DEQUE_SHOWINDEX* pView = &m_dequeShowAll;
					if (m_usCurShowChannel == _TXTATR_SYSTEM)
						pView = &m_dequeShowSystem;
					else if (m_usCurShowChannel == _TXTATR_TALK)
						pView = &m_dequeShowTalk;
					else if (m_usCurShowChannel == _TXTATR_MY)
						pView = &m_dequeShowMy;
					int nLast = (int)pView->size() - 1;
					if (nLast - m_nShowOffset - j >= 0 && nLast >= 0 && m_nShowOffset >= 0)
					{
						DEQUE_SHOWINDEX::reverse_iterator it = pView->rbegin();
						for (int n = 0; n < m_nShowOffset + j && it != pView->rend(); n++)
							++it;
						if (it != pView->rend())
						{
							int nDeque = *it / 10000;
							DWORD dwIndex = *it % 10000;
							if (nDeque < 14 && dwIndex < m_dequeMsg[nDeque].size())
								pMsg = m_dequeMsg[nDeque][dwIndex];
						}
					}
				}
				break;
			}
			if ( pMsg && (this->GetChannelStatus(pMsg->m_unTxtAttribute) || m_usCurShowChannel == _TXTATR_MY))
			{
				int nLines = pMsg->GetLines( pos.x, m_nNorAreaWidth, nFontWidth, nFontHeight );

				m_nShowExtraLines += nLines - 1;
				nTotalLines += nLines;

				if (nTotalLines > m_nMaxLine)
				{
					break;
				}

				pos.y = pos.y - (nFontHeight+6) * nLines;
				char* pszName = pMsg->Show(pos.x, pos.y, bCapture, m_nNorAreaWidth, true, nFontWidth, nFontHeight, pInfo->strFont.c_str(), m_usCurShowChannel == _TXTATR_NORMAL);
				if(pszName)
				{
					strcpy(m_szCaptureName, pszName);
					bGetCapturename = true;
				}
			}
		}
		pos.x += 28;
		this->ShowHornMsg(pos.x, this->GetNorAeroTop() - (pInfo->wFontHeight * 2 + 12), bCapture, &bGetCapturename);
		this->ShowTopMsg(pos.x, this->GetNorAeroTop() - (pInfo->wFontHeight + 6) * 3);
		if(bCapture)
		{
			int nPosY = this->GetNorAeroTop() - (pInfo->wFontHeight + 6);
			CMyBitmap::ShowString(pos.x, nPosY-1, 0xff000000, GameDataSetQuery()->GetStr(STRING_CAPTURE_PROMPT),(char*)GameDataSetQuery()->GetStr(FONT_NAME),MSGFONT_HEIGHT, false);
			CMyBitmap::ShowString(pos.x-1, nPosY-2, 0xffffff00, GameDataSetQuery()->GetStr(STRING_CAPTURE_PROMPT),(char*)GameDataSetQuery()->GetStr(FONT_NAME),MSGFONT_HEIGHT, false);
		}
		if(!bGetCapturename)
		strcpy(m_szCaptureName, "");
	}

	m_dwTime++;
#ifdef _ANALYSIS_ON
	g_dwTxtMsgTimeCost += ::TimeGet() - dwTimeBegin;
#endif
}
CGameMsgUnit* CGameMsg::GetShowMsg(int nIndex)
{
	switch (m_usCurShowChannel)
	{
	case _TXTATR_PRIVATE:
	case _TXTATR_TEAM:
	case _TXTATR_SYNDICATE:
	case _TXTATR_FRIEND:
		{
			DEQUE_MSGUNIT& dequeMsg = m_dequeMsg[m_usCurShowChannel - _TXTATR_NORMAL - 1];
			int nLast = (int)dequeMsg.size() - 1;
			int nPlace = nLast - m_nShowOffset - nIndex;
			if (nPlace >= 0 && nLast >= 0)
				return dequeMsg[nPlace];
		}
		break;
	case _TXTATR_SYSTEM:
	case _TXTATR_TALK:
	case _TXTATR_MY:
	default:
		{
			DEQUE_SHOWINDEX* pView = &m_dequeShowAll;
			if (m_usCurShowChannel == _TXTATR_SYSTEM)
				pView = &m_dequeShowSystem;
			else if (m_usCurShowChannel == _TXTATR_TALK)
				pView = &m_dequeShowTalk;
			else if (m_usCurShowChannel == _TXTATR_MY)
				pView = &m_dequeShowMy;
			if ((int)pView->size() - nIndex - m_nShowOffset - 1 >= 0)
			{
				DEQUE_SHOWINDEX::reverse_iterator it = pView->rbegin();
				for (int n = 0; n < nIndex + m_nShowOffset && it != pView->rend(); n++)
					++it;
				if (it == pView->rend())
					it = DEQUE_SHOWINDEX::reverse_iterator(pView->begin() + 1);
				DWORD dwPlace = *it;
				return m_dequeMsg[dwPlace / 10000][dwPlace % 10000];
			}
		}
		break;
	}
	return NULL;
}
void CGameMsg::ShowHornMsg(int nPosX, int nPosY, BOOL bCapture, BOOL* pbCaptured)
{
	CGameMsgUnit* pUnit = NULL;
	if (m_dequeHornMsg.size() > 0)
		pUnit = m_dequeHornMsg[0];
	this->SetQueryPos(0, nPosX, nPosY);
	if (g_objHero.QueryNobility()->GetDataD8())
		return;
	if (pUnit)
	{
		char* pszName = pUnit->Show(nPosX, nPosY, bCapture, m_nNorAreaWidth, false, MSGFONT_WIDTH, MSGFONT_HEIGHT, NULL, false);
		if (pszName)
		{
			strcpy(m_szCaptureName, pszName);
			*pbCaptured = true;
		}
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni(CHANNEL_ANI_FILE, "ad_query", EXIGENCE_IMMEDIATE, 30000);
	if (pAni)
		pAni->Show(0, 0, nPosY, 0, 0);
}
void CGameMsg::ShowTopMsg(int nPosX, int nPosY)
{
	if (!m_nCompatible10000)
		return;
	this->SetQueryPos(1, nPosX, nPosY);
	if (m_pTopMsg)
		m_pTopMsg->Show(nPosX, nPosY, false, m_nNorAreaWidth, false, MSGFONT_WIDTH, MSGFONT_HEIGHT, NULL, false);
	IAni* pAni = GameDataSetQuery()->GetDataAni(CHANNEL_ANI_FILE, "ad_query", EXIGENCE_IMMEDIATE, 30000);
	if (pAni)
		pAni->Show(0, 0, nPosY - 2, 0, 0);
	pAni = GameDataSetQuery()->GetDataAni(CHANNEL_ANI_FILE, "News_CopyBtn", EXIGENCE_IMMEDIATE, 30000);
	if (pAni)
		pAni->Show(0, 25, nPosY - 2, 0, 0);
}
void CGameMsg::SetTopMsg(BOOL bKeep)
{
	if (!bKeep)
	{
		if (m_pTopMsg)
			delete m_pTopMsg;
		m_pTopMsg = NULL;
	}
}
MSGAREA_INFO* CGameMsg::GetAreaInfo(WORD wArea)
{
	for (VECTOR_MSGAREAINFO::iterator it = m_setAreaInfo.begin(); it != m_setAreaInfo.end(); it++)
	{
		if (it->wArea == wArea)
			return &(*it);
	}
	return NULL;
}
void CGameMsg::SetQueryPos(int nIndex, int nPosX, int nPosY)
{
	if (nIndex > -1 && nIndex < 2)
	{
		m_posQuery[nIndex].x = nPosX;
		m_posQuery[nIndex].y = nPosY;
	}
}
CMyPos CGameMsg::GetQueryPos(int nIndex)
{
	if (nIndex > -1 && nIndex < 2)
		return m_posQuery[nIndex];
	CMyPos posNone;
	posNone.x = 0;
	return posNone;
}
int CGameMsg::GetNorAeroTop()
{
	MSGAREA_INFO* pInfo = this->GetAreaInfo(2);
	int ntopy = m_NorAreaShowPos.y - (MSGFONT_HEIGHT +6) * m_nMaxLine;
	if (pInfo)
		ntopy = m_NorAreaShowPos.y - (pInfo->wFontHeight + 6) * m_nMaxLine;
	return ntopy;
}
typedef CHero::ListRecord HORNMSG_RECORD;
BOOL CGameMsg::AddMsg ( const char *pszSender,
					    char *pszReceiver,
						char *pszEmotion,
						char *pszMsg,
						DWORD dwWordsColor,
						unsigned short unTxtStyle,
						unsigned short unTxtAttribute,
						DWORD dwTime,
						bool bForce)
{
	if ( ( strlen( pszSender ) == 0 ) ||
			( !pszMsg || _MAX_WORDSSIZE < strlen( pszMsg ) ) ||
				( !pszSender || _MAX_NAMESIZE < strlen( pszSender ) ) ||
					( !pszReceiver || _MAX_NAMESIZE < strlen( pszReceiver ) ) ||
						( pszEmotion && _MAX_EMOTIONSIZE < strlen( pszEmotion ) ) )
		return false;

	if ( ( unTxtAttribute < _TXTATR_NORMAL || unTxtAttribute > _TXTATR_SERVE ) && unTxtAttribute != _TXTATR_LEAVEWORD
			&& unTxtAttribute != _TXTATR_HORN && unTxtAttribute != _TXTATR_NORMAL + 16 )
	{
		return false ;
	}
	char* pszLink = strstr(pszMsg, "HYLINK=");
	char szLinkMsg[1024];
	if (pszLink)
	{
		char szPrefix[100 + 512] = {0};
		strncpy(szPrefix, pszMsg, pszLink - pszMsg);
		int nIndex = m_setText68.size();
		sprintf(szLinkMsg, GameDataSetQuery()->GetStr(143361), 3, nIndex, szPrefix);
		pszMsg = szLinkMsg;
		char szLinkData[256];
		strcpy(szLinkData, pszLink + strlen("HYLINK="));
		for (UINT i = 0; i < strlen(szLinkData); i++)
			szLinkData[i] ^= 0x9A;
		m_setText68.push_back(string(szLinkData));
	}

	if (!g_objHero.IsGhost() && unTxtAttribute == _TXTATR_GHOST)
		return false;
	BOOL bHasTail = CGameMsgUnit::HasIconTail(pszMsg);
	if ( unTxtAttribute == _TXTATR_SYSTEM )
	{
		for (int i = m_nSysAreaAmount - 1; i >= 0; i-- )
		{
			CGameMsgUnit* pMsg = m_dequeMsg[m_nSysAreaShowIndex[i * 2]][m_nSysAreaShowIndex[i * 2 + 1]] ;
			if( pMsg )
			{
				if ( pMsg->m_strMsg == pszMsg )
				{
					pMsg->m_dwBeginTime = ::TimeGet();
					pMsg->m_unTxtStyle |= 0x0002;
					return true;
				}
			}
		}
	}
	else if ( !bForce && unTxtAttribute != _TXTATR_GM && unTxtAttribute != _TXTATR_HORN )
	{
		for (int i = 0; i < m_nMaxLine; i++)
		{
			CGameMsgUnit* pMsg = this->GetShowMsg(i);
			if (pMsg && bHasTail == pMsg->m_bHasIcon)
			{
				if (unTxtAttribute == _TXTATR_NORMAL)
				{
					if (pMsg->m_strMsg == pszMsg)
					{
						pMsg->m_dwBeginTime = ::TimeGet();
						pMsg->m_unTxtStyle |= 0x0002;
						return true;
					}
				}
				else
				{
					int nLen = strlen(pszMsg);
					if (nLen >= 3 && bHasTail)
					{
						char szIcon[3];
						szIcon[0] = pszMsg[nLen - 2];
						szIcon[1] = pszMsg[nLen - 1];
						szIcon[2] = '\0';
						if (atoi(szIcon) != (int)pMsg->m_idIcon)
							continue;
						nLen -= 3;
					}
					if (0 == strncmp(pMsg->m_strMsg.c_str(), pszMsg, nLen)
						&& 0 == strcmp(pMsg->m_szReceiver, pszReceiver)
						&& 0 == strcmp(pMsg->m_szSender, pszSender)
						&& pMsg->m_unTxtAttribute == unTxtAttribute)
					{
						pMsg->m_dwBeginTime = ::TimeGet();
						pMsg->m_unTxtStyle |= 0x0002;
						return true;
					}
				}
			}
		}
	}

	CGameMsgUnit* pNewMsg = new (std::nothrow) CGameMsgUnit;
	if(!pNewMsg)
		return false;

	if (pNewMsg->SetIcon(pszMsg))
		pszMsg[strlen(pszMsg) - 3] = '\0';

	char szTemp[_MAX_WORDSSIZE * 2];
	strcpy(szTemp, pszMsg);
	if(_TXTATR_ACTION == unTxtAttribute)
		sprintf(szTemp, pszMsg, pszSender, pszReceiver);

	pNewMsg->m_strMsg = szTemp;
	strcpy(pNewMsg->m_szSender, pszSender);
	if (strcmp(pszReceiver,STRING_ALL_USERS) == 0)
		strcpy(pNewMsg->m_szReceiver, GameDataSetQuery()->GetStr(STR_ALLUSERS));
	else
		strcpy(pNewMsg->m_szReceiver, pszReceiver);

	if (pszEmotion)
		strcpy(pNewMsg->m_szEmotion, pszEmotion);

	g_objGameMsg.GetChannelColor(unTxtAttribute, pNewMsg->m_dwWordsColor);
	pNewMsg->m_unTxtStyle	= unTxtStyle;
	if (unTxtAttribute == _TXTATR_GM)
		pNewMsg->m_dwWordsColor = dwWordsColor;
	pNewMsg->m_unTxtAttribute = unTxtAttribute;
	pNewMsg->m_dwTime		= dwTime;
	pNewMsg->m_dwBeginTime	= ::TimeGet();
	pNewMsg->m_nStartX		= 0;
	pNewMsg->m_nDragStep	= 0;
	pNewMsg->m_nQuakeFlag	= 1;
	pNewMsg->m_bSuper		= false;

	if (unTxtAttribute != _TXTATR_HORN)
		m_objChatLog.Log ( pNewMsg ) ;
	if ( pNewMsg->m_unTxtAttribute == _TXTATR_LEAVEWORD )
	{
		if ( strcmp( pszSender, g_objHero.GetName() ) == 0 )
		{
			delete pNewMsg;
			return false ;
		}
		else
		{
			if (g_objHero.GetFriendByName(pszSender, 0) || g_objHero.GetFriendByName(pszSender, 1))
			{
				m_dequeLeaveMsg.push_back( pNewMsg ) ;
				return true;
			}
			if (g_objHero.GetContactByName(pszSender))
			{
				m_dequeLeaveMsg3.push_back( pNewMsg ) ;
				return true;
			}
			m_dequeLeaveMsg2.push_back( pNewMsg ) ;
			return true;
		}
	}
	if ( 0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM))
		&& 0 == strcmp(pNewMsg->m_szReceiver, g_objHero.GetName()) )
	{
		char* pszExtra = strchr(szTemp, '^');
		if (pszExtra && pszExtra[1] == '>')
		{
			pNewMsg->m_strExtra = pszExtra + 2;
			*pszExtra = '\0';
			pNewMsg->m_strMsg = szTemp;
		}
		if (g_objHero.m_bHoldWhisper)
		{
			m_dequeWhisperMsg.push_back(pNewMsg);
			return true;
		}
	}
	if (bForce && pNewMsg->m_unTxtAttribute == _TXTATR_FAMILY && g_objHero.GetDataDD8()->idLink == 0)
		pNewMsg->m_strExtra = GameDataSetQuery()->GetStr(129034);

	int		nDequeIndex = pNewMsg->m_unTxtAttribute - _TXTATR_NORMAL - 1 ;
	if ( pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL )
		nDequeIndex = 6 ;
	if ( pNewMsg->m_unTxtAttribute == _TXTATR_FAMILY )
		nDequeIndex = 8 ;
	if ( pNewMsg->m_unTxtAttribute == _TXTATR_HORN )
	{
		if (m_dequeHornMsg.size() != 0)
		{
			if (m_dequeHornMsg[0])
				delete m_dequeHornMsg[0];
			m_dequeHornMsg[0] = NULL;
			m_dequeHornMsg.pop_front();
		}
		if (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") != 0)
		{
			char szLower[1024] = "";
			strcpy(szLower, pNewMsg->m_strMsg.c_str());
			char* pszLower = _strlwr(szLower);
			if (strstr(pszLower, "http") || strstr(pszLower, "com") || strstr(pszLower, "net"))
				pNewMsg->m_strExtra = GameDataSetQuery()->GetStr(129203);
		}
		m_dequeHornMsg.push_back(pNewMsg);
		HORNMSG_RECORD infoHorn;
		infoHorn.strData1C = FeatureHubQuery()->StripColorTags(pNewMsg->m_strMsg.c_str());
		infoHorn.strData0C = pNewMsg->m_szSender;
		g_objHero.AddHornRecord(infoHorn);
		if (0 == strcmp(pNewMsg->m_szSender, g_objHero.GetName()))
		{
			g_objHero.AddOwnHornRecord(infoHorn);
		}
		return true;
	}
	m_dequeMsg[nDequeIndex].push_back ( pNewMsg ) ;

	int	nDequeSize = ( int ) m_dequeMsg[nDequeIndex].size() ;
	if ( nDequeSize > m_nMaxMsgLine[nDequeIndex] )
	{
		CGameMsgUnit* pOldMsg = m_dequeMsg[nDequeIndex][0];
		DWORD dwOldChannel = _TXTATR_NORMAL;
		if (pOldMsg && 0 != _strnicmp(pOldMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
			dwOldChannel = pOldMsg->m_unTxtAttribute;
		BOOL bOldMine = false;
		if (pOldMsg && 0 != _strnicmp(pOldMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
		{
			if (0 == strcmp(pOldMsg->m_szReceiver, g_objHero.GetName()) || 0 == strcmp(pOldMsg->m_szSender, g_objHero.GetName()))
				bOldMine = true;
		}
		if (m_dequeMsg[nDequeIndex][0])
		{
			delete m_dequeMsg[nDequeIndex][0];
		}
		m_dequeMsg[nDequeIndex][0] = NULL;
		m_dequeMsg[nDequeIndex].pop_front();
		nDequeSize-- ;

		if ( pNewMsg->m_unTxtAttribute == _TXTATR_SYSTEM )
			ProcessArea ( m_nSysAreaAmount, _SYSAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nSysAreaShowIndex, true ) ;
		else if ( pNewMsg->m_unTxtAttribute == _TXTATR_GM || pNewMsg->m_unTxtAttribute == _TXTATR_HORN )
			ProcessArea ( m_nManAreaAmount, _MANAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nManAreaShowIndex, true ) ;
		else
		{
			ProcessArea ( m_nNorAreaAmount, _NORAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nNorAreaShowIndex, true ) ;

			int nIndex = nDequeSize - 2;
			int nPos = (int)m_dequeShowAll.size();
			DEQUE_SHOWINDEX::iterator it = m_dequeShowAll.end();
			while (it != m_dequeShowAll.begin())
			{
				if (*(it - 1) / 10000 == (DWORD)nDequeIndex)
				{
					if (nIndex == -1)
					{
						m_dequeShowAll.erase(m_dequeShowAll.begin() + nPos, m_dequeShowAll.begin() + nPos + 1);
						break;
					}
					*(it - 1) = (*(it - 1) / 10000) * 10000 + nIndex;
					nIndex--;
				}
				it--;
				nPos--;
			}
			DWORD dwPlace = nDequeIndex * 10000 + nDequeSize - 1;
			m_dequeShowAll.push_back(dwPlace);
			if (pNewMsg->m_unTxtAttribute == _TXTATR_TALK || pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL)
			{
				for (it = m_dequeShowSystem.end(); it != m_dequeShowSystem.begin(); it--)
					*(it - 1) = (*(it - 1) / 10000) * 10000 + *(it - 1) % 10000 - 1;
				if (dwOldChannel == _TXTATR_NORMAL)
					m_dequeShowSystem.erase(m_dequeShowSystem.begin(), m_dequeShowSystem.begin() + 1);
				if (pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL || 0 == _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
					m_dequeShowSystem.push_back(dwPlace);
				for (it = m_dequeShowTalk.end(); it != m_dequeShowTalk.begin(); it--)
					*(it - 1) = (*(it - 1) / 10000) * 10000 + *(it - 1) % 10000 - 1;
				if (dwOldChannel == _TXTATR_TALK)
					m_dequeShowTalk.erase(m_dequeShowTalk.begin(), m_dequeShowTalk.begin() + 1);
				if (pNewMsg->m_unTxtAttribute == _TXTATR_TALK && 0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
					m_dequeShowTalk.push_back(dwPlace);
			}
			if (bOldMine)
			{
				nIndex = nDequeSize - 2;
				nPos = (int)m_dequeShowMy.size();
				it = m_dequeShowMy.end();
				while (it != m_dequeShowMy.begin())
				{
					if (*(it - 1) / 10000 == (DWORD)nDequeIndex)
					{
						if (nIndex == -1)
						{
							m_dequeShowMy.erase(m_dequeShowMy.begin() + nPos, m_dequeShowMy.begin() + nPos + 1);
							break;
						}
						*(it - 1) = (*(it - 1) / 10000) * 10000 + nIndex;
						nIndex--;
					}
					it--;
					nPos--;
				}
			}
			if ( (0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)) && 0 == strcmp(pNewMsg->m_szReceiver, g_objHero.GetName()))
				|| 0 == strcmp(pNewMsg->m_szSender, g_objHero.GetName()) )
				m_dequeShowMy.push_back(dwPlace);
		}
	}
	else
	{
		if ( pNewMsg->m_unTxtAttribute == _TXTATR_SYSTEM )
			ProcessArea ( m_nSysAreaAmount, _SYSAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nSysAreaShowIndex, false ) ;
		else if ( pNewMsg->m_unTxtAttribute == _TXTATR_GM || pNewMsg->m_unTxtAttribute == _TXTATR_HORN )
			ProcessArea ( m_nManAreaAmount, _MANAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nManAreaShowIndex, false ) ;
		else
		{
			ProcessArea ( m_nNorAreaAmount, _NORAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nNorAreaShowIndex, false ) ;
			DWORD dwPlace = nDequeIndex * 10000 + nDequeSize - 1;
			m_dequeShowAll.push_back(dwPlace);
			if (pNewMsg->m_unTxtAttribute == _TXTATR_TALK || pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL)
			{
				if (0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)) && pNewMsg->m_unTxtAttribute != _TXTATR_NORMAL)
					m_dequeShowTalk.push_back(dwPlace);
				else
					m_dequeShowSystem.push_back(dwPlace);
			}
			if ( (0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)) && 0 == strcmp(pNewMsg->m_szReceiver, g_objHero.GetName()))
				|| 0 == strcmp(pNewMsg->m_szSender, g_objHero.GetName()) )
				m_dequeShowMy.push_back(dwPlace);
		}
	}

	pNewMsg->GetText(szTemp);
	szTemp[_MAX_WORDSSIZE-1] = '\0';
	m_setMsg.AddMsg(szTemp);

	return true;
}

BOOL CGameMsg::AddMsg ( const char* pszMsg,
						DWORD dwChannel,
						DWORD dwWordsColor,
						DWORD dwStyle, BOOL bSuper, bool bTip)
{
	if ( !pszMsg || _MAX_WORDSSIZE <= strlen ( pszMsg ) )
		return false;
	if ( dwChannel != _TXTATR_TOPMSG && ( dwChannel < _TXTATR_NORMAL || dwChannel > _TXTATR_SERVE ) )
	{
		return false ;
	}

	if (!g_objHero.IsGhost() && dwChannel == _TXTATR_GHOST)
		return false;
	if ( dwChannel == _TXTATR_SYSTEM )
	{
		OBJID idCard = MyGameDataImpQuery()->GetCardShowIdByName(pszMsg);
		if (idCard)
			::PostMessage466(idCard, 0);
		for (int i = m_nSysAreaAmount - 1; i >= 0; i-- )
		{
			CGameMsgUnit* pMsg = m_dequeMsg[m_nSysAreaShowIndex[i * 2]][m_nSysAreaShowIndex[i * 2 + 1]] ;
			if( pMsg )
			{
				if ( pMsg->m_strMsg == pszMsg && pMsg->m_unTxtAttribute == _TXTATR_SYSTEM )
				{
					pMsg->m_dwBeginTime = ::TimeGet();
					pMsg->m_unTxtStyle |= 0x0002;
					return true;
				}
			}
		}
	}
	else if ( dwChannel != _TXTATR_GM && dwChannel != _TXTATR_HORN )
	{
		for (int i = 0; i < m_nMaxLine; i++)
		{
			CGameMsgUnit* pMsg = this->GetShowMsg(i);
			if (pMsg && pMsg->m_strMsg == pszMsg)
			{
				pMsg->m_dwBeginTime = ::TimeGet();
				pMsg->m_unTxtStyle |= 0x0002;
				return true;
			}
		}
	}

	CGameMsgUnit* pNewMsg = new (std::nothrow) CGameMsgUnit;
	if(!pNewMsg)
		return false;
	pNewMsg->m_strMsg = pszMsg;
	strcpy(pNewMsg->m_szSender, STRING_SYSTEM);
	strcpy(pNewMsg->m_szReceiver, GameDataSetQuery()->GetStr(STR_ALLUSERS));
	strcpy(pNewMsg->m_szEmotion, "");

	g_objGameMsg.GetChannelColor(dwChannel, pNewMsg->m_dwWordsColor);
	if (dwChannel == _TXTATR_GM || (dwStyle & 0x10))
		pNewMsg->m_dwWordsColor	= dwWordsColor;
	pNewMsg->m_unTxtStyle		= dwStyle;
	pNewMsg->m_unTxtAttribute	= dwChannel;
	pNewMsg->m_nStartX			= 0;
	pNewMsg->m_nDragStep		= 0;
	pNewMsg->m_nQuakeFlag		= 1;
	pNewMsg->m_bSuper			= bSuper;
	pNewMsg->m_dwTime		= ::SysTimeGet();
	pNewMsg->m_dwBeginTime	= ::TimeGet();
	pNewMsg->m_bTip = bTip;
	if (dwChannel == _TXTATR_NORMAL && bTip)
	{
		DWORD dwColor = strtol(GameDataSetQuery()->GetStr(161059), NULL, 16);
		if (dwColor == 0)
			dwColor = 0xC69608;
		pNewMsg->m_dwWordsColor = dwColor;
	}
	if (pNewMsg->m_unTxtAttribute == _TXTATR_TOPMSG)
	{
		if (m_pTopMsg)
			delete m_pTopMsg;
		m_pTopMsg = pNewMsg;
		return true;
	}

	m_objChatLog.Log ( pNewMsg ) ;
	int		nDequeIndex = pNewMsg->m_unTxtAttribute - _TXTATR_NORMAL - 1 ;
	if ( pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL )
		nDequeIndex = 6 ;
	m_dequeMsg[nDequeIndex].push_back ( pNewMsg ) ;

	int	nDequeSize = ( int ) m_dequeMsg[nDequeIndex].size() ;

	if ( nDequeSize > m_nMaxMsgLine[nDequeIndex] )
	{
		CGameMsgUnit* pOldMsg = m_dequeMsg[nDequeIndex][0];
		DWORD dwOldChannel = _TXTATR_NORMAL;
		if (pOldMsg && 0 != _strnicmp(pOldMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
			dwOldChannel = pOldMsg->m_unTxtAttribute;
		BOOL bOldMine = false;
		if (pOldMsg && 0 != _strnicmp(pOldMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
		{
			if (0 == strcmp(pOldMsg->m_szReceiver, g_objHero.GetName()) || 0 == strcmp(pOldMsg->m_szSender, g_objHero.GetName()))
				bOldMine = true;
		}
		if (m_dequeMsg[nDequeIndex][0])
		{
			delete m_dequeMsg[nDequeIndex][0];
		}
		m_dequeMsg[nDequeIndex][0] = NULL;
		m_dequeMsg[nDequeIndex].pop_front();
		nDequeSize-- ;

		if ( pNewMsg->m_unTxtAttribute == _TXTATR_SYSTEM )
			ProcessArea ( m_nSysAreaAmount, _SYSAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nSysAreaShowIndex, true ) ;
		else if ( pNewMsg->m_unTxtAttribute == _TXTATR_GM )
			ProcessArea ( m_nManAreaAmount, _MANAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nManAreaShowIndex, true ) ;
		else
		{
			ProcessArea ( m_nNorAreaAmount, _NORAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nNorAreaShowIndex, true ) ;

			int nIndex = nDequeSize - 2;
			int nPos = (int)m_dequeShowAll.size();
			DEQUE_SHOWINDEX::iterator it = m_dequeShowAll.end();
			while (it != m_dequeShowAll.begin())
			{
				if (*(it - 1) / 10000 == (DWORD)nDequeIndex)
				{
					if (nIndex == -1)
					{
						m_dequeShowAll.erase(m_dequeShowAll.begin() + nPos, m_dequeShowAll.begin() + nPos + 1);
						break;
					}
					*(it - 1) = (*(it - 1) / 10000) * 10000 + nIndex;
					nIndex--;
				}
				it--;
				nPos--;
			}
			DWORD dwPlace = nDequeIndex * 10000 + nDequeSize - 1;
			m_dequeShowAll.push_back(dwPlace);
			if (pNewMsg->m_unTxtAttribute == _TXTATR_TALK || pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL)
			{
				for (it = m_dequeShowSystem.end(); it != m_dequeShowSystem.begin(); it--)
					*(it - 1) = (*(it - 1) / 10000) * 10000 + *(it - 1) % 10000 - 1;
				if (dwOldChannel == _TXTATR_NORMAL)
					m_dequeShowSystem.erase(m_dequeShowSystem.begin(), m_dequeShowSystem.begin() + 1);
				if (pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL || 0 == _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
					m_dequeShowSystem.push_back(dwPlace);
				for (it = m_dequeShowTalk.end(); it != m_dequeShowTalk.begin(); it--)
					*(it - 1) = (*(it - 1) / 10000) * 10000 + *(it - 1) % 10000 - 1;
				if (dwOldChannel == _TXTATR_TALK)
					m_dequeShowTalk.erase(m_dequeShowTalk.begin(), m_dequeShowTalk.begin() + 1);
				if (pNewMsg->m_unTxtAttribute == _TXTATR_TALK && 0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)))
					m_dequeShowTalk.push_back(dwPlace);
			}
			if (bOldMine)
			{
				nIndex = nDequeSize - 2;
				nPos = (int)m_dequeShowMy.size();
				it = m_dequeShowMy.end();
				while (it != m_dequeShowMy.begin())
				{
					if (*(it - 1) / 10000 == (DWORD)nDequeIndex)
					{
						if (nIndex == -1)
						{
							m_dequeShowMy.erase(m_dequeShowMy.begin() + nPos, m_dequeShowMy.begin() + nPos + 1);
							break;
						}
						*(it - 1) = (*(it - 1) / 10000) * 10000 + nIndex;
						nIndex--;
					}
					it--;
					nPos--;
				}
			}
			if ( (0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)) && 0 == strcmp(pNewMsg->m_szReceiver, g_objHero.GetName()))
				|| 0 == strcmp(pNewMsg->m_szSender, g_objHero.GetName()) )
				m_dequeShowMy.push_back(dwPlace);
		}
	}
	else
	{
		if ( pNewMsg->m_unTxtAttribute == _TXTATR_SYSTEM )
			ProcessArea ( m_nSysAreaAmount, _SYSAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nSysAreaShowIndex, false ) ;
		else if ( pNewMsg->m_unTxtAttribute == _TXTATR_GM )
			ProcessArea ( m_nManAreaAmount, _MANAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nManAreaShowIndex, false ) ;
		else
		{
			ProcessArea ( m_nNorAreaAmount, _NORAREA_MSG_LINE, nDequeIndex, nDequeSize, m_nNorAreaShowIndex, false ) ;
			DWORD dwPlace = nDequeIndex * 10000 + nDequeSize - 1;
			m_dequeShowAll.push_back(dwPlace);
			if (pNewMsg->m_unTxtAttribute == _TXTATR_TALK || pNewMsg->m_unTxtAttribute == _TXTATR_NORMAL)
			{
				if (0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)) && pNewMsg->m_unTxtAttribute != _TXTATR_NORMAL)
					m_dequeShowTalk.push_back(dwPlace);
				else
					m_dequeShowSystem.push_back(dwPlace);
			}
			if ( (0 != _strnicmp(pNewMsg->m_szSender, STRING_SYSTEM, strlen(STRING_SYSTEM)) && 0 == strcmp(pNewMsg->m_szReceiver, g_objHero.GetName()))
				|| 0 == strcmp(pNewMsg->m_szSender, g_objHero.GetName()) )
				m_dequeShowMy.push_back(dwPlace);
		}
	}


	char szTemp[_MAX_WORDSSIZE * 2];
	pNewMsg->GetText(szTemp);
	szTemp[_MAX_WORDSSIZE-1] = '\0';
	m_setMsg.AddMsg(szTemp);

	return true;
}
int CGameMsg::GetShowExtraLines()
{
	return m_nShowExtraLines;
}
void CGameMsg::SetMaxShowLine(int nLines)
{
	m_nMaxShowLine = nLines;
}
int CGameMsg::GetMaxShowLine()
{
	return m_nMaxShowLine;
}
void CGameMsg::SetAreaInfo(WORD wArea, const MSGAREA_INFO& info)
{
	this->SetMaxShowLine(400 / (info.wFontHeight + 6));
	for (VECTOR_MSGAREAINFO::iterator it = m_setAreaInfo.begin(); it != m_setAreaInfo.end(); it++)
	{
		if (it->wArea == wArea)
		{
			*it = info;
			return;
		}
	}
	m_setAreaInfo.push_back(info);
}

BOOL CGameMsg::AddMsg(DWORD dwChannel, const char* fmt, ...)
{
	if (!fmt)
		return false;
    char szMsg[1024];
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	return this->AddMsg(szMsg, dwChannel);
}

void CGameMsg::ClearMsg(BOOL bSystem)
{
	for ( int i = 0; i < 14; i++ )
	{
		if ( !bSystem && i == 4 )
		{
			continue ;
		}

		int nCount = m_dequeMsg[i].size() ;
		for ( int j = 0; j < nCount; j++ )
		{
			if (m_dequeMsg[i][j])
				delete m_dequeMsg[i][j];
			m_dequeMsg[i][j] = NULL;
		}
		m_dequeMsg[i].clear() ;
	}
	for ( UINT k = 0; k < m_dequeHornMsg.size(); k++ )
	{
		if (m_dequeHornMsg[k])
			delete m_dequeHornMsg[k];
		m_dequeHornMsg[k] = NULL;
	}
	m_dequeHornMsg.clear();
	m_nShowOffset = 0;
	m_dequeShowAll.clear();
	m_dequeShowMy.clear();
	m_dequeShowTalk.clear();
	m_dequeShowSystem.clear();

	m_nNorAreaAmount = 0 ;
	if ( bSystem )
	{
		m_nSysAreaAmount = 0 ;
	}
	m_nManAreaAmount = 0 ;

	m_nWarningTime = 0;
	m_dwShowWarning = 0;
	strcpy(m_szWarning, "");
	if (m_pTopMsg)
		delete m_pTopMsg;
	m_pTopMsg = NULL;
}

void CGameMsg::ProcessArea ( int& nCurAmount, int nMsgAmount, int nDequeIndex, int nDequeSize, int* pIndex, BOOL bFull )
{
	nDequeSize-- ;
	if ( nCurAmount == nMsgAmount )
	{
		for ( int i = 0; i < nMsgAmount - 1; i++ )
		{
			pIndex[i * 2] = pIndex[( i + 1 ) * 2] ;
			pIndex[i * 2 + 1] = pIndex[( i + 1 ) * 2 + 1] ;

			if ( bFull && pIndex[i * 2] == nDequeIndex )
				pIndex[i * 2 + 1]-- ;
		}
		pIndex[ ( nMsgAmount - 1 ) * 2] = nDequeIndex ;
		pIndex[ ( nMsgAmount - 1 ) * 2 + 1] = nDequeSize ;
	}
	else
	{
		for ( int i = 0; i < nCurAmount; i++ )
		{
			if ( bFull && pIndex[i * 2] == nDequeIndex )
				pIndex[i * 2 + 1]-- ;
		}
		pIndex[nCurAmount * 2] = nDequeIndex ;
		pIndex[nCurAmount * 2 + 1] = nDequeSize ;
		nCurAmount++ ;
	}
}

void	CGameMsg::DestroyBlackName()
{
	m_setBlackName.erase(m_setBlackName.begin(), m_setBlackName.end());
}
void	CGameMsg::AddBlackName(char* pszName, DWORD dwData)
{
	if(pszName && strlen(pszName) > 0)
	{
		for(int i=0;i<this->GetBlackNameAmount();i++)
		{
			if (strcmp(pszName,this->GetBlackNameByIndex(i))==0)
			{
				this->AddMsg((char*)GameDataSetQuery()->GetStr(STRING_BLACKNAME_EXIST));
				return;
			}
		}
		BLACKNAME_INFO info;
		info.strName = pszName;
		info.dwData = dwData;
		m_setBlackName.push_back(info);
		if (this->GetBlackNameAmount()>24)
		{
			this->DelBlackName(0);
		}
	}
}
void	CGameMsg::DelBlackNameWithData()
{
	VECTOR_BLACKNAME::iterator it = m_setBlackName.begin();
	while (it != m_setBlackName.end())
	{
		if (it->dwData != 0)
			it = m_setBlackName.erase(it);
		else
			it++;
	}
}
void	CGameMsg::DelBlackName(int nIndex)
{
	int nAmount = this->GetBlackNameAmount();
	if((nIndex < 0) && (nIndex >= nAmount))
		return;
	m_setBlackName.erase(m_setBlackName.begin() + nIndex);
}
int		CGameMsg::GetBlackNameAmount()
{
	return m_setBlackName.size();
}
char*	CGameMsg::GetBlackNameByIndex(int nIndex)
{
	int nAmount = this->GetBlackNameAmount();
	if((nIndex < 0) && (nIndex >= nAmount))
		return NULL;
	return (char*)m_setBlackName[nIndex].strName.c_str();
}
BOOL	CGameMsg::IsBlackName(char* pszName)
{
	if(!pszName)
		return true;
	int nAmount = this->GetBlackNameAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		const char* pszMyName = m_setBlackName[i].strName.c_str();
		if(pszMyName && strcmp(pszName, pszMyName)==0)
		{
			return true;
		}
	}
	return false;
}
void	CGameMsg::GetChannelColor(unsigned short usChannel, DWORD& dwColor)
{
	switch(usChannel)
	{
	case _TXTATR_GHOST:
		dwColor = m_colorChannelTalk;
		break;
	case _TXTATR_NORMAL:
		dwColor = m_colorChannelServe;
		break;
	case _TXTATR_TALK:
		dwColor = m_colorChannelTalk;
		break;
	case _TXTATR_FRIEND:
		dwColor = m_colorChannelFriend;
		break;
	case _TXTATR_SYNDICATE:
		dwColor = m_colorChannelSyndicate;
		break;
	case _TXTATR_TEAM:
		dwColor = m_colorChannelTeam;
		break;
	case _TXTATR_PRIVATE:
		dwColor = m_colorChannelPrivate;
		break;
	case _TXTATR_ACTION:
		dwColor = m_colorChannelAction;
		break ;
	case _TXTATR_SERVE:
		dwColor = m_colorChannelServe;
		break ;
	default:
		break;
	}
}
void	CGameMsg::SetChannelColor(unsigned short usChannel, DWORD dwColor)
{
	switch(usChannel)
	{
	case _TXTATR_NORMAL:
	case _TXTATR_GHOST:
	case _TXTATR_TALK:
		m_colorChannelTalk = dwColor;
		break;
	case _TXTATR_FRIEND:
		m_colorChannelFriend = dwColor;
		break;
	case _TXTATR_SYNDICATE:
		m_colorChannelSyndicate = dwColor;
		break;
	case _TXTATR_TEAM:
		m_colorChannelTeam = dwColor;
		break;
	case _TXTATR_PRIVATE:
		m_colorChannelPrivate = dwColor;
		break;
	case _TXTATR_ACTION:
		m_colorChannelAction = dwColor;
		break ;
	case _TXTATR_SERVE:
		m_colorChannelServe = dwColor;
		break ;
	default:
		break;
	}
}
void	CGameMsg::SetChannelStatus(unsigned short usChannel, BOOL bOn)
{
	switch(usChannel)
	{
	case _TXTATR_TALK:
		m_bChannelTalk = bOn;
		break;
	case _TXTATR_FRIEND:
		m_bChannelFriend = bOn;
		break;
	case _TXTATR_SYNDICATE:
		m_bChannelSyndicate = bOn;
		break;
	case _TXTATR_TEAM:
		m_bChannelTeam = bOn;
		break;
	case _TXTATR_ACTION:
		m_bChannelAction = bOn;
		break ;
	case _TXTATR_SERVE:
		m_bChannelServe = bOn;
		break ;
	default:
		break;
	}
}
BOOL	CGameMsg::GetChannelStatus(unsigned short usChannel)
{
	switch(usChannel)
	{
	case _TXTATR_TALK:
	case _TXTATR_NORMAL:
		return m_bChannelTalk;
	case _TXTATR_FRIEND:
		return m_bChannelFriend;
	case _TXTATR_SYNDICATE:
		return m_bChannelSyndicate;
	case _TXTATR_TEAM:
		return m_bChannelTeam;
	case _TXTATR_ACTION:
		return m_bChannelAction;
	case _TXTATR_SERVE:
		return m_bChannelServe;
	case _TXTATR_PRIVATE:
		return m_bChannelPrivateExceptFriend;
	default:
		return true;
	}
	return true;
}
void	CGameMsg::SetPrivateChannelStatusExceptFriend(BOOL bOn)
{
	m_bChannelPrivateExceptFriend = bOn;
}
BOOL	CGameMsg::TestPriveteChannel(char* pszName)
{
	if(m_bChannelPrivateExceptFriend)
		return true;
	if(m_bChannelPrivateFriend)
	{
		if(!pszName)
			return false;
		if(g_objHero.GetFriendByName(pszName, 0))
			return true;
	}
	return false;
}

void	CGameMsg::SetNorAreaShowStates ( const CMyPos &pos, int nWidth )
{
	m_NorAreaShowPos.x = pos.x ;
	m_NorAreaShowPos.y = pos.y ;
	m_nNorAreaWidth = nWidth ;
}

void	CGameMsg::SetCurShowChannel( unsigned short usCurChannel )
{
	m_nShowOffset = 0;
	m_usCurShowChannel = usCurChannel ;
}
int		CGameMsg::GetCurChannelMsgAmount()
{
	if (m_usCurShowChannel == _TXTATR_NORMAL)
		return m_dequeShowAll.size();
	if (m_usCurShowChannel == _TXTATR_MY)
		return m_dequeShowMy.size();
	if (m_usCurShowChannel == _TXTATR_TALK)
		return m_dequeShowTalk.size();
	if (m_usCurShowChannel == _TXTATR_SYSTEM)
		return m_dequeShowSystem.size();
	return m_dequeMsg[m_usCurShowChannel - _TXTATR_NORMAL - 1].size();
}
BOOL	CGameMsg::GetWhisperByIndexName(int nIndex, const char* pszName, char* pszText, bool bDelete)
{
	if (strcmp(pszName, "") == 0)
		return false;
	int nAmount = 0;
	if (nIndex > this->GetWhisperAmountByName(pszName) || m_dequeWhisperMsg.size() == 0)
		return false;
	for (UINT i = 0; i < m_dequeWhisperMsg.size(); i++)
	{
		CGameMsgUnit* pMsg = m_dequeWhisperMsg[i];
		if (pMsg)
		{
			if (0 == strcmp(pMsg->m_szSender, pszName) && nAmount == nIndex)
			{
				strcpy(pszText, pMsg->m_strMsg.c_str());
				if (bDelete)
				{
					this->DelWhisper(i);
					return true;
				}
				pMsg->m_ucFlag = 1;
				return true;
			}
			if (0 == strcmp(pMsg->m_szSender, pszName))
				nAmount++;
		}
	}
	return false;
}
bool	CGameMsg::HasNewWhisper(const char* pszName)
{
	if (strcmp(pszName, "") == 0)
	{
		for (UINT i = 0; i < m_dequeLeaveMsg.size(); i++)
		{
			CGameMsgUnit* pMsg = m_dequeLeaveMsg[i];
			if (pMsg && pMsg->m_ucFlag == 0)
				return true;
		}
	}
	else
	{
		for (UINT i = 0; i < m_dequeWhisperMsg.size(); i++)
		{
			CGameMsgUnit* pMsg = m_dequeWhisperMsg[i];
			if (pMsg && pMsg->m_ucFlag == 0 && 0 == strcmp(pMsg->m_szSender, pszName))
				return true;
		}
	}
	return false;
}
void	CGameMsg::DelReadWhisper()
{
	while (m_dequeWhisperMsg.size() != 0)
	{
		CGameMsgUnit* pMsg = m_dequeWhisperMsg[0];
		if (!pMsg)
			return;
		if (pMsg->m_ucFlag == 0)
			return;
		this->DelWhisper(0);
	}
}
BOOL	CGameMsg::GetWhisperByIndex(int nIndex, char* pszName, char* pszText, bool bDelete)
{
	if (nIndex >= 0 && (UINT)nIndex < m_dequeWhisperMsg.size())
	{
		CGameMsgUnit* pMsg = m_dequeWhisperMsg[nIndex];
		if (pMsg)
		{
			strcpy(pszName, pMsg->m_szSender);
			strcpy(pszText, pMsg->m_strMsg.c_str());
			if (bDelete)
			{
				this->DelWhisper(nIndex);
				return true;
			}
			pMsg->m_ucFlag = 1;
			return true;
		}
	}
	return false;
}
int		CGameMsg::GetWhisperAmount()
{
	return m_dequeWhisperMsg.size();
}
int		CGameMsg::GetWhisperAmountByName(const char* pszName)
{
	int nAmount = 0;
	for (int i = 0; i < (int)m_dequeWhisperMsg.size(); i++)
	{
		if (0 == strcmp(m_dequeWhisperMsg[i]->m_szSender, pszName))
			nAmount++;
	}
	return nAmount;
}
void	CGameMsg::DelWhisper(int nIndex)
{
	if (nIndex >= 0 && (UINT)nIndex < m_dequeWhisperMsg.size())
	{
		if (m_dequeWhisperMsg[nIndex])
			delete m_dequeWhisperMsg[nIndex];
		m_dequeWhisperMsg[nIndex] = NULL;
		m_dequeWhisperMsg.erase(m_dequeWhisperMsg.begin() + nIndex, m_dequeWhisperMsg.begin() + nIndex + 1);
	}
}
void	CGameMsg::DestroyWhisper()
{
	int nCount = m_dequeWhisperMsg.size();
	for (int i = 0; i < nCount; i++)
	{
		if (m_dequeWhisperMsg[i])
			delete m_dequeWhisperMsg[i];
		m_dequeWhisperMsg[i] = NULL;
	}
	m_dequeWhisperMsg.clear();
}
void	CGameMsg::ShowWhisper(int nIndex)
{
	if (nIndex >= 0 && (UINT)nIndex < m_dequeWhisperMsg.size())
	{
		CGameMsgUnit* pMsg = m_dequeWhisperMsg[nIndex];
		if (pMsg)
		{
			this->AddMsg(pMsg->m_szSender, pMsg->m_szReceiver, pMsg->m_szEmotion, (char*)pMsg->m_strMsg.c_str(),
							pMsg->m_dwWordsColor, pMsg->m_unTxtStyle, pMsg->m_unTxtAttribute, pMsg->m_dwTime, false);
			this->DelWhisper(nIndex);
		}
	}
}
static DEQUE_MSGUNIT* GetLeaveWordDeque(DEQUE_MSGUNIT& deque0, DEQUE_MSGUNIT& deque1, DEQUE_MSGUNIT& deque2, int nType)
{
	DEQUE_MSGUNIT* pDeque = NULL;
	if (nType == 0)
		pDeque = &deque0;
	else if (nType == 1)
		pDeque = &deque1;
	else if (nType == 2)
		pDeque = &deque2;
	return pDeque;
}
BOOL	CGameMsg::GetLeaveWordByIndex(int nIndex, char *szName,char *strTxt,char *strTime, int nType)
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	if (nIndex >= (int)pDeque->size() || nIndex < 0)
		return false;

	int nCount = 0;
	for (DEQUE_MSGUNIT::iterator it = pDeque->begin(); it != pDeque->end(); it++)
	{
		if (*it)
		{
			if (nIndex == nCount)
				break;
			nCount++;
		}
	}
	CGameMsgUnit* pMsg = (*pDeque)[nCount];
	if (pMsg)
	{
		strcpy( strTxt, pMsg->m_strMsg.c_str() ) ;
		strcpy( szName, pMsg->m_szSender ) ;
		strncpy(strTime,pMsg->m_szEmotion + 4,8);
		DWORD nTime=atoi(strTime);
		sprintf( strTime, GameDataSetQuery()->GetStr(STRING_LEAVEWORD_TIME), ( nTime / 1000000) % 100, ( nTime / 10000 ) % 100, ( nTime / 100 ) % 100, nTime % 100 ) ;
		return true ;
	}
	return false;
}
BOOL	CGameMsg::GetLeaveWordByIndexName( int nIndex, char* strName, char *strTxt,  char *strTime, int nType )
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	int nAmount = pDeque->size();
	int nReAmount = 0;
	for(int i=0;i<nAmount;i++)
	{
		CGameMsgUnit* pMsg = (*pDeque)[i];
		if(pMsg && 0 == strcmp(pMsg->m_szSender,strName) )
		{
			if (nReAmount == nIndex)
			{
				strcpy( strTxt, pMsg->m_strMsg.c_str() ) ;
				strncpy(strTime,pMsg->m_szEmotion + 4,8);
				DWORD nTime=atoi(strTime);
				sprintf( strTime, GameDataSetQuery()->GetStr(STRING_LEAVEWORD_TIME), ( nTime / 1000000) % 100, ( nTime / 10000 ) % 100, ( nTime / 100 ) % 100, nTime % 100 ) ;
				return true ;
			}
			nReAmount++;
		}
	}
	return false;
}
int    CGameMsg::GetLeaveWordAmountByName(const char* pszName, int nType)
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	int nAmount = pDeque->size();
	int nReAmount = 0;
	for(int i=0;i<nAmount;i++)
	{
		CGameMsgUnit* pMsg = (*pDeque)[i];
		if( 0 == strcmp(pMsg->m_szSender,pszName) )
			nReAmount++;
	}
	return nReAmount;
}
int		CGameMsg::GetLeaveWordAmount(int nType)
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	int nAmount = 0;
	for (DEQUE_MSGUNIT::iterator it = pDeque->begin(); it != pDeque->end(); it++)
	{
		if (*it)
			nAmount++;
	}
	return nAmount;
}
void	CGameMsg::MarkLeaveWordRead(int nIndex, const char* pszName, int , int nType)
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	int nAmount = pDeque->size();
	int nCount = 0;
	for (int i = 0; i < nAmount; i++)
	{
		CGameMsgUnit* pMsg = (*pDeque)[i];
		if (pMsg && 0 == strcmp(pMsg->m_szSender, pszName))
		{
			if (nIndex == nCount)
				pMsg->m_ucFlag = 1;
			nCount++;
		}
	}
}
int		CGameMsg::GetUnreadLeaveWordAmount(const char* pszName, int nType)
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	int nAmount = pDeque->size();
	int nCount = 0;
	for (int i = 0; i < nAmount; i++)
	{
		CGameMsgUnit* pMsg = (*pDeque)[i];
		if (0 == strcmp(pMsg->m_szSender, pszName) && !pMsg->m_ucFlag)
			nCount++;
	}
	return nCount;
}
char*	CGameMsg::GetLeaveWord2LastSender()
{
	if (m_dequeLeaveMsg2.size() == 0)
		return NULL;
	return m_dequeLeaveMsg2.back()->m_szSender;
}
char*	CGameMsg::GetLeaveWordLastSender()
{
	if (m_dequeLeaveMsg.size() == 0)
		return NULL;
	return m_dequeLeaveMsg.back()->m_szSender;
}
void	CGameMsg::DelLeaveWordByIndexName(int nIndex,char* strName, int nType)
{
	DEQUE_MSGUNIT* pDeque = GetLeaveWordDeque(m_dequeLeaveMsg, m_dequeLeaveMsg2, m_dequeLeaveMsg3, nType);
	if (nIndex < 0 && (UINT)nIndex >= pDeque->size())
		return;
	int nReAmount = 0;
	if (pDeque->size() == 0)
		return;
	for (UINT i = 0; i < pDeque->size(); i++)
	{
		CGameMsgUnit* pMsg = (*pDeque)[i];
		if(pMsg && 0 == strcmp(pMsg->m_szSender,strName))
		{
			if (nReAmount == nIndex)
			{
				pDeque->erase(pDeque->begin() + i);
				return;
			}
			nReAmount++;
		}
	}
}
void	CGameMsg::DestroyLeaveWord()
{
	DEQUE_MSGUNIT* pDeques[3] = {&m_dequeLeaveMsg, &m_dequeLeaveMsg2, &m_dequeLeaveMsg3};
	for (int k = 0; k < 3; k++)
	{
		DEQUE_MSGUNIT& deque = *pDeques[k];
		int nCount = deque.size() ;
		for ( int i = 0; i < nCount; i++ )
		{
			if (deque[i])
				delete deque[i];
			deque[i] = NULL;
		}
		deque.clear() ;
	}
}

void	CGameMsg::SetShowLines( int nMaxLines )
{
	if (nMaxLines > this->GetMaxShowLine())
		nMaxLines = this->GetMaxShowLine();
	m_nMaxLine = nMaxLines ;

	for ( int i = 0; i < 14; i++ )
	{
		m_nLastShowLineIndex[i] = m_nMaxLine ;
	}
}
void CGameMsg::SetShowLinesEx(UINT uMaxUpLines, UINT uMaxDownLines)
{
	m_nMaxUpLine = (int)uMaxUpLines;
	m_nMaxDownLine = (int)uMaxDownLines;
}
int CGameMsg::ShowEmotionWnd (int x, int y, int nPage, int nXAmount, int nYAmount)
{
	int nAmount = RoleDataQuery()->GetEmotionAmount ();

	int nPageAmount = nXAmount*nYAmount;
	if (nPage*nPageAmount > nAmount)
		return -1;
	bool bMouseIn = false;
	CMyPos pMousePoint = {0,0};
	CMyPos pShowPoint = {0,0};
	int  nMouseIndex = -1;

	int nIndex = nPage*nPageAmount;
	nAmount = nAmount - nIndex;
	if (nAmount > nPageAmount)
		nAmount = nPageAmount;
	for(int i=0;i<nAmount;i++)
	{
		IAni* pAni = RoleDataQuery()->GetEmotionIcon (i+nIndex);
		if (pAni)
		{
			int nFrameAmount = (pAni->GetFrameAmount() < 1) ? 1 : pAni->GetFrameAmount();
			int nFrame = ::TimeGet()/ 200 % nFrameAmount;

			pShowPoint.x = x + (i%nXAmount)*(32);
			pShowPoint.y = y + (i/nXAmount)*(32);

			CMyPos PointE = {pShowPoint.x + 32,pShowPoint.y + 32};

			CMyPos pMousePos={0,0};
			::MouseCheck(pMousePos.x, pMousePos.y);
			if (pMousePos.x > pShowPoint.x -2 && pMousePos.y > pShowPoint.y - 2
				&& pMousePos.x < PointE.x && pMousePos.y < PointE.y )
			{
				CMyBitmap::ShowRect(pShowPoint.x ,pShowPoint.y,PointE.x,PointE.y,0x4e00ff00);
				bMouseIn = true;
				pMousePoint = pShowPoint;
				nMouseIndex = i+nIndex;
			}
			pAni->Show( nFrame,pShowPoint.x,pShowPoint.y);
		}
	}
	if (bMouseIn)
	{
		char szCode[_MAX_NAMESIZE]="";
		if (nMouseIndex <10)
			sprintf(szCode, "#0%d",nMouseIndex);
		else
			sprintf(szCode, "#%d",nMouseIndex);
		struct { char szText[_MAX_NAMESIZE]; CMyPos pos; } tip = { "", pMousePoint };
		char* szEmotionShutCut = tip.szText;
		strcpy(szEmotionShutCut,RoleDataQuery()->GetEmotionText (nMouseIndex));
		pMousePoint = tip.pos;

		int nMsgLength = max((int)strlen(szCode), (int)strlen(szEmotionShutCut));

		CMyBitmap::ShowBlock(pMousePoint.x - 2 , pMousePoint.y-35, pMousePoint.x + nMsgLength*7, pMousePoint.y - 3,0xff000000);

		CMyBitmap::ShowString(pMousePoint.x ,pMousePoint.y-33,0xffffffff,szCode);

		if(szEmotionShutCut && strlen(szEmotionShutCut) > 0)
		{
			pMousePoint.y = pMousePoint.y - 19;
			CMyBitmap::ShowString(pMousePoint.x , pMousePoint.y,0xffffffff,szEmotionShutCut);
		}
	}
	return nMouseIndex;
}
MSG_EXTRAINFO*	CGameMsg::GetExtraInfo()
{
	if (m_bHasExtraInfo)
		return &m_infoExtra;
	return NULL;
}
void	CGameMsg::SetExtraInfo(const MSG_EXTRAINFO* pInfo)
{
	if (!pInfo)
	{
		m_bHasExtraInfo = false;
		return;
	}
	m_infoExtra.dwData[0] = pInfo->dwData[0];
	m_infoExtra.dwData[1] = pInfo->dwData[1];
	m_infoExtra.dwData[2] = pInfo->dwData[2];
	m_infoExtra.dwData[3] = pInfo->dwData[3];
	m_infoExtra.strData = pInfo->strData;
	m_bHasExtraInfo = true;
}
static char s_szSystemLine[256];
const char*	CGameMsg::MakeSystemLine(const char* pszWords)
{
	if (!pszWords)
		return NULL;
	string strPart[4];
	int nPart = 0;
	const char* pszCur = pszWords;
	const char* pszSplit = strchr(pszCur, '|');
	int nLeft = 3;
	if (pszSplit)
	{
		while (nLeft-- != 0)
		{
			char szPart[255] = "";
			strncpy(szPart, pszCur, pszSplit - pszCur);
			strPart[nPart++] = szPart;
			pszCur = pszSplit + 1;
			pszSplit = strchr(pszCur, '|');
			if (!pszSplit)
				break;
		}
	}
	strPart[nPart] = pszCur;
	if (atoi(strPart[0].c_str()) == 0)
		sprintf(s_szSystemLine, GameDataSetQuery()->GetStr(143510), strPart[3].c_str(), strPart[2].c_str(), strPart[1].c_str());
	else
		sprintf(s_szSystemLine, GameDataSetQuery()->GetStr(143516), strPart[2].c_str(), strPart[3].c_str(), strPart[1].c_str(), strPart[0].c_str());
	return s_szSystemLine;
}
const char*	CGameMsg::GetText68(int nIndex)
{
	if (nIndex < 0 || m_setText68.size() == 0 || (UINT)nIndex >= m_setText68.size())
		return NULL;
	return m_setText68[nIndex].c_str();
}
const char*	CGameMsg::GetNote()
{
	return m_strNote.c_str();
}
void	CGameMsg::SetNote(const char* pszNote)
{
	m_strNote = pszNote;
}
