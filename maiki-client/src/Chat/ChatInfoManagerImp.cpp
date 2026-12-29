#include "stdafx.h"
#include "Chat.h"
#include "ChatInfoManagerImp.h"
#include "ChatGui.h"
#include "BmpManager.h"
#include "DlgChat.h"
#include "DlgChatList.h"
#include "BaseFunc.h"
#include <new>
#include <mmsystem.h>
#define SAFE_DELETE(p) { if(p){ try{ delete p; } catch(...){} p=NULL; }}

CChatInfoManagerImp	g_objChatInfoManager;

static HHOOK	s_hHook		= NULL;
static DWORD	s_dwHotKey	= 0;
static bool		s_bInit		= false;

extern "C" CHAT_API IChatInfoManager* ChaterInfoMgrQuery()
{
	return &g_objChatInfoManager;
}

extern "C" CHAT_API void ChatInfoManagerDestroy()
{
	g_objChatInfoManager.CChatInfoManagerImp::Destroy();
}

void CHAT_INFO_DATA::Reset()
{
	memset(dwInfo, 0, sizeof(dwInfo));
	strInfo[0] = "";
	strInfo[1] = "";
	strInfo[2] = "";
	dwInfo5 = 0;
}

CChatInfo::CChatInfo()
{
}

CChatInfo::~CChatInfo()
{
	m_setMsg.clear();
}

void CChatInfo::Init(const char* pszName, DWORD dwLook)
{
	m_dwLook = dwLook;
	m_strName = pszName;
	m_dwData = 0;
	m_info.Reset();
}

void CChatInfo::AddMsg(const char* pszSender, const char* pszMsg)
{
	std::pair<std::string, std::string> msg;
	msg.first = pszSender;
	msg.second = pszMsg;
	m_setMsg.push_back(msg);
}

DWORD CChatInfo::GetLook()
{
	return m_dwLook;
}

void CChatInfo::SetLook(DWORD dwLook)
{
	m_dwLook = dwLook;
}

const char* CChatInfo::GetLastMsg()
{
	if (m_setMsg.empty())
		return NULL;
	return m_setMsg.back().second.c_str();
}

int CChatInfo::GetMsgAmount()
{
	return (int)m_setMsg.size();
}

const char* CChatInfo::GetName()
{
	return m_strName.c_str();
}

const char* CChatInfo::GetMsg(WORD wIndex)
{
	if (wIndex >= m_setMsg.size())
		return NULL;
	return m_setMsg[wIndex].second.c_str();
}

DWORD CChatInfo::GetData()
{
	return m_dwData;
}

void CChatInfo::SetInfo(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, const char* psz1, const char* psz2, const char* psz3,
						DWORD dw6)
{
	if (!psz1 || !psz2 || !psz3)
		return;

	m_info.Reset();
	m_info.dwInfo[0]	= dw1;
	m_info.dwInfo[2]	= dw2;
	m_info.dwInfo[1]	= dw3;
	m_info.dwInfo[3]	= dw4;
	m_info.dwInfo[4]	= dw5;
	m_info.strInfo[0]	= psz1;
	m_info.strInfo[1]	= psz2;
	m_info.strInfo[2]	= psz3;
	m_info.dwInfo5		= dw6;
}

void CChatInfo::SetData(DWORD dwData)
{
	m_dwData = dwData;
}

