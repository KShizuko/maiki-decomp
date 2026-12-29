#if !defined(MK_MSGOFFICIALEUD_H)
#define MK_MSGOFFICIALEUD_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_OFFICIALEUD	=_MSG_GENERAL+40;

enum
{
	MSG_OFFICIALEUD_NONE					= 0,
	MSG_OFFICIALEUD_QUERY_EUD_LIST			= 1,
	MSG_OFFICIALEUD_APPOINT					= 2,
	MSG_OFFICIALEUD_DISMISS					= 3,
	MSG_OFFICIALEUD_QUERY_OFFICIAL_LIST		= 4,
	MSG_OFFICIALEUD_DEL_FROM_EUDLIST		= 5,
	MSG_OFFICIALEUD_DEL_FROM_OFFICIALLIST	= 6,
	MSG_OFFICIALEUD_CHANGE_PACKAGE			= 7,
	MSG_OFFICIALEUD_DELOFFICIAL_BYMETE		= 8,
};

struct MSG_PACKAGE_EUD_INFO
{
	OBJID	id;
	DWORD	dwPart43;
	OBJID	idOwner;
	DWORD	dwOfficialType;
	int		nStar;
	int		nSort;
	UCHAR	ucLevel;
	UCHAR	ucShowStar;
	char	szName[_MAX_NAMESIZE];
};

class CMsgOfficialEud : public CNetMsg
{
public:
	CMsgOfficialEud();
	virtual ~CMsgOfficialEud();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usType, DWORD dwData = 0);
	bool	CreateA		(USHORT usType, OBJID idEudemon, DWORD dwData = 0, int nSort = 0);
	bool	CreateB		(USHORT usType, const MSG_PACKAGE_EUD_INFO* pInfo);
	bool	Append		(const MSG_PACKAGE_EUD_INFO* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD					dwData;
		USHORT					usType;
		USHORT					usAmount;
		MSG_PACKAGE_EUD_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
