#if !defined(AFX_MSG1035_H__INCLUDED_)
#define AFX_MSG1035_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsg1035 : public CNetMsg
{
	friend struct Msg1035Probe;
public:
	CMsg1035();
	virtual ~CMsg1035();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	bool			Create		(USHORT usAction);
	bool			Create		(USHORT usAction, OBJID id, DWORD dwData4);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		OBJID		id;
		DWORD		dwData4;
		DWORD		dwData8;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

class CMsg1041 : public CNetMsg
{
	friend struct Msg1041Probe;
public:
	CMsg1041();
	virtual ~CMsg1041();

public:
	bool			Create		(UCHAR ucAction, USHORT usData, const char* pszFirst, DWORD dwData, const char* pszSecond);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwReserved;
		DWORD		dwData;
		UCHAR		ucAction;
		UCHAR		ucReserved;
		USHORT		usData;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
