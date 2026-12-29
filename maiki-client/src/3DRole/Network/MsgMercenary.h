#if !defined(AFX_MSGMERCENARY_H__INCLUDED_)
#define AFX_MSGMERCENARY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgMercenary : public CNetMsg
{
	friend struct MsgMercenaryProbe;
public:
	CMsgMercenary();
	virtual ~CMsgMercenary();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	BOOL			Create		(USHORT usAction, DWORD dwData, DWORD dwData2);
	void			Process		(void* pInfo);

protected:
#pragma pack(push, 1)
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		DWORD		dwData;
		DWORD		dwList[64];
	}MSG_Info;
#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
