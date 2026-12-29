#if !defined(AFX_MSG1139_H__INCLUDED_)
#define AFX_MSG1139_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include "NetMsg.h"
#include "NetStringPacker.h"
#include "Nobility.h"

class CMsg1139 : public CNetMsg
{
	friend struct Msg1139Probe;
public:
	CMsg1139();
	virtual ~CMsg1139();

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
		DWORD		dwData0C;
		DWORD		dwData10;
		DWORD		dwData14;
		DWORD		dwData18;
		DWORD		dwData1C;
		DWORD		dwData20;
		USHORT		usData24;
		char		szBuf[1];
	}MSG_Info;

	typedef NobilityCastleInfo		INFO_A;
	typedef NobilityCastleMapInfo	INFO_B;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