CChatInfoManagerImp::CChatInfoManagerImp()
	: m_nCurType(0), m_dwHeroFace(10001), m_pFocusDlg(NULL), m_pDlgList(NULL), m_bShow(1), m_hParentWnd(NULL), m_pTextFunc(NULL),
	  m_pSendFunc(NULL), m_pMuteWords(NULL)
{
	char szText[256] = "";
	this->SetString(E_STR_TALKTO, IniStrGet("ini/chatSetup.ini", "strres", "talkto", szText, false) ? szText : "%sTalk To%s_ERROR");
	this->SetString(E_STR_TEAM, IniStrGet("ini/chatSetup.ini", "strres", "team", szText, false) ? szText : "team_ERROR");
	this->SetString(E_STR_EVERYBODY, IniStrGet("ini/chatSetup.ini", "strres", "everybody", szText, false) ? szText : "everybody_ERROR");
	this->SetString(E_STR_CHATWITH, IniStrGet("ini/chatSetup.ini", "strres", "chatwith", szText, false) ? szText : "chatwith_ERROR");
	this->SetString(E_STR_KNIGHTAGE, IniStrGet("ini/chatSetup.ini", "strres", "knightage", szText, false) ? szText : "knightage_ERROR");
	this->SetString(E_STR_FAMILY, IniStrGet("ini/chatSetup.ini", "strres", "family", szText, false) ? szText : "family_ERROR");
	this->SetString(E_STR_KING, IniStrGet("ini/chatSetup.ini", "strres", "king", szText, false) ? szText : "king_ERROR");
	this->SetString(E_STR_QUEEN, IniStrGet("ini/chatSetup.ini", "strres", "queen", szText, false) ? szText : "queen_ERROR");
	this->SetString(E_STR_DUKE, IniStrGet("ini/chatSetup.ini", "strres", "duke", szText, false) ? szText : "duck_ERROR");
	this->SetString(E_STR_MARQUIS, IniStrGet("ini/chatSetup.ini", "strres", "marquis", szText, false) ? szText : "marquis_ERROR");
	this->SetString(E_STR_EARL, IniStrGet("ini/chatSetup.ini", "strres", "earl", szText, false) ? szText : "earl_ERROR");
	this->SetString(E_STR_VISCOUNT, IniStrGet("ini/chatSetup.ini", "strres", "viscount", szText, false) ? szText : "viscount_ERROR");
	this->SetString(E_STR_LORD, IniStrGet("ini/chatSetup.ini", "strres", "lord", szText, false) ? szText : "lord_ERROR");
}

CChatInfoManagerImp::~CChatInfoManagerImp()
{
	this->Destroy();
}

void CChatInfoManagerImp::GetChatInfoList(std::list<IChatInfo*>& setInfo, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX)
		return;

	MAP_CHATINFO& setChatInfo = m_setChatInfo[eChatType];
	for (MAP_CHATINFO::iterator it = setChatInfo.begin(); it != setChatInfo.end(); it++)
		setInfo.push_back(it->second);
}

void CChatInfoManagerImp::AddChatMsg(const char* pszName, const char* pszSender, const char* pszMsg, DWORD dwLook, int eChatType,
									 int nState)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszName && strlen(pszName) > 0)
		return;

	dwLook = dwLook % 10000000;
	m_strCurName = pszName;
	m_dwCurLook = dwLook;
	m_nCurState = nState;
	m_nCurType = eChatType;

	MAP_CHATINFO& setChatInfo = m_setChatInfo[eChatType];
	MAP_CHATINFO::iterator it = setChatInfo.find(pszName);

	CHAT_NOTIFY_INFO info;
	info.nType = eChatType;
	strcpy(info.szName, pszName);
	info.dwLook = dwLook;
	info.nState = nState;

	CChatInfo* pInfo = NULL;
	if (it != setChatInfo.end())
	{
		pInfo = it->second;
		pInfo->AddMsg(pszSender, pszMsg);
		pInfo->SetLook(dwLook);
		if (nState == E_CHATSTATE_NODLG)
		{
			if (!m_pDlgList)
				this->CreateListDlg();
			this->Notify(CHAT_NOTIFY_ADDMSG, 0, (DWORD)&info);
			return;
		}
		this->ShowMsg(pszName, pszSender, dwLook, pszMsg, eChatType);
		this->Notify(CHAT_NOTIFY_ADDMSG, 0, (DWORD)&info);
	}
	else
	{
		pInfo = new (std::nothrow) CChatInfo;
		pInfo->Init(pszName, dwLook);
		pInfo->AddMsg(pszSender, pszMsg);
		setChatInfo[pszName] = pInfo;
		if (nState == E_CHATSTATE_NODLG)
		{
			if (!m_pDlgList)
				this->CreateListDlg();
			this->Notify(CHAT_NOTIFY_ADDSESSION, 0, (DWORD)&info);
			return;
		}
		this->ShowMsg(pszName, pszSender, dwLook, pszMsg, eChatType);
		this->Notify(CHAT_NOTIFY_ADDSESSION, 0, (DWORD)&info);
	}
	if (eChatType == E_CHATTYPE_PRIVATE && !pInfo->GetData())
		this->Notify(CHAT_NOTIFY_NOINFO, 0, (DWORD)&info);
}

