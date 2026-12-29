#if !defined(MK_CHAT_CHAT_H)
#define MK_CHAT_CHAT_H

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

class CChatApp : public CWinApp
{
public:
	CChatApp();

	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	DECLARE_MESSAGE_MAP()
};

extern CChatApp theApp;

#endif
