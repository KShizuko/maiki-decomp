#if !defined(AFX_MSGPATH_H__INCLUDED_)
#define AFX_MSGPATH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgPath : public CNetMsg
{
	friend struct MsgPathProbe;
public:
	CMsgPath();
	virtual ~CMsgPath();

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	bool	Create	(OBJID idUser, int nPosX, int nPosY, int nAmount, int nMode, const char* pStep);
	void	Process	(void* pInfo);

protected:
	typedef struct {
		unsigned short	unMsgSize;
		unsigned short	unMsgType;
		OBJID			idUser;
		unsigned short	usPosX;
		unsigned short	usPosY;
		unsigned short	usAmount;
		unsigned char	ucMode;
		unsigned char	ucReserved;
		unsigned short	usAlignX;
		unsigned short	usAlignY;
		char			cStep[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