void CChatInfoManagerImp::TalkTo(const char* pszTargetName, const char* pszMsg, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszTargetName && strlen(pszTargetName) > 0)
		return;

	MAP_CHATINFO::iterator it = m_setChatInfo[eChatType].find(pszTargetName);
	if (it == m_setChatInfo[eChatType].end())
		return;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	const char* pszSession = this->GetSessionName(pszTargetName, eChatType);
	for (std::vector<CDlgChat*>::iterator itDlg = m_setDlg.begin(); itDlg != m_setDlg.end(); itDlg++)
	{
		CDlgChat* pDlg = *itDlg;
		if (strcmp(pszSession, pDlg->GetName()) == 0 && pDlg->GetType() == eChatType)
		{
			char szMsg[264] = "";
			strcpy(szMsg, pszMsg);
			CHAT_TEXT_FUNC pFunc = g_objChatInfoManager.GetSendFunc();
			if (pFunc && pFunc(pszMsg, szMsg, 256))
			{
				char szTemp[264] = "";
				strcpy(szTemp, szMsg + strlen(szMsg) - 3);
				strcat(szTemp, szMsg);
				strcpy(szMsg, szTemp);
			}
			this->AddDlgMsg(pDlg, this->GetHeroName(), pszTargetName, pDlg->GetLook(), szMsg, eChatType, true);
			return;
		}
	}
}

BOOL CChatInfoManagerImp::DelChatInfo(const char* pszName, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX)
		return false;

	MAP_CHATINFO& setChatInfo = m_setChatInfo[eChatType];
	MAP_CHATINFO::iterator it = setChatInfo.find(pszName);
	if (it == setChatInfo.end())
		return false;

	IChatInfo* pInfo = it->second;
	CHAT_NOTIFY_INFO info;
	info.nType = eChatType;
	strcpy(info.szName, pInfo->GetName());
	this->Notify(CHAT_NOTIFY_DELSESSIONFIRST, 0, (DWORD)&info);
	this->Notify(CHAT_NOTIFY_DELSESSION, 0, (DWORD)&info);
	if (pInfo)
		delete pInfo;
	setChatInfo.erase(it);
	return true;
}

const char* CChatInfoManagerImp::GetLastMsg()
{
	int eChatType = this->GetCurType();
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX)
		return NULL;

	std::string strName = this->GetCurName();
	MAP_CHATINFO::iterator it = m_setChatInfo[eChatType].find(strName);
	if (it == m_setChatInfo[eChatType].end())
		return NULL;

	IChatInfo* pInfo = it->second;
	WORD wAmount = pInfo->GetMsgAmount();
	if (wAmount == 0)
		return NULL;
	return pInfo->GetMsg(wAmount - 1);
}

WORD CChatInfoManagerImp::GetMsgAmount(const char* pszName, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszName && strlen(pszName) > 0)
		return 0;

	MAP_CHATINFO::iterator it = m_setChatInfo[eChatType].find(pszName);
	if (it == m_setChatInfo[eChatType].end())
		return 0;
	return it->second->GetMsgAmount();
}

const char* CChatInfoManagerImp::GetMsg(const char* pszName, WORD wIndex, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszName && strlen(pszName) > 0)
		return NULL;

	MAP_CHATINFO::iterator it = m_setChatInfo[eChatType].find(pszName);
	if (it == m_setChatInfo[eChatType].end())
		return NULL;
	IChatInfo* pInfo = it->second;
	WORD wAmount = pInfo->GetMsgAmount();
	return pInfo->GetMsg(wIndex % wAmount);
}

DWORD CChatInfoManagerImp::GetLook(const char* pszName, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszName && strlen(pszName) > 0)
		return 0;

	MAP_CHATINFO::iterator it = m_setChatInfo[eChatType].find(pszName);
	if (it == m_setChatInfo[eChatType].end())
		return 0;
	return it->second->GetLook();
}

