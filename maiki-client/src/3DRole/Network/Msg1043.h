#if !defined(AFX_MSG1043_H__INCLUDED_)
#define AFX_MSG1043_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
#include <stdio.h>

inline bool Msg1043ReadBoard(const char* pszLine, DWORD& dwMinutes, DWORD& dwValue, int& nState, char* szName, char* szSecond)
{
	return sscanf(pszLine, "%u %u %u %s %s", &dwMinutes, &dwValue, &nState, szName, szSecond) == 5
		|| sscanf(pszLine, "%u %u %u %s", &dwMinutes, &dwValue, &nState, szName) == 4
		|| sscanf(pszLine, "%u %u %u", &dwMinutes, &dwValue, &nState) == 3;
}

class CMsg1043 : public CNetMsg
{
	friend struct Msg1043Probe;
public:
	CMsg1043();
	virtual ~CMsg1043();

public:
	BOOL			Create		(USHORT usAction, OBJID idBoard, const char* pszText, DWORD dwData);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usReserved;
		OBJID		idBoard;
		DWORD		dwData;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
