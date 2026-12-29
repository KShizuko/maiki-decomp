#if !defined(MK_MSGCASTLE_H)
#define MK_MSGCASTLE_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_CASTLE	=_MSG_GENERAL+135;

class CCastle;
class CMsgCastle : public CNetMsg
{
public:
	CMsgCastle();
	virtual ~CMsgCastle();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(CCastle* pCastle, int nRelation);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idCastle;
		char		szName[_MAX_NAMESIZE];
		OBJID		idCopyMapDoc;
		UCHAR		ucType;
		UCHAR		ucLevel;
		UCHAR		ucRelation;
		UCHAR		ucConfig2005;
		DWORD		dwHappiness;
		OBJID		idOwner;
		DWORD		dwEudTotalStar;
		DWORD		dwPopulation;
		DWORD		dwMaxPopulation;
		DWORD		dwFood;
		DWORD		dwMaxFood;
		UCHAR		ucCountTime;
		UCHAR		ucBuildOperTimes;
		UCHAR		ucReserved[2];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
