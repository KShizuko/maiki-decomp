#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"
#include "NewsManager.h"
#include "BaseFunc.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
#include <process.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern CMyShellDlg* gpDlgShell ;

CNewsManager::CNewsManager()
{
	m_hThread	=(HANDLE)-1;
	m_pManager	=NULL;
	m_pfnQuery	=NULL;
	m_strLink	="";
	m_hModule	=NULL;
	RoleDataQueryEx()->GetCompatible("10000", &m_nEnable);
	this->Reset();
}

CNewsManager::~CNewsManager()
{
	if (m_hModule)
	{
		::FreeLibrary(m_hModule);
		m_hModule	=NULL;
		m_pfnQuery	=NULL;
	}
}

void CNewsManager::Reset()
{
	m_dwFirstTime	=0;
	m_dwShowTime	=0;
	m_dwLoadTime	=0;
	m_bStop			=0;
}

void CNewsManager::StopLoad()
{
	m_bStop	=1;
	if (m_pManager)
		m_pManager->Destroy();
}

void CNewsManager::ShowNews()
{
	if (m_setNews.size() == 0 || !m_nEnable)
		return;

	std::vector<NewsItem> setAll;
	int nAmount = m_setNews.size();
	for (int i = 0; i < nAmount; i++)
	{
		int nItems = m_setNews[i].setItem.size();
		for (int j = 0; j < nItems; j++)
			setAll.push_back(m_setNews[i].setItem[j]);
	}

	int nAll = setAll.size();
	int nIndex = rand() * nAll / 32768;
	if ((UINT)nIndex > setAll.size() - 1)
		nIndex = setAll.size() - 1;
	NewsItem* pItem = (setAll.empty() ? NULL : &setAll[0]) + nIndex;
	if (_stricmp(m_strLink.c_str(), pItem->szLink) == 0)
	{
		if (nIndex > 0)
			nIndex--;
		else
			nIndex = nAll - 1;
	}
	*pItem = *((setAll.empty() ? NULL : &setAll[0]) + nIndex);

	char szTitle[100] = "";
	::StrCopyLimit(szTitle, pItem->szTitle, 50);
	if (strlen(szTitle) < strlen(pItem->szTitle))
		strcat(szTitle, "...");

	m_strLink	=pItem->szLink;
	m_strTitle	=szTitle;

	char szMsg[256];
	sprintf(szMsg, GameDataSetQuery()->GetStr(143361), 2, 0, szTitle);
	g_objGameMsg.AddMsg(szMsg, _TXTATR_NORMAL + 18, 0xFF0000, 0, FALSE, false);
	gpDlgShell->m_DlgMain.m_DlgNewsList.AddNews(*pItem);
}

void CNewsManager::KeepNews()
{
	m_strKeepTitle	=m_strTitle;
	m_strKeepLink	=m_strLink;
}

void CNewsManager::TalkNews()
{
	char szWords[255] = "";
	strcpy(szWords, m_strKeepTitle.c_str());
	if (strlen(szWords) == 0)
		return;

	char szLink[256];
	strcpy(szLink, m_strKeepLink.c_str());
	for (UINT i = 0; i < strlen(szLink); i++)
		szLink[i] ^= 0x9A;

	char szHyLink[255] = "";
	sprintf(szHyLink, "HYLINK=%s", szLink);
	strcat(szWords, szHyLink);

	char szName[32] = "";
	gpDlgShell->m_DlgMain.m_DlgTalk.m_TalkNameEdt.GetWindowText(szName, 32);
	int nChannel = gpDlgShell->m_DlgMain.m_DlgTalk.GetTalkChannel();
	if (nChannel == _TXTATR_NORMAL + 17)
		return;

	if (strlen(szName) != 0)
		g_objHero.Talk(szName, szWords, NULL, 0xFFFFFF, nChannel, 0);
	else
		g_objHero.Talk((CPlayer*)NULL, szWords, NULL, 0xFFFFFF, nChannel, 0);
}

QUERYHTTPNEWSMANAGER CNewsManager::LoadModule()
{
	if (!m_pfnQuery)
	{
		m_hModule = ::LoadLibraryA("HttpNews.dll");
		if (m_hModule)
			m_pfnQuery = (QUERYHTTPNEWSMANAGER)::GetProcAddress(m_hModule, "QueryHttpNewsManager");
	}
	return m_pfnQuery;
}

