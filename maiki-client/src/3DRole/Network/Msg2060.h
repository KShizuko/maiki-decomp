#if !defined(AFX_MSG2060_H__INCLUDED_)
#define AFX_MSG2060_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include "NetMsg.h"
#include "Nobility.h"

class CMsg2060 : public CNetMsg
{
	friend struct Msg2060Probe;
public:
	CMsg2060();
	virtual ~CMsg2060();

public:
	bool			Create		(USHORT usAction, DWORD dwData, DWORD dwData2);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
#pragma pack(push, 1)
	typedef struct
	{
		DWORD		dwData0;
		char		szName[20];
		__int64		i64Data;
		USHORT		usData20;
		USHORT		usData22;
		DWORD		dwData24;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		DWORD		dwData;
		DWORD		dwData2;
		USHORT		usData0E;
		short		sAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;
#pragma pack(pop)

	typedef NobilityRankInfo	ENTRY_INFO;

	MSG_Info*	m_pInfo;
};

#endif