IChatInfo* CChatInfoManagerImp::GetChatInfo(const char* pszName, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszName && strlen(pszName) > 0)
		return NULL;

	MAP_CHATINFO::iterator it = m_setChatInfo[eChatType].find(pszName);
	if (it == m_setChatInfo[eChatType].end())
		return NULL;
	return it->second;
}

void CChatInfoManagerImp::Destroy()
{
	for (int i = E_CHATTYPE_PRIVATE; i < E_CHATTYPE_MAX; i++)
	{
		MAP_CHATINFO& setChatInfo = m_setChatInfo[i];
		for (MAP_CHATINFO::iterator it = setChatInfo.begin(); it != setChatInfo.end(); it++)
			SAFE_DELETE(it->second);
		setChatInfo.clear();
	}
	m_pMuteWords = NULL;
}

void CChatInfoManagerImp::ResetDlg()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		CDlgChat* pDlg = *it;
		pDlg->DestroyWindow();
		SAFE_DELETE(pDlg);
	}
	if (m_pDlgList)
		m_pDlgList->DestroyWindow();
	SAFE_DELETE(m_pDlgList);
	m_setDlg.clear();
	m_setHideDlg.clear();
	m_setActiveDlg.clear();
	m_bShow = 1;
}

const char* CChatInfoManagerImp::GetCurName()
{
	if (m_strCurName.empty())
		return NULL;
	return m_strCurName.c_str();
}

DWORD CChatInfoManagerImp::GetCurLook()
{
	return m_dwCurLook;
}

int CChatInfoManagerImp::GetCurState()
{
	return m_nCurState;
}

int CChatInfoManagerImp::GetCurType()
{
	return m_nCurType;
}

void CChatInfoManagerImp::CloseDlg(CDlgChat* pDlg)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	this->DelActiveDlg(pDlg);
	for (std::vector<CDlgChat*>::iterator itHide = m_setHideDlg.begin(); itHide != m_setHideDlg.end(); itHide++)
	{
		if (*itHide == pDlg)
		{
			m_setHideDlg.erase(itHide);
			break;
		}
	}
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		if (*it == pDlg)
		{
			pDlg->DestroyWindow();
			SAFE_DELETE(pDlg);
			m_setDlg.erase(it);
			return;
		}
	}
}

void CChatInfoManagerImp::ShowDlg(CDlgChat* pDlg, int nCmdShow)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CDlgChat* pFound = this->FindDlg(pDlg);
	if (pFound)
		pFound->ShowWindow(nCmdShow);
}

void CChatInfoManagerImp::ShowDlgByHwnd(HWND hWnd, int nCmdShow)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CDlgChat* pFound = this->FindDlgByHwnd(hWnd);
	if (pFound)
		pFound->ShowWindow(nCmdShow);
}

CDlgChat* CChatInfoManagerImp::FindDlg(CDlgChat* pDlg)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		if (*it == pDlg)
			return *it;
	}
	return NULL;
}

CDlgChat* CChatInfoManagerImp::FindDlgByHwnd(HWND hWnd)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		if ((*it)->GetSafeHwnd() == hWnd)
			return *it;
	}
	return NULL;
}

void CChatInfoManagerImp::EnableDlg(CDlgChat* pDlg, BOOL bEnable)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CDlgChat* pFound = this->FindDlg(pDlg);
	if (pFound)
		pFound->EnableWindow(bEnable);
}

void CChatInfoManagerImp::EnableDlgByHwnd(HWND hWnd, BOOL bEnable)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	CDlgChat* pFound = this->FindDlgByHwnd(hWnd);
	if (pFound)
		pFound->EnableWindow(bEnable);
}

BOOL CChatInfoManagerImp::IsHide()
{
	return m_bShow == 0;
}

void CChatInfoManagerImp::ToggleShow()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (m_bShow == 0)
	{
		for (std::vector<CDlgChat*>::iterator it = m_setHideDlg.begin(); it != m_setHideDlg.end(); it++)
		{
			if ((*it)->GetSafeHwnd())
				(*it)->ShowWindow(SW_SHOWNORMAL);
		}
		m_setHideDlg.clear();
		m_bShow = 1;
	}
	else
	{
		for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
		{
			CDlgChat* pDlg = *it;
			if (pDlg->GetSafeHwnd() && ::IsWindowVisible(pDlg->m_hWnd))
			{
				m_setHideDlg.push_back(pDlg);
				pDlg->ShowWindow(SW_HIDE);
			}
		}
		m_bShow = 0;
	}
}