void CNewsManager::Process()
{
	if (m_hThread != (HANDLE)-1)
		return;
	if (m_setNews.size() == 0)
		return;
	BOOL bNewsOn = gpDlgShell->m_DlgMain.m_DlgNewsChannel.m_bShowNews;
	if (!bNewsOn)
		return;

	if (m_dwFirstTime == 0)
	{
		m_dwFirstTime = ::GetTickCount();
		return;
	}
	if (::GetTickCount() - m_dwFirstTime < 1000)
		return;

	DWORD dwShowInterval = RoleDataQueryEx()->GetNewsChannel()->dwData[0];
	DWORD dwLoadInterval = RoleDataQueryEx()->GetNewsChannel()->dwData[1];
	if (m_dwShowTime == 0 || ::GetTickCount() - m_dwShowTime >= dwShowInterval)
	{
		this->ShowNews();
		m_dwShowTime = ::GetTickCount();
	}
	if (m_dwLoadTime > 0 && ::GetTickCount() - m_dwLoadTime >= dwLoadInterval)
	{
		this->StartLoad();
		m_dwLoadTime = ::GetTickCount();
	}
}

void CNewsManager::OpenLink(const char* pszUrl)
{
	if (pszUrl == NULL || strlen(pszUrl) == 0)
		return;

	NewsChannelData* pData = RoleDataQueryEx()->GetNewsChannel();
	int nAmount = pData->setText.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (strstr(pszUrl, pData->setText[i].c_str()))
		{
			if (pszUrl[0] != 0)
				::ShellExecuteA(NULL, NULL, pszUrl, NULL, NULL, SW_SHOW);
			return;
		}
	}
}

void CNewsManager::StartLoad()
{
	CDlgNewsChannel* pDlgChannel = &gpDlgShell->m_DlgMain.m_DlgNewsChannel;
	if (!pDlgChannel->m_bShowNews || !pDlgChannel->IsAnyChannel())
	{
		this->Reset();
		return;
	}
	if (!m_nEnable)
		return;

	if (!m_pManager)
	{
		QUERYHTTPNEWSMANAGER pfnQuery = this->LoadModule();
		if (!pfnQuery)
			return;
		m_pManager = pfnQuery();
		if (!m_pManager)
			return;
	}

	if (m_hThread != (HANDLE)-1)
	{
		this->StopLoad();
		::WaitForSingleObject(m_hThread, INFINITE);
		::CloseHandle(m_hThread);
		m_hThread = (HANDLE)-1;
	}
	m_bStop = 0;
	unsigned int uThreadID = 0;
	m_hThread = (HANDLE)_beginthreadex(NULL, 0, (unsigned (__stdcall*)(void*))CNewsManager::LoadThread, this, 0, &uThreadID);
}

unsigned int CNewsManager::LoadThread(void* pParam)
{
	try
	{
		CNewsManager* pThis = (CNewsManager*)pParam;
		if (pThis == NULL)
			return 0;

		CDlgNewsChannel* pDlgChannel = &gpDlgShell->m_DlgMain.m_DlgNewsChannel;
		NewsChannelData* pData = RoleDataQueryEx()->GetNewsChannel();
		pThis->m_setNews.clear();

		if (pThis->m_pManager == NULL)
		{
			QUERYHTTPNEWSMANAGER pfnQuery = pThis->LoadModule();
			if (pfnQuery == NULL)
				return 0;
			pThis->m_pManager = pfnQuery();
			if (pThis->m_pManager == NULL)
				return 0;
		}

		int nAmount = pData->setChannel.size();
		for (int i = 0; i < nAmount; i++)
		{
			if (pThis->m_bStop)
			{
				pThis->m_setNews.clear();
				break;
			}
			BOOL bChannel = pDlgChannel->GetChannel(i);
			if (!bChannel)
				continue;

			std::string strUrl = pData->setChannel[i].strText;
			if (strUrl.size() == 0)
				continue;

			NewsChannelNews infoNews;
			infoNews.nChannel = i;
			NewsItem* pItems = NULL;
			int nCount = 0;
			if (pThis->m_pManager->GetNews(strUrl.c_str(), &pItems, &nCount))
			{
				for (int j = 0; j < nCount; j++)
					infoNews.setItem.push_back(pItems[j]);
				pThis->m_setNews.push_back(infoNews);
			}
		}

		pThis->m_pManager->Destroy();
		pThis->m_pManager->Release();
		pThis->m_pManager = NULL;
		pThis->m_dwLoadTime = ::GetTickCount();
		pThis->m_hThread = (HANDLE)-1;
		return 0;
	}
	catch (_EXCEPTION_POINTERS e)
	{
		::DumpError(e.ExceptionRecord, e.ContextRecord, NULL);
	}
	return 0;
}
