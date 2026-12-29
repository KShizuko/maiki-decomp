#if !defined(_MSGEUDEMONINFO_H_)
#define _MSGEUDEMONINFO_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_EUDEMONINFO	=_MSG_GENERAL+116;

class CEudemon;
class CMsgEudemonInfo : public CNetMsg
{
public:
	CMsgEudemonInfo();
	virtual ~CMsgEudemonInfo();

public:
	BOOL	Create	(CEudemon* pEudemon, int nMode);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		id;
		DWORD		dwLookFace;
		DWORD		dwEffect[4];
		OBJID		idOwner;
		USHORT		usMaxLife;
		USHORT		usLife;
		USHORT		usPosX;
		USHORT		usPosY;
		UCHAR		ucDir;
		UCHAR		ucPose;
		UCHAR		ucDamageType;
		DWORD		dwType;
		UCHAR		ucTalent[5];
		UCHAR		ucBestType;
		UCHAR		ucBestRank;
		UCHAR		ucMode;
		DWORD		dwStarLev;
		USHORT		usCinnabar;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
