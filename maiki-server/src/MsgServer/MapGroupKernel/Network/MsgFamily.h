#if !defined(MK_MSGFAMILY_H)
#define MK_MSGFAMILY_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_FAMILY	=_MSG_GENERAL+1051;

enum
{
	actionFamilySet					= 1,
	actionFamilyJoinApply			= 2,
	actionFamilyApplyAgree			= 3,
	actionFamilyJoinInvite			= 4,
	actionFamilyInviteAgree			= 5,
	actionFamilyLeave				= 6,
	actionFamilyKickOut				= 7,
	actionFamilyDismiss				= 8,
	actionFamilyQueryInfo			= 9,
	actionFamilyQueryAttr			= 10,
	actionFamilyQueryMemberList		= 11,
	actionFamilySetMemberList		= 12,
	actionFamilyQueryMemberInfo		= 13,
	actionFamilyQueryName			= 15,
	actionFamilyNameSet				= 16,
	actionFamilyQueryAttrInfo		= 17,
	actionFamilyMemberJoin			= 18,
	actionFamilyMemberLeave			= 19,
	actionFamilyQueryAnnounce		= 20,
	actionFamilyDemise				= 21,
	actionFamilyDonate				= 22,
	actionFamilySetMemberInfo		= 23,
	actionFamilyJoinMapChallenge	= 24,
	actionFamilyQueryMapChallenge	= 25,
	actionFamilyMapChallenge		= 26,
	actionFamilyQueryMapList		= 27,
	actionFamilyQueryPrizeInfo		= 28,
	actionFamilyPart65				= 29,
	actionFamilyPart48				= 30,
	actionFamilyAwardSucc			= 31,
	actionFamilyCancleOccupy		= 32,
	actionFamilyMapChallengeExist	= 33,
	actionFamilyTruceApply			= 34,
};

class CMsgFamily : public CNetMsg
{
public:
	CMsgFamily();
	virtual ~CMsgFamily();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	AppendString(LPCTSTR pString);
	bool	Create		(USHORT usAction, OBJID idTarget, DWORD dwData = 0);
	bool	Create		(USHORT usAction, OBJID idTarget, DWORD dwData, DWORD dwData2, LPCTSTR pszString);
	bool	Create		(USHORT usAction, OBJID idTarget, DWORD dwData, DWORD dwData2);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		USHORT		usPart66;
		OBJID		idTarget;
		DWORD		dwData;
		DWORD		dwData2;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
