#if !defined(MK_MSGCASTLEBUILD_H)
#define MK_MSGCASTLEBUILD_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_CASTLEBUILD	=_MSG_GENERAL+136;

class CCastleBuild;
class CMsgCastleBuild : public CNetMsg
{
public:
	CMsgCastleBuild();
	virtual ~CMsgCastleBuild();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(CCastleBuild* pBuild);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD		dwData1;
		DWORD		setData[22];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
