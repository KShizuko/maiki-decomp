#if !defined(MK_MSGCASTLEITEMPACKAGE_H)
#define MK_MSGCASTLEITEMPACKAGE_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "CastleItem.h"

const unsigned short _MSG_CASTLEITEMPACKAGE	=_MSG_GENERAL+138;

class CMsgCastleItemPackage : public CNetMsg
{
public:
	CMsgCastleItemPackage();
	virtual ~CMsgCastleItemPackage();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(int nPage, int nLastPage);
	bool	Append		(CastleItemInfo_t* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAmount;
		UCHAR		ucPage;
		UCHAR		ucLastPage;
		CastleItemInfo_t	setItem[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
