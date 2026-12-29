#if !defined(AFX_MSG1038_H__INCLUDED_)
#define AFX_MSG1038_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1038 : public CNetMsg
{
	friend struct Msg1038Probe;
public:
	CMsg1038();
	virtual ~CMsg1038();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData4;
		OBJID		id;
		char		szName[_MAX_NAMESIZE];
		DWORD		dwData1C;
		int			nData20;
		USHORT		usData24;
		USHORT		usData26;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
