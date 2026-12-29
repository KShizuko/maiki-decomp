#if !defined(MK_MSGBEGTRADELIST_H)
#define MK_MSGBEGTRADELIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_BEGTRADELIST	=_MSG_GENERAL+133;

struct BEGTRADE_LIST_INFO
{
	int		nIndex;
	OBJID	idTrade;
	int		nType;
	OBJID	idSort;
	int		nNeedData;
	int		nPriceType;
	DWORD	dwPrice;
};

enum
{
	BEGTRADELIST_SORT	= 2,
	BEGTRADELIST_ALL	= 1,
};

class CMsgBegTradeList : public CNetMsg
{
public:
	CMsgBegTradeList();
	virtual ~CMsgBegTradeList();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(int nPageNo, int nType, int nMode);
	bool	Append		(const BEGTRADE_LIST_INFO* pInfo);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usMode;
		USHORT		usReserved;
		int			nPageNo;
		int			nType;
		SHORT		sAmount;
		USHORT		usReserved2;
		BEGTRADE_LIST_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
