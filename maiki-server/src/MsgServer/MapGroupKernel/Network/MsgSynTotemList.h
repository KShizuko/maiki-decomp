#if !defined(MK_MSGSYNTOTEMLIST_H)
#define MK_MSGSYNTOTEMLIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "TotemGroup.h"

const unsigned short _MSG_SYNTOTEMLIST	=_MSG_GENERAL+1057;

enum
{
	TOTEM_LIST_MEMBER	= 0,
	TOTEM_LIST_BATTLE	= 1,
};

struct TOTEM_MEMBER_INFO
{
	int				nPos;
	int				nRank;
	int				nPoint;
	TOTEM_MEMBER	infoMember;
};

struct TOTEM_BATTLE_INFO
{
	int				nPos;
	int				nTypeID;
	DWORD			dwBattle;
	DWORD			dwStar;
	int				nBattleAdd;
	DWORD			dwTimeLimit;
	BYTE			bEnable;
	BYTE			ucReserved[3];
};

class CMsgSynTotemList : public CNetMsg
{
public:
	CMsgSynTotemList();
	virtual ~CMsgSynTotemList();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(int nData, int nPgAmount, USHORT usData, int nListType, OBJID idSyn, int nData2);
	bool	Append		(const TOTEM_MEMBER_INFO* pInfo);
	bool	Append		(const TOTEM_BATTLE_INFO* pInfo);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usListType;
		USHORT		usReserved;
		int			nData;
		int			nPgAmount;
		USHORT		usData;
		SHORT		sAmount;
		int			nData2;
		OBJID		idSyn;
		union
		{
			TOTEM_MEMBER_INFO	setMember[1];
			TOTEM_BATTLE_INFO	setBattle[1];
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
