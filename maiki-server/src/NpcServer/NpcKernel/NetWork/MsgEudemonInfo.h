#if !defined(MSG_EUDEMONINFO_HEAD)
#define MSG_EUDEMONINFO_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
#include "User.h"

class CMsgEudemonInfo : public CNetMsg
{
public:
	CMsgEudemonInfo();
	virtual ~CMsgEudemonInfo();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		id;
		DWORD		dwLookFace;
		EFFECT_SET	setEffect;
		DWORD		dwUnknown18[2];
		USHORT		usPosX, usPosY;
		UCHAR		ucDir;
		UCHAR		ucPose;
		UCHAR		ucUnknown26[18];
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
