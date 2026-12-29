#if !defined(AFX_MSG1039_H__INCLUDED_)
#define AFX_MSG1039_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1039 : public CNetMsg
{
	friend struct Msg1039Probe;
public:
	CMsg1039();
	virtual ~CMsg1039();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwMode;
		OBJID		id;
		char		szName[_MAX_NAMESIZE];
		int			nData18;
		DWORD		dwData1C;
		int			nData20;
		DWORD		dwData24;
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

#endif
