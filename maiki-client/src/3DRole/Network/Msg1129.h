#if !defined(AFX_MSG1129_H__INCLUDED_)
#define AFX_MSG1129_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsg1129 : public CNetMsg
{
	friend struct Msg1129Probe;
public:
	CMsg1129();
	virtual ~CMsg1129();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData4;
		DWORD		dwData8;
		DWORD		dwDataC;
		DWORD		dwData10;
		DWORD		dwData14;
		DWORD		dwData18;
		OBJID		id;
		USHORT		usAction;
		USHORT		usData22;
		char		szBuf[1];
	}MSG_Info;

	CNetStringPacker	m_StrPacker;
	MSG_Info*			m_pInfo;
};

#endif
