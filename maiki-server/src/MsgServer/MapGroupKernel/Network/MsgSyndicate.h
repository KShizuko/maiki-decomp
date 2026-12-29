#ifndef	MSGSYNDICATE_H
#define MSGSYNDICATE_H

#include "NetMsg.h"
#include "NetStringPacker.h"

enum{
	ACTION_NONE = 0,

	APPLY_JOIN			= 1,
	INVITE_JOIN			= 2,
	LEAVE_SYN			= 3,
	KICKOUT_MEMBER		= 4,
	QUERY_SYN_NAME		= 6,
	SET_ALLY			= 7,
	CLEAR_ALLY			= 8,
	SET_ANTAGONIZE		= 9,
	CLEAR_ANTAGONIZE	= 10,
	DONATE_MONEY		= 11,
	QUERY_SYNATTR		= 12,

	SET_SYN				= 14,
	SET_WHITE_SYN		= 17,
	SET_BLACK_SYN		= 18,
	DESTROY_SYN			= 19,
	SET_MANTLE          = 20,

	SYN_APPLY_ALLY		= 21,
	_REFUSE_ALLY		= 22,

	_CLEAR_ALLY			= 23,
	_SET_ANTAGONIZE		= 24,
	_CLEAR_ANTAGONIZE   = 25,

	NPCMSG_CREATE_SYN	= 101,
	NPCMSG_DESTROY_SYN	= 102,

	KICKOUT_MEMBER_INFO_QUERY	= 110,
	KICKOUT_MEMBER_AGREE		= 111,
	KICKOUT_MEMBER_NOAGREE		= 112,

	SYNMEMBER_ASSIGN	= 113,

	SYN_CHANGE_NAME		= 114,

	SYN_CHANGE_SUBNAME		=114,
	SYN_CHANGE_SUBSUBNAME	=115,

	SYN_DEMISE				=116,
	SYN_SET_ASSISTANT		=117,
	SYN_SET_TEAMLEADER		=118,
	SYN_SET_PUBLISHTIME		=119,

	SYN_HIRE				=120,
	SYN_HIRE_SUCC			=121,
	SYN_HIRE_REFUSE			=122,
	SYN_HIRE_ACCEPT			=123,
	SYN_DISMISS				=124,
	SYN_DISMISS_SUCC		=125,
	SYN_RESIGN_ASSISTANT	=126,
	SYN_EXPEL_SUCC			=128,
	SYN_REQ_JOIN			=129,
	SYN_INVITE_JOIN			=131,
	SYN_JOIN_SUCC			=133,
	SYN_OFFICIALISFULL		=135,
	SYN_RENEWALOFDESIGNATED	=136,
	SYN_HIRE_HENCHMAN		=137,
	SYN_HIRE_HENCHMAN_ACCEPT	=138,
	SYN_HIRE_HENCHMAN_REFUSE	=139,
	SYN_HIRE_HENCHMAN_DISMISS	=140,
	SYN_HIRE_HENCHMAN_REQDISMISS	=141,
	SYN_DONATE_EMONEY		=142,
};

#define SYN_CONDITION_NEWBIE 20

class CMsgSyndicate : public CNetMsg
{
public:
	CMsgSyndicate();
	virtual ~CMsgSyndicate();

	BOOL	Create(unsigned short usAction, OBJID idTarget, OBJID idFealty, LPCTSTR szName);
	BOOL	Create(unsigned short usAction, OBJID idTarget, OBJID idFealty=ID_NONE);
	BOOL	Create(unsigned short usAction, OBJID idTarget, OBJID idFealty, UCHAR ucIndexCode, LPCTSTR szName);

public:

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		unsigned short	usAction;
		union
		{
			OBJID	idTarget;
			DWORD	dwData;
		};
		union {
			OBJID	idFealty;
			OBJID	idUser;
		};
		UCHAR	ucIndexCode;
		char	szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

	CNetStringPacker m_StrPacker;

};

#endif