void CChatInfoManagerImp::AddDlgMsg(CDlgChat* pDlg, const char* pszName, const char* pszSender, DWORD dwLook, const char* pszMsg,
									int eChatType, BOOL bSelf)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	char szText[1024];
	sprintf(szText, this->GetString(E_STR_TALKTO), pszName, pszSender);
	pDlg->AddMsg(szText, pszMsg, bSelf);
	if (pDlg->GetSafeHwnd())
		pDlg->Refresh();
	pDlg->SetSpeaker(pszName);
	pDlg->SetLook(dwLook);
	this->AddActiveDlg(pDlg);
}

void CChatInfoManagerImp::ShowMsg(const char* pszName, const char* pszSender, DWORD dwLook, const char* pszMsg, int eChatType)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (!m_pDlgList)
		this->CreateListDlg();

	const char* pszSession = this->GetSessionName(pszName, eChatType);
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		CDlgChat* pDlg = *it;
		if (strcmp(pszSession, pDlg->GetName()) == 0 && pDlg->GetType() == eChatType)
		{
			this->AddDlgMsg(pDlg, pszName, pszSender, dwLook, pszMsg, eChatType, false);
			return;
		}
	}

	CDlgChat* pDlg = new CDlgChat(NULL);
	m_setDlg.push_back(pDlg);
	pDlg->Init(pszSession, dwLook, eChatType);
	this->AddDlgMsg(pDlg, pszName, pszSender, dwLook, pszMsg, eChatType, false);
}

HWND CChatInfoManagerImp::OpenSession(const char* pszName, DWORD dwLook, int eChatType, int x, int y)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszName && strlen(pszName) > 0)
		return NULL;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	const char* pszSession = this->GetSessionName(pszName, eChatType);
	CHAT_NOTIFY_INFO info;
	strcpy(info.szName, pszName);
	info.nType = eChatType;
	info.dwLook = dwLook;

	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		CDlgChat* pDlg = *it;
		if (strcmp(pszSession, pDlg->GetName()) == 0 && pDlg->GetType() == eChatType)
		{
			if (!pDlg->GetSafeHwnd())
			{
				CWnd* pParent = CWnd::FromHandle(m_hParentWnd);
				pDlg->Create(CDlgChat::IDD, pParent);
				pDlg->SetOwner(pParent);
			}
			CRect rect;
			::GetWindowRect(pDlg->m_hWnd, rect);
			pDlg->MoveWindow(x, y, rect.Width(), rect.Height(), TRUE);
			pDlg->ShowWindow(SW_SHOWNORMAL);
			this->DelActiveDlg(pDlg);
			this->Notify(CHAT_NOTIFY_OPENDLG, 0, (DWORD)&info);
			return pDlg->GetSafeHwnd();
		}
	}

	if (!m_pDlgList)
		this->CreateListDlg();

	MAP_CHATINFO& setChatInfo = m_setChatInfo[eChatType];
	CChatInfo* pInfo = NULL;
	MAP_CHATINFO::iterator itInfo = setChatInfo.find(pszName);
	if (itInfo != setChatInfo.end())
	{
		pInfo = itInfo->second;
	}
	else
	{
		pInfo = new (std::nothrow) CChatInfo;
		pInfo->Init(pszName, dwLook);
		setChatInfo[pszName] = pInfo;
		this->Notify(CHAT_NOTIFY_ADDSESSION, 0, (DWORD)&info);
	}

	CDlgChat* pDlg = new CDlgChat(NULL);
	pDlg->Init(pszSession, dwLook, eChatType);
	CWnd* pParent = CWnd::FromHandle(m_hParentWnd);
	pDlg->Create(CDlgChat::IDD, pParent);
	pDlg->SetOwner(pParent);
	CRect rect;
	::GetWindowRect(pDlg->m_hWnd, rect);
	pDlg->MoveWindow(x, y, rect.Width(), rect.Height(), TRUE);
	pDlg->ShowWindow(SW_SHOWNORMAL);
	this->DelActiveDlg(pDlg);
	this->Notify(CHAT_NOTIFY_OPENDLG, 0, (DWORD)&info);
	m_setDlg.push_back(pDlg);
	if (eChatType == E_CHATTYPE_PRIVATE && !pInfo->GetData())
		this->Notify(CHAT_NOTIFY_NOINFO, 0, (DWORD)&info);
	return pDlg->GetSafeHwnd();
}

