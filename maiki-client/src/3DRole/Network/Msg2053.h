#if !defined(AFX_MSG2053_H__INCLUDED_)
#define AFX_MSG2053_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2053 : public CNetMsg
{
	friend struct Msg2053Probe;
public:
	CMsg2053();
	virtual ~CMsg2053();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		OBJID		idPlayer;
		DWORD		dwData04[4];
		USHORT		usData14;
		USHORT		usData16;
		DWORD		dwData18[4];
		__int64		i64Data28;
		DWORD		dwData30[2];
		DWORD		dwData38;
		DWORD		dwData3C;
		DWORD		dwData40;
		DWORD		dwData44;
		DWORD		dwData48[2];
	}INFO_Block;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usUnknown6;
		OBJID		idPlayer;
		DWORD		dwData0C[5];
		DWORD		dwData20[4];
		DWORD		dwData30;
		DWORD		dwData34;
		DWORD		dwData38[2];
		DWORD		dwData40;
		DWORD		dwData44;
		DWORD		dwData48;
		DWORD		dwData4C;
		USHORT		usData50;
		USHORT		usData52;
		DWORD		dwData54;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
