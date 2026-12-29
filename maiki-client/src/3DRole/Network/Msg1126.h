#if !defined(AFX_MSG1126_H__INCLUDED_)
#define AFX_MSG1126_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1126 : public CNetMsg
{
	friend struct Msg1126Probe;
public:
	CMsg1126();
	virtual ~CMsg1126();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		unsigned short	unMsgSize;
		unsigned short	unMsgType;

		OBJID			idItem;
		DWORD			dwData8;
		unsigned char	ucData[18];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
