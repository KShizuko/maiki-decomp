#if !defined(AFX_MSG1124_H__INCLUDED_)
#define AFX_MSG1124_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1124 : public CNetMsg
{
	friend struct Msg1124Probe;
public:
	CMsg1124();
	virtual ~CMsg1124();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usReserved;
		OBJID		idPlayer;
		DWORD		dwData0C;
		DWORD		dwData10;
		UCHAR		ucData14;
		UCHAR		ucData15;
		UCHAR		ucData16;
		UCHAR		ucReserved17;
		short		sData18;
		char		szName[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
