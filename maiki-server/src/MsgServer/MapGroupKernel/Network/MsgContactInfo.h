#if !defined(MK_MSGCONTACTINFO_H)
#define MK_MSGCONTACTINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_CONTACTINFO	=_MSG_GENERAL+37;

class CMsgContactInfo : public CNetMsg
{
public:
	CMsgContactInfo();
	virtual ~CMsgContactInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(OBJID idUser, DWORD dwLookFace, UCHAR ucLev, UCHAR ucProfession, USHORT usPk, OBJID idSyn,
						 UCHAR ucNobilityRank, UCHAR ucMemberTitle, USHORT usSynRankShow, LPCTSTR szMate);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID			idUser;
		DWORD			dwLookFace;
		UCHAR			ucLev;
		UCHAR			ucProfession;
		USHORT			usPk;
		OBJID			idSyn;
		UCHAR			ucNobilityRank;
		UCHAR			ucMemberTitle;
		USHORT			usSynRankShow;
		char			szMate[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
