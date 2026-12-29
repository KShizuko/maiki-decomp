#if !defined(MK_MSGMAGICFIELDLIST_H)
#define MK_MSGMAGICFIELDLIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "MagicFieldMgr.h"

const unsigned short _MSG_MAGICFIELDLIST	=_MSG_GENERAL+1063;

enum
{
	actionMgcFieldNone	= 0,
	actionMgcFieldNew	= 1,
	actionMgcFieldAdd	= 2,
	actionMgcFieldDel	= 3,
};

class CMsgMagicFieldList : public CNetMsg
{
public:
	CMsgMagicFieldList();
	virtual ~CMsgMagicFieldList();

public:
	bool	Create		(BYTE btAction, MK_MAGICFIELD_INFO* pInfo);
	bool	CreateHead	(BYTE btAction);
	bool	AppendMember(MK_MAGICFIELD_INFO* pInfo);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		BYTE		btAction;
		BYTE		ucReserved;
		SHORT		sAmount;
		MK_MAGICFIELD_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
