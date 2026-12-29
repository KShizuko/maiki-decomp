#if !defined(MK_MSGRELATIONRECORD_H__INCLUDED_)
#define MK_MSGRELATIONRECORD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_MK_RELATION_PARSE	= _MSG_GENERAL+120;

class CMsgRelationRecord : public CNetMsg
{
public:
	CMsgRelationRecord();
	virtual ~CMsgRelationRecord();

	BOOL	Create	(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3, const char* pszName);

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(void* pInfo);

private:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD	dwData[4];
		char	szName[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
