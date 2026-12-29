#if !defined(MSG_TEAMEX_HEAD)
#define MSG_TEAMEX_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {	_MSGTEAMEX_INVITE			= 0,
		_MSGTEAMEX_CREATE			= 1,
		_MSGTEAMEX_INVITE_REMOTE	= 2,
		_MSGTEAMEX_APPLYJOIN_REMOTE	= 3, };

class CMsgTeamEx : public CNetMsg
{
public:
	CMsgTeamEx();
	virtual ~CMsgTeamEx();

	BOOL	Create	(OBJID idUser, int nAction, DWORD dwData);
	BOOL	Create	(OBJID idUser, int nAction, DWORD dwData, DWORD dwMagicType, int nXpLevel, int nProfession, int nLevel,
					 int nExpAdjust, LPCTSTR pszName);

public:
	BOOL	Create	(char* pbufMsg, DWORD dwMsgSize);
	void	Process	(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		USHORT	usAction;
		OBJID	idUser;
		DWORD	dwData;
		DWORD	dwMagicType;
		UCHAR	ucXpLevel;
		UCHAR	ucProfession;
		UCHAR	ucLevel;
		SHORT	sExpAdjust;
		char	szName[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
