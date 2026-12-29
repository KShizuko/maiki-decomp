#if !defined(MK_MSG1038_H)
#define MK_MSG1038_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

struct TUTORCONTRI_INFO;

const unsigned short _MSG_1038	=_MSG_GENERAL+38;

class CMsg1038 : public CNetMsg
{
public:
	CMsg1038();
	virtual ~CMsg1038();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(const TUTORCONTRI_INFO* pInfo, DWORD dwLookFace);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD		dwType;
		OBJID		idStudent;
		char		szName[_MAX_NAMESIZE];
		DWORD		dwLookFace;
		DWORD		dwUplevTime;
		USHORT		usGodTime;
		USHORT		usRebornTimes;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