BOOL CChatInfoManagerImp::IsSessionVisible(const char* pszSessionName, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszSessionName && strlen(pszSessionName) > 0)
		return false;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		CDlgChat* pDlg = *it;
		if (strcmp(pszSessionName, pDlg->GetName()) == 0 && pDlg->GetType() == eChatType)
		{
			if (pDlg->GetSafeHwnd() && ::IsWindowVisible(pDlg->m_hWnd))
				return true;
			return false;
		}
	}
	return false;
}

int CChatInfoManagerImp::CheckFocus()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		CDlgChat* pDlg = *it;
		if (pDlg->GetFocusState())
		{
			m_pFocusDlg = pDlg;
			return pDlg->GetFocusState();
		}
	}
	return 0;
}

CDlgChat* CChatInfoManagerImp::GetFocusDlg()
{
	return m_pFocusDlg;
}

LRESULT CALLBACK CChatInfoManagerImp::KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	BYTE abyKeyState[256];
	::GetKeyboardState(abyKeyState);
	if (wParam == VK_RETURN)
	{
		if (g_objChatInfoManager.CheckFocus() == 0 || g_objChatInfoManager.CheckFocus() == 1)
			return ::CallNextHookEx(s_hHook, nCode, wParam, lParam);
		g_objChatInfoManager.GetFocusDlg()->OnReturn();
		return 1;
	}
	else if (wParam >= '0' && wParam <= '9')
	{
		if (g_objChatInfoManager.CheckFocus() == 1)
			return 0;
	}
	else if (wParam == 0xC0)
	{
		if (abyKeyState[VK_MENU] & 0x80)
		{
			g_objChatInfoManager.ToggleShow();
			return 1;
		}
	}
	else if ((wParam == 'Z' && (abyKeyState[VK_LCONTROL] & 0x80) && (abyKeyState[VK_LMENU] & 0x80))
			|| (wParam == 'S' && (abyKeyState[VK_MENU] & 0x80)))
	{
		if (::timeGetTime() - s_dwHotKey >= 200)
		{
			s_dwHotKey = ::timeGetTime();
			CDlgChat* pDlg = g_objChatInfoManager.GetActiveDlg();
			if (pDlg)
			{
				CHAT_NOTIFY_INFO info;
				strcpy(info.szName, pDlg->GetName());
				info.nType = pDlg->GetType();
				info.dwLook = pDlg->GetLook();
				g_objChatInfoManager.Notify(CHAT_NOTIFY_HOTKEY, 0, (DWORD)&info);
				return 1;
			}
		}
		return ::CallNextHookEx(s_hHook, nCode, wParam, lParam);
	}
	return ::CallNextHookEx(s_hHook, nCode, wParam, lParam);
}

void CChatInfoManagerImp::Init()
{
	if (!s_bInit)
	{
		g_objBmpManager.Init();
		g_objChatGui.Init();
		s_bInit = true;
	}
}

void CChatInfoManagerImp::Create(const char* pszHeroName, DWORD dwHeroFace)
{
	if (!pszHeroName)
		return;

	m_strHeroName = pszHeroName;
	m_dwHeroFace = dwHeroFace;
	s_hHook = ::SetWindowsHookExA(WH_KEYBOARD, CChatInfoManagerImp::KeyboardProc, NULL, ::GetCurrentThreadId());
	this->ResetDlg();
}

void CChatInfoManagerImp::Release()
{
	this->ResetDlg();
	if (s_hHook)
		::UnhookWindowsHookEx(s_hHook);
	s_hHook = NULL;
}

const char* CChatInfoManagerImp::GetHeroName()
{
	return m_strHeroName.c_str();
}

DWORD CChatInfoManagerImp::GetHeroFace()
{
	return m_dwHeroFace;
}

void CChatInfoManagerImp::SetHeroFace(DWORD dwFace)
{
	m_dwHeroFace = dwFace;
}

