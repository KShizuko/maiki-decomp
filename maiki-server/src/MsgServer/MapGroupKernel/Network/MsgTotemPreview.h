#if !defined(MK_MSGTOTEMPREVIEW_H)
#define MK_MSGTOTEMPREVIEW_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "TotemGroup.h"

const unsigned short _MSG_TOTEMPREVIEW	=_MSG_GENERAL+1058;

enum
{
	TOTEMPREVIEW_QUERY	= 1,
};

class CMsgTotemPreview : public CNetMsg
{
public:
	CMsgTotemPreview();
	virtual ~CMsgTotemPreview();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(const TOTEM_PREVIEW_INFO* pInfo, bool bQuery);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		USHORT		usQuery;
		TOTEM_PREVIEW_INFO	info;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
