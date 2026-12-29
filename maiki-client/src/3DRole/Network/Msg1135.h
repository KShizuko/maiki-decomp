#if !defined(AFX_MSG1135_H__INCLUDED_)
#define AFX_MSG1135_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1135 : public CNetMsg
{
	friend struct Msg1135Probe;
public:
	CMsg1135();
	virtual ~CMsg1135();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData0;
		char		szName[16];
		DWORD		dwData1;
		UCHAR		ucData2;
		UCHAR		ucData3;
		UCHAR		ucState;
		UCHAR		ucData12;
		DWORD		dwData4[7];
		UCHAR		ucData11;
		UCHAR		ucData13;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
