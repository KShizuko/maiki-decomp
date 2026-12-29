#if !defined(MSG_AI_PLAYER_HEAD)
#define MSG_AI_PLAYER_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
#include "User.h"

class CMsgAI_Player : public CNetMsg
{
public:
	CMsgAI_Player();
	virtual ~CMsgAI_Player();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		id;
		OBJID		idOwner;
		EFFECT_SET	setEffect;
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
