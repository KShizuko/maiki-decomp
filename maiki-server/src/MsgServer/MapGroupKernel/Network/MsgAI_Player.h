#if !defined(_MSGAI_PLAYER_H_)
#define _MSGAI_PLAYER_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_AI_PLAYER	=_MSG_NPCSERVER+4;

class IRole;
class CMsgAI_Player : public CNetMsg
{
public:
	CMsgAI_Player();
	virtual ~CMsgAI_Player();

public:
	bool	Create	(IRole* pRole);

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		id;
		OBJID		idOwner;
		DWORD		setEffect[4];
		DWORD		dwLookFace;
		USHORT		usPosX, usPosY;
		UCHAR		ucDir;
		UCHAR		ucPose;
		OBJID		idMap;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
