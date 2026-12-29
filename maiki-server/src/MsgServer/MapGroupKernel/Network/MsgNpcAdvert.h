#if !defined(MK_MSGNPCADVERT_H)
#define MK_MSGNPCADVERT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_NPCADVERT	=_MSG_GENERAL+43;

enum
{
	MSG_AD_HIRE_POS			= 1,
	MSG_AD_QUERY_POS		= 2,
	MSG_AD_UPDATE_CONTENT	= 3,
	MSG_AD_FETCH_INCOME		= 4,
	MSG_AD_QUERY_INCOME		= 5,
	MSG_AD_QUERY_CONTENT	= 6,
	MSG_AD_LOOK_POS			= 7,
};

class CMsgNpcAdvert : public CNetMsg
{
public:
	CMsgNpcAdvert();
	virtual ~CMsgNpcAdvert();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	BOOL	Create		(USHORT usAction);
	BOOL	Create		(USHORT usAction, OBJID idNpc, DWORD dwData, const char* pszText=NULL);
	BOOL	AppendStr	(const char* pszText);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		OBJID		idNpc;
		DWORD		dwData;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

	CNetStringPacker	m_StrPacker;
};

#endif
