#if !defined(AFX_NEWSMANAGER_H__INCLUDED_)
#define AFX_NEWSMANAGER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "../HttpNews/IHttpNewsManager.h"

struct NewsChannelNews
{
	int						nChannel;
	std::vector<NewsItem>	setItem;
};
typedef std::vector<NewsChannelNews> VECTOR_NEWSCHANNEL;

class CNewsManager
{
public:
	CNewsManager();
	virtual ~CNewsManager();

	void					Reset		();
	void					StopLoad	();
	void					ShowNews	();
	void					KeepNews	();
	void					TalkNews	();
	QUERYHTTPNEWSMANAGER	LoadModule	();
	void					Process		();
	void					OpenLink	(const char* pszUrl);
	void					StartLoad	();

private:
	static unsigned int		LoadThread	(void* pParam);

public:
	BOOL					m_bStop;
	HANDLE					m_hThread;
	VECTOR_NEWSCHANNEL		m_setNews;
	DWORD					m_dwFirstTime;
	DWORD					m_dwShowTime;
	DWORD					m_dwLoadTime;
	IHttpNewsManager*		m_pManager;
	std::string				m_strLink;
	std::string				m_strTitle;
	QUERYHTTPNEWSMANAGER	m_pfnQuery;
	HMODULE					m_hModule;
	std::string				m_strKeepTitle;
	std::string				m_strKeepLink;
	int						m_nEnable;
};

#endif
