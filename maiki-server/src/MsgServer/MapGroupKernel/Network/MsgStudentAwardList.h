#if !defined(MK_MSGSTUDENTAWARDLIST_H)
#define MK_MSGSTUDENTAWARDLIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

struct TUTORCONTRI_INFO;

const unsigned short _MSG_STUDENTAWARDLIST	=_MSG_GENERAL+39;

enum
{
	STUDENTAWARDLIST_CONTRI	= 1,
};

typedef struct
{
	DWORD		dwType;
	OBJID		idStudent;
	char		szName[_MAX_NAMESIZE];
	DWORD		dwUplevTime;
	DWORD		dwGodTime;
	DWORD		dwRebornTimes;
	DWORD		dwLookFace;
}StudentAward0_t;

class CMsgStudentAwardList : public CNetMsg
{
public:
	CMsgStudentAwardList();
	virtual ~CMsgStudentAwardList();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(USHORT usType);
	bool	Append		(const TUTORCONTRI_INFO* pInfo, DWORD dwLookFace);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usType;
		USHORT		usAmount;
		StudentAward0_t	setAward[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
