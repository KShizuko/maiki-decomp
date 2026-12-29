#if !defined(AFX_MSG2061_H__INCLUDED_)
#define AFX_MSG2061_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsg2061 : public CNetMsg
{
	friend struct Msg2061Probe;
public:
	CMsg2061();
	virtual ~CMsg2061();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		UCHAR		ucAction;
		UCHAR		ucData5[7];
		DWORD		dwData[4];
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
