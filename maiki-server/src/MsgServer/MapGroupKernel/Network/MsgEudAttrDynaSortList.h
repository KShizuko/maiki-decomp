#if !defined(MK_MSGEUDATTRDYNASORTLIST_H)
#define MK_MSGEUDATTRDYNASORTLIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_EUDATTRDYNASORTLIST	=_MSG_GENERAL+134;

struct EUDATTR_SORT_INFO
{
	int		nRank;
	char	szName[_MAX_NAMESIZE];
	char	szUserName[_MAX_NAMESIZE];
	int		nStarLev;
	int		nValue;
};

class CMsgEudAttrDynaSortList : public CNetMsg
{
public:
	CMsgEudAttrDynaSortList();
	virtual ~CMsgEudAttrDynaSortList();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(int nPgAmount, int nPageNo, int nPart21, int nSubType);
	bool	Append		(const EUDATTR_SORT_INFO* pInfo);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usSubType;
		USHORT		usReserved;
		int			nPageNo;
		int			nPgAmount;
		USHORT		usPart21;
		SHORT		sAmount;
		EUDATTR_SORT_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
