#if !defined(MK_MSGQUERYINFO_H)
#define MK_MSGQUERYINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_QUERYINFO	=_MSG_GENERAL+41;

enum
{
	MSGQUERYINFO_NONE		= 0,
	MSGQUERYINFO_EUDEMON	= 1,
	MSGQUERYINFO_ITEM		= 2,
};

class CItem;
class CUser;
class CMsgQueryInfo : public CNetMsg
{
public:
	CMsgQueryInfo();
	virtual ~CMsgQueryInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(int nKind, USHORT usQueryType, DWORD dwData, OBJID idTarget);
	bool	Create		(int nKind, USHORT usQueryType, LPCTSTR szStr, OBJID idTarget);
	bool	AppendString(LPCTSTR szStr);

protected:
	void	SendQueryInfo(CUser* pUser, CItem* pItem, USHORT usQueryType, OBJID idOwner);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD			dwData;
		OBJID			idTarget;
		UCHAR			ucKind;
		USHORT			usQueryType;
		char			szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