void CChatInfoManagerImp::Notify(int nType, DWORD dwData, DWORD dwParam)
{
	for (std::vector<IChatNotify*>::iterator it = m_setNotify.begin(); it != m_setNotify.end(); it++)
		(*it)->OnChatNotify(nType, dwData, dwParam);
}

void CChatInfoManagerImp::AddNotify(IChatNotify* pNotify)
{
	BOOL bFound = false;
	for (std::vector<IChatNotify*>::iterator it = m_setNotify.begin(); it != m_setNotify.end(); it++)
	{
		if (*it == pNotify)
			bFound = true;
	}
	if (!bFound)
		m_setNotify.push_back(pNotify);
}

void CChatInfoManagerImp::RemoveNotify(IChatNotify* pNotify)
{
	for (std::vector<IChatNotify*>::iterator it = m_setNotify.begin(); it != m_setNotify.end(); it++)
	{
		if (*it == pNotify)
		{
			m_setNotify.erase(it);
			return;
		}
	}
}

void CChatInfoManagerImp::CreateListDlg()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (!m_pDlgList)
	{
		CWnd* pParent = CWnd::FromHandle(m_hParentWnd);
		m_pDlgList = new CDlgChatList(pParent);
		m_pDlgList->Create(CDlgChatList::IDD, pParent);
		m_pDlgList->ShowWindow(SW_HIDE);
	}
}

void CChatInfoManagerImp::ToggleList(int x, int y)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (!m_pDlgList)
		this->CreateListDlg();
	if (::IsWindowVisible(m_pDlgList->m_hWnd))
	{
		m_pDlgList->ShowWindow(SW_HIDE);
	}
	else
	{
		CRect rect;
		::GetWindowRect(m_pDlgList->m_hWnd, rect);
		m_pDlgList->MoveWindow(x, y, rect.Width(), rect.Height(), TRUE);
		m_pDlgList->ShowWindow(SW_SHOWNORMAL);
	}
}

void CChatInfoManagerImp::SetParentWnd(HWND hWnd)
{
	m_hParentWnd = hWnd;
}

const char* CChatInfoManagerImp::GetString(int nType)
{
	IF_NOT(nType >= E_STR_TALKTO && nType <E_STR_MAX)
		return NULL;
	return m_setStr[nType].c_str();
}
void CChatInfoManagerImp::SetString(int nType, const char* pszStr)
{
	IF_NOT(nType >= E_STR_TALKTO && nType <E_STR_MAX)
		return;
	m_setStr[nType] = pszStr;
}
const char* CChatInfoManagerImp::GetSessionName(const char* pszName, int eChatType)
{
	static char szSessionName[256];
	if (eChatType == E_CHATTYPE_PRIVATE)
		strcpy(szSessionName, pszName);
	else if (eChatType == E_CHATTYPE_TEAM)
		strcpy(szSessionName, this->GetString(E_STR_TEAM));
	return szSessionName;
}
void CChatInfoManagerImp::CloseSession(const char* pszSessionName, int eChatType)
{
	IF_NOT(eChatType >= E_CHATTYPE_PRIVATE && eChatType < E_CHATTYPE_MAX && pszSessionName && strlen(pszSessionName) > 0)
		return;

	MAP_CHATINFO& setChatInfo = m_setChatInfo[eChatType];
	if (eChatType == E_CHATTYPE_PRIVATE)
	{
		MAP_CHATINFO::iterator it = setChatInfo.find(pszSessionName);
		if (it != setChatInfo.end())
		{
			CChatInfo* pInfo = it->second;
			SAFE_DELETE(pInfo);
			setChatInfo.erase(it);
		}
	}
	else
	{
		for (MAP_CHATINFO::iterator it = setChatInfo.begin(); it != setChatInfo.end(); it++)
		{
			CChatInfo* pInfo = it->second;
			SAFE_DELETE(pInfo);
		}
		setChatInfo.clear();
	}

	CHAT_NOTIFY_INFO info;
	info.nType = eChatType;
	strcpy(info.szName, pszSessionName);
	this->Notify(CHAT_NOTIFY_DELSESSIONFIRST, 0, (DWORD)&info);
	this->Notify(CHAT_NOTIFY_DELSESSION, 0, (DWORD)&info);
}

