#if !defined(AFX_MSGCOMBAT_H__INCLUDED_)
#define AFX_MSGCOMBAT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgCombat : public CNetMsg
{
	friend struct MsgCombatProbe;
public:
	CMsgCombat();
	virtual ~CMsgCombat();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	BOOL			Create		(OBJID id, DWORD dwData, USHORT usAction);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		id;
		DWORD		dwData;
		USHORT		usAction;
		USHORT		usReserved;
		RECT		rcRegion;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
