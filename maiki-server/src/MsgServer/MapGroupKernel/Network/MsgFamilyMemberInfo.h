#if !defined(MK_MSGFAMILYMEMBERINFO_H)
#define MK_MSGFAMILYMEMBERINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_FAMILYMEMBERINFO	=_MSG_GENERAL+1054;

struct MK_FAMILY_MEMBER_INFO
{
	char	szName[_MAX_NAMESIZE];
	char	szMate[_MAX_NAMESIZE];
	DWORD	dwLookFace;
	UCHAR	ucLevel;
	UCHAR	ucProfession;
	UCHAR	ucPart67[2];
	int		nProffer;
	USHORT	usPart14;
	USHORT	usRank;
	DWORD	dwAutoExercise;
};

class CMsgFamilyMemberInfo : public CNetMsg
{
public:
	CMsgFamilyMemberInfo();
	virtual ~CMsgFamilyMemberInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(const MK_FAMILY_MEMBER_INFO* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		MK_FAMILY_MEMBER_INFO	info;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
