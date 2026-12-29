#if !defined(AFX_MSG1053_H__INCLUDED_)
#define AFX_MSG1053_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1053 : public CNetMsg
{
	friend struct Msg1053Probe;
public:
	CMsg1053();
	virtual ~CMsg1053();

public:
	bool			Create		(OBJID id, USHORT usLevel, USHORT usProfession, const char* pszName);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		id;
		USHORT		usLevel;
		USHORT		usProfession;
		char		szName[16];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
