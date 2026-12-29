#if !defined(MK_MSGDATAINFO_H)
#define MK_MSGDATAINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_DATAINFO	=_MSG_GENERAL+35;

enum
{
	MSGDATAINFO_NONE								= 0,
	MSGDATAINFO_SYNWAR_USER_BATTLEV					= 1,
	MSGDATAINFO_MK2									= 2,
	MSGDATAINFO_MK3									= 3,
	MSGDATAINFO_ADD20STAR_PROGRESS_GAMING_INQUIRE	= 4,
	MSGDATAINFO_ADD20STAR_PROGRESS_GAMING			= 5,
	MSGDATAINFO_ADD20STAR_PROGRESS_EMONEY			= 6,
	MSGDATAINFO_QUERY25STAR_PROGRESS				= 7,
	MSGDATAINFO_GET25STAREUD						= 8,
};

struct ROLE_DATA_INFO
{
	OBJID	idRole;
	DWORD	dwData1;
	DWORD	dwData2;
};

class CMsgDataInfo : public CNetMsg
{
public:
	CMsgDataInfo();
	virtual ~CMsgDataInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usType);
	bool	Append		(OBJID idRole, DWORD dwData1, DWORD dwData2);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT			usType;
		USHORT			usAmount;
		ROLE_DATA_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
