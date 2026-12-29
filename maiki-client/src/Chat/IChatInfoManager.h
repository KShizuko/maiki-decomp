#if !defined(MK_CHAT_ICHATINFOMANAGER_H)
#define MK_CHAT_ICHATINFOMANAGER_H

#include <windows.h>
#include <vector>

#ifdef CHAT_EXPORTS
#define CHAT_API __declspec(dllexport)
#else
#define CHAT_API __declspec(dllimport)
#endif

enum
{
	E_CHATTYPE_PRIVATE = 0,
	E_CHATTYPE_TEAM,
	E_CHATTYPE_MAX,
};

enum
{
	E_CHATSTATE_NODLG = 2,
};

enum
{
	E_STR_TALKTO = 0,
	E_STR_TEAM,
	E_STR_EVERYBODY,
	E_STR_CHATWITH,
	E_STR_KNIGHTAGE,
	E_STR_FAMILY,
	E_STR_KING,
	E_STR_QUEEN,
	E_STR_DUKE,
	E_STR_MARQUIS,
	E_STR_EARL,
	E_STR_VISCOUNT,
	E_STR_LORD,
	E_STR_MAX,
};

typedef int (*CHAT_TEXT_FUNC)(const char* pszText, char* pszBuf, int nBufSize);

enum
{
	CHAT_NOTIFY_ADDSESSION		= 1,
	CHAT_NOTIFY_ADDMSG			= 2,
	CHAT_NOTIFY_DELSESSION		= 3,
	CHAT_NOTIFY_OPENDLG			= 4,
	CHAT_NOTIFY_SETINFO			= 6,
	CHAT_NOTIFY_CLOSE			= 7,
	CHAT_NOTIFY_DELSESSIONFIRST	= 0xCE,
	CHAT_NOTIFY_HOTKEY			= 0xCF,
	CHAT_NOTIFY_NOINFO			= 0xD1,
	CHAT_NOTIFY_NODLG			= 0xD6,
};

struct CHAT_NOTIFY_INFO
{
	int		nType;
	char	szName[256];
	char	szMsg[1024];
	DWORD	dwLook;
	int		nState;
};

class IChatNotify
{
public:
	virtual void	OnChatNotify(int nType, DWORD dwData, DWORD dwParam) = 0;
};

class IChatInfo
{
public:
	virtual const char*	GetLastMsg() = 0;
	virtual int			GetMsgAmount() = 0;
	virtual const char*	GetMsg(WORD wIndex) = 0;
	virtual DWORD		GetLook() = 0;
	virtual const char*	GetName() = 0;
	virtual DWORD		GetData() = 0;
	virtual void		SetData(DWORD dwData) = 0;
	virtual void		SetInfo(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, const char* psz1, const char* psz2,
								const char* psz3, DWORD dw6) = 0;
};

class IChatInfoManager
{
public:
	virtual void		AddChatMsg(const char* pszName, const char* pszSender, const char* pszMsg, DWORD dwLook, int eChatType,
									int nState) = 0;
	virtual void		TalkTo(const char* pszTargetName, const char* pszMsg, int eChatType) = 0;
	virtual const char*	GetLastMsg() = 0;
	virtual const char*	GetCurName() = 0;
	virtual int			GetCurType() = 0;
	virtual DWORD		GetCurLook() = 0;
	virtual int			GetCurState() = 0;
	virtual WORD		GetMsgAmount(const char* pszName, int eChatType) = 0;
	virtual const char*	GetMsg(const char* pszName, WORD wIndex, int eChatType) = 0;
	virtual DWORD		GetLook(const char* pszName, int eChatType) = 0;
	virtual IChatInfo*	GetChatInfo(const char* pszName, int eChatType) = 0;
	virtual BOOL		DelChatInfo(const char* pszName, int eChatType) = 0;
	virtual const char*	GetSessionName(const char* pszName, int eChatType) = 0;
	virtual void		CloseSession(const char* pszSessionName, int eChatType) = 0;
	virtual void		Destroy() = 0;
	virtual void		ToggleShow() = 0;
	virtual BOOL		IsHide() = 0;
	virtual void		ToggleList(int x, int y) = 0;
	virtual BOOL		IsSessionVisible(const char* pszSessionName, int eChatType) = 0;
	virtual HWND		OpenSession(const char* pszName, DWORD dwLook, int eChatType, int x, int y) = 0;
	virtual void		AddNotify(IChatNotify* pNotify) = 0;
	virtual void		RemoveNotify(IChatNotify* pNotify) = 0;
	virtual void		Notify(int nType, DWORD dwData, DWORD dwParam) = 0;
	virtual void		Init() = 0;
	virtual void		Create(const char* pszHeroName, DWORD dwHeroFace) = 0;
	virtual void		Release() = 0;
	virtual void		SetParentWnd(HWND hWnd) = 0;
	virtual void		SetHeroFace(DWORD dwFace) = 0;
	virtual const char*	GetString(int nType) = 0;
	virtual void		SetChatInfo(const char* pszName, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, DWORD dw6, const char* psz7,
									const char* psz8, const char* psz9, DWORD dw10) = 0;
	virtual void		NotifyClose() = 0;
	virtual void		SetTextFunc(CHAT_TEXT_FUNC pFun) = 0;
	virtual void		SetSendFunc(CHAT_TEXT_FUNC pFun) = 0;
	virtual int			CheckFocus() = 0;
	virtual BOOL		PreTranslateMessage(MSG* pMsg) = 0;
	virtual BOOL		CloseChatDlg(const char* pszSessionName, int eChatType) = 0;
	virtual void		SetFlag(bool bFlag) = 0;
	virtual void		SetMuteWords(std::vector<WCHAR*>* pWords) = 0;
	virtual std::vector<WCHAR*>*	GetMuteWords() = 0;
};

extern "C" CHAT_API IChatInfoManager*	ChaterInfoMgrQuery();
extern "C" CHAT_API void				ChatInfoManagerDestroy();

#endif
