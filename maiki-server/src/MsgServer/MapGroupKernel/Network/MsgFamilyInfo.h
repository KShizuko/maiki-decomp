#if !defined(MK_MSGFAMILYINFO_H)
#define MK_MSGFAMILYINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_FAMILYINFO	=_MSG_GENERAL+1052;

struct MK_FAMILY_INFO;
class CMsgFamilyInfo : public CNetMsg
{
public:
	CMsgFamilyInfo();
	virtual ~CMsgFamilyInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(const MK_FAMILY_INFO* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idFamily;
		char		szName[_MAX_NAMESIZE];
		int			nRank;
		OBJID		idLeader;
		char		szLeader[_MAX_NAMESIZE];
		int			nRepute;
		DWORD		dwMoneyHigh;
		DWORD		dwMoneyLow;
		int			nAmount;
		DWORD		dwCreateDate;
		char		szCreator[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
