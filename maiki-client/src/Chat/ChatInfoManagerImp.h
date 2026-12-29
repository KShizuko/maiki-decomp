#if !defined(MK_CHAT_CHATINFOMANAGERIMP_H)
#define MK_CHAT_CHATINFOMANAGERIMP_H

#include "IChatInfoManager.h"
#include <string>
#include <vector>
#include <map>
#include <list>

class CDlgChat;
class CDlgChatList;

struct CHAT_INFO_DATA
{
	DWORD		dwInfo[5];
	std::string	strInfo[3];
	DWORD		dwInfo5;

	CHAT_INFO_DATA()	{ this->Reset(); }
	void	Reset();
};

class CChatInfo : public IChatInfo
{
public:
	CChatInfo();
	~CChatInfo();

public:
	virtual const char*	GetLastMsg();
	virtual int			GetMsgAmount();
	virtual const char*	GetMsg(WORD wIndex);
	virtual DWORD		GetLook();
	virtual const char*	GetName();
	virtual DWORD		GetData();
	virtual void		SetData(DWORD dwData);
	virtual void		SetInfo(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, const char* psz1, const char* psz2,
								const char* psz3, DWORD dw6);

public:
	virtual void		Init(const char* pszName, DWORD dwLook);
	virtual void		AddMsg(const char* pszSender, const char* pszMsg);
	virtual void		SetLook(DWORD dwLook);

	friend class CDlgChat;

protected:
	DWORD			m_dwLook;
	std::string		m_strName;
	std::vector< std::pair<std::string, std::string> >	m_setMsg;
	CHAT_INFO_DATA	m_info;
	DWORD			m_dwData;
};

typedef std::map<std::string, CChatInfo*>	MAP_CHATINFO;

class CChatInfoManagerImp : public IChatInfoManager
{
public:
	CChatInfoManagerImp();
	~CChatInfoManagerImp();

public:
	virtual void		AddChatMsg(const char* pszName, const char* pszSender, const char* pszMsg, DWORD dwLook, int eChatType,
									int nState);
	virtual void		TalkTo(const char* pszTargetName, const char* pszMsg, int eChatType);
	virtual const char*	GetLastMsg();
	virtual const char*	GetCurName();
	virtual int			GetCurType();
	virtual DWORD		GetCurLook();
	virtual int			GetCurState();
	virtual WORD		GetMsgAmount(const char* pszName, int eChatType);
	virtual const char*	GetMsg(const char* pszName, WORD wIndex, int eChatType);
	virtual DWORD		GetLook(const char* pszName, int eChatType);
	virtual IChatInfo*	GetChatInfo(const char* pszName, int eChatType);
	virtual BOOL		DelChatInfo(const char* pszName, int eChatType);
	virtual const char*	GetSessionName(const char* pszName, int eChatType);
	virtual void		CloseSession(const char* pszSessionName, int eChatType);
	virtual void		Destroy();
	virtual void		ToggleShow();
	virtual BOOL		IsHide();
	virtual void		ToggleList(int x, int y);
	virtual BOOL		IsSessionVisible(const char* pszSessionName, int eChatType);
	virtual HWND		OpenSession(const char* pszName, DWORD dwLook, int eChatType, int x, int y);
	virtual void		AddNotify(IChatNotify* pNotify);
	virtual void		RemoveNotify(IChatNotify* pNotify);
	virtual void		Notify(int nType, DWORD dwData, DWORD dwParam);
	virtual void		Init();
	virtual void		Create(const char* pszHeroName, DWORD dwHeroFace);
	virtual void		Release();
	virtual void		SetParentWnd(HWND hWnd);
	virtual void		SetHeroFace(DWORD dwFace);
	virtual const char*	GetString(int nType);
	virtual void		SetChatInfo(const char* pszName, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, DWORD dw6, const char* psz7,
									const char* psz8, const char* psz9, DWORD dw10);
	virtual void		NotifyClose();
	virtual void		SetTextFunc(CHAT_TEXT_FUNC pFun);
	virtual void		SetSendFunc(CHAT_TEXT_FUNC pFun);
	virtual int			CheckFocus();
	virtual BOOL		PreTranslateMessage(MSG* pMsg);
	virtual BOOL		CloseChatDlg(const char* pszSessionName, int eChatType);
	virtual void		SetFlag(bool bFlag);
	virtual void		SetMuteWords(std::vector<WCHAR*>* pWords);
	virtual std::vector<WCHAR*>*	GetMuteWords();

public:
	virtual void		GetChatInfoList(std::list<IChatInfo*>& setInfo, int eChatType);
	virtual void		CloseDlg(CDlgChat* pDlg);
	virtual void		ShowDlgByHwnd(HWND hWnd, int nCmdShow);
	virtual void		ShowDlg(CDlgChat* pDlg, int nCmdShow);
	virtual void		EnableDlgByHwnd(HWND hWnd, BOOL bEnable);
	virtual void		EnableDlg(CDlgChat* pDlg, BOOL bEnable);
	virtual CDlgChat*	FindDlgByHwnd(HWND hWnd);
	virtual CDlgChat*	FindDlg(CDlgChat* pDlg);

public:
	void			ResetDlg();
	void			AddDlgMsg(CDlgChat* pDlg, const char* pszName, const char* pszSender, DWORD dwLook, const char* pszMsg,
								int eChatType, BOOL bSelf);
	void			ShowMsg(const char* pszName, const char* pszSender, DWORD dwLook, const char* pszMsg, int eChatType);
	CDlgChat*		GetFocusDlg();
	static LRESULT CALLBACK	KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
	const char*		GetHeroName();
	DWORD			GetHeroFace();
	void			CreateListDlg();
	void			SetString(int nType, const char* pszStr);
	CDlgChat*		GetActiveDlg();
	void			DelActiveDlg(CDlgChat* pDlg);
	void			AddActiveDlg(CDlgChat* pDlg);
	CHAT_TEXT_FUNC	GetTextFunc();
	CHAT_TEXT_FUNC	GetSendFunc();
	bool			GetFlag();

	friend class CDlgChat;

protected:
	MAP_CHATINFO				m_setChatInfo[E_CHATTYPE_MAX];
	int							m_nCurType;
	std::string					m_strCurName;
	DWORD						m_dwCurLook;
	int							m_nCurState;
	std::vector<CDlgChat*>		m_setDlg;
	std::string					m_strHeroName;
	DWORD						m_dwHeroFace;
	CDlgChat*					m_pFocusDlg;
	CDlgChatList*				m_pDlgList;
	BOOL						m_bShow;
	std::vector<CDlgChat*>		m_setHideDlg;
	std::string					m_setStr[E_STR_MAX];
	HWND						m_hParentWnd;
	std::vector<IChatNotify*>	m_setNotify;
	std::vector<CDlgChat*>		m_setActiveDlg;
	CHAT_TEXT_FUNC				m_pTextFunc;
	CHAT_TEXT_FUNC				m_pSendFunc;
	bool						m_bFlag;
	std::vector<WCHAR*>*		m_pMuteWords;
};

extern CChatInfoManagerImp	g_objChatInfoManager;

#endif
