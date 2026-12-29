#if !defined(AFX_MSG2063_H__INCLUDED_)
#define AFX_MSG2063_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2063 : public CNetMsg
{
	friend struct Msg2063Probe;
public:
	CMsg2063();
	virtual ~CMsg2063();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwReserved;
		OBJID		id;
		USHORT		usReserved;
		USHORT		usType;
		DWORD		dwData0C;
		DWORD		dwData10;
		DWORD		dwData14;
		DWORD		dwData18;
		DWORD		dwData1C;
		DWORD		dwData20;
		DWORD		dwData24;
		char		szName[16];
		char		szText[16];
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		UCHAR		ucAction;
		UCHAR		ucReserved;
		SHORT		sAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

class CMsg1140 : public CNetMsg
{
	friend struct Msg1140Probe;
public:
	CMsg1140();
	virtual ~CMsg1140();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
#pragma pack(push, 1)
	typedef struct
	{
		UCHAR		ucType;
		DWORD		dwData;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwReserved;
		UCHAR		ucAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;
#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
