#if !defined(AFX_MSGEFFECT_H__INCLUDED_)
#define AFX_MSGEFFECT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsgEffect : public CNetMsg
{
	friend struct MsgEffectProbe;
public:
	CMsgEffect();
	virtual ~CMsgEffect();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usType;
		USHORT		usText;
		OBJID		idRole;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
