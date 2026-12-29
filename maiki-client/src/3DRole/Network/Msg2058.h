#if !defined(AFX_MSG2058_H__INCLUDED_)
#define AFX_MSG2058_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "SynPrompt.h"

class CMsg2058 : public CNetMsg
{
	friend struct Msg2058Probe;
public:
	CMsg2058();
	virtual ~CMsg2058();

public:
	void			Create		(OBJID idItem, USHORT usAction);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef SynPromptInfo MSG_Record;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usData6;
		MSG_Record	info;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
