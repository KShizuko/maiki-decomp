#if !defined(MK_MSGCONTACTPERSON_H)
#define MK_MSGCONTACTPERSON_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_CONTACTPERSON	=_MSG_GENERAL+36;

enum
{
	MSGCONTACTPERSON_NONE			= 0,
	MSGCONTACTPERSON_APPLY			= 1,
	MSGCONTACTPERSON_AGREE			= 2,
	MSGCONTACTPERSON_ADDSUCC		= 3,
	MSGCONTACTPERSON_REFUSE			= 4,
	MSGCONTACTPERSON_QUERYINFO		= 5,
	MSGCONTACTPERSON_DEL			= 6,
};

class CMsgContactPerson : public CNetMsg
{
public:
	CMsgContactPerson();
	virtual ~CMsgContactPerson();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usType, OBJID id, LPCTSTR szName);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID			id;
		USHORT			usType;
		char			szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
