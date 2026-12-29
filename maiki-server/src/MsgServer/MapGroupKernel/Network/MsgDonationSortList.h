#if !defined(MK_MSGDONATIONSORTLIST_H)
#define MK_MSGDONATIONSORTLIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_DONATIONSORTLIST	=_MSG_GENERAL+1060;

enum
{
	DONATIONSORTLIST_MEMBER		= 1,
	DONATIONSORTLIST_PAGE		= 2,
};

struct DONATION_MEMBER;

class CMsgDonationSortList : public CNetMsg
{
public:
	CMsgDonationSortList();
	virtual ~CMsgDonationSortList();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(int nPageNo, int nPgAmount, USHORT usPart63);
	bool	Create		(const DONATION_MEMBER& infoMember);
	bool	Append		(const DONATION_MEMBER& infoMember);
	void	Process		(void* pInfo);

protected:
	#pragma pack(push, 1)
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		union
		{
			struct
			{
				DWORD	dwData;
				DWORD	dwPgAmount;
				USHORT	usPart63;
				short	sAmount;
				DWORD	setMember[1][10];
			};
			DWORD	dwMember[10];
		};
	}MSG_Info;
	#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