CDlgChat* CChatInfoManagerImp::GetActiveDlg()
{
	if (m_setActiveDlg.begin() == m_setActiveDlg.end())
		return NULL;
	return *m_setActiveDlg.begin();
}

void CChatInfoManagerImp::DelActiveDlg(CDlgChat* pDlg)
{
	for (std::vector<CDlgChat*>::iterator it = m_setActiveDlg.begin(); it != m_setActiveDlg.end(); it++)
	{
		if (*it == pDlg)
		{
			m_setActiveDlg.erase(it);
			return;
		}
	}
}

void CChatInfoManagerImp::AddActiveDlg(CDlgChat* pDlg)
{
	for (std::vector<CDlgChat*>::iterator it = m_setActiveDlg.begin(); it != m_setActiveDlg.end(); it++)
	{
		if (*it == pDlg)
			return;
	}
	m_setActiveDlg.push_back(pDlg);
}

void CChatInfoManagerImp::SetChatInfo(const char* pszName, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, DWORD dw6, const char* psz7,
									  const char* psz8, const char* psz9, DWORD dw10)
{
	if (!pszName || !psz7 || !psz8 || !psz9)
		return;

	MAP_CHATINFO::iterator it = m_setChatInfo[E_CHATTYPE_PRIVATE].find(pszName);
	if (it == m_setChatInfo[E_CHATTYPE_PRIVATE].end())
		return;
	CChatInfo* pInfo = it->second;
	if (!pInfo)
		return;

	char szText7[128] = "";
	char szText8[128] = "";
	if (strcmp(psz7, "#") != 0)
	{
		int i = 0;
		while (*(++psz7))
			szText7[i++] = *psz7;
		szText7[i] = 0;
	}
	if (strcmp(psz8, "#") != 0)
	{
		int i = 0;
		while (*(++psz8))
			szText8[i++] = *psz8;
		szText8[i] = 0;
	}
	pInfo->SetInfo(dw2, dw3, dw4, dw5, dw6, szText7, szText8, psz9, dw10);
	pInfo->SetData(1);
	g_objChatInfoManager.Notify(CHAT_NOTIFY_SETINFO, 0, 0);
}

void CChatInfoManagerImp::NotifyClose()
{
	this->Notify(CHAT_NOTIFY_CLOSE, 0, 0);
}

void CChatInfoManagerImp::SetTextFunc(CHAT_TEXT_FUNC pFun)
{
	IF_NOT(pFun)
		return;
	m_pTextFunc = pFun;
}
CHAT_TEXT_FUNC CChatInfoManagerImp::GetTextFunc()
{
	return m_pTextFunc;
}
void CChatInfoManagerImp::SetSendFunc(CHAT_TEXT_FUNC pFun)
{
	IF_NOT(pFun)
		return;
	m_pSendFunc = pFun;
}

CHAT_TEXT_FUNC CChatInfoManagerImp::GetSendFunc()
{
	return m_pSendFunc;
}

BOOL CChatInfoManagerImp::CloseChatDlg(const char* pszSessionName, int eChatType)
{
	for (std::vector<CDlgChat*>::iterator it = m_setDlg.begin(); it != m_setDlg.end(); it++)
	{
		CDlgChat* pDlg = *it;
		if (pDlg->GetType() == eChatType && (eChatType == E_CHATTYPE_TEAM || strcmp(pDlg->GetName(), pszSessionName) == 0))
		{
			pDlg->Close();
			return true;
		}
	}
	return false;
}

BOOL CChatInfoManagerImp::PreTranslateMessage(MSG* pMsg)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return theApp.PreTranslateMessage(pMsg);
}

void CChatInfoManagerImp::SetFlag(bool bFlag)
{
	m_bFlag = bFlag;
}

bool CChatInfoManagerImp::GetFlag()
{
	return m_bFlag;
}

std::vector<WCHAR*>* CChatInfoManagerImp::GetMuteWords()
{
	return m_pMuteWords;
}

void CChatInfoManagerImp::SetMuteWords(std::vector<WCHAR*>* pWords)
{
	m_pMuteWords = pWords;
}
