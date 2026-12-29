#if !defined(MK_MSGFAMILYATTRINFO_H)
#define MK_MSGFAMILYATTRINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_FAMILYATTRINFO	=_MSG_GENERAL+1053;

enum
{
	FAMILYATTRINFO_ATTR		= 1,
	actionSetEnemyID		= 2,
	actionSetAllyID			= 3,
	FAMILYATTRINFO_BRIEF	= 4,
};

struct MK_FAMILYATTR_INFO
{
	OBJID	idFamily;
	char	szFamilyName[_MAX_NAMESIZE];
	USHORT	usFamilyRank;
	char	szLeaderName[_MAX_NAMESIZE];
	USHORT	usPart67;
	__int64	i64Money;
	int		nRepute;
	int		nAmount;
	OBJID	idChallengeMap;
	OBJID	idFamilyMap;
	int		nFightMapAttr;
	int		nStarTower;
	USHORT	usRank;
	USHORT	usPart68;
	int		nProffer;
};

struct MK_FAMILYATTR_BRIEF
{
	OBJID	idUser;
	OBJID	idFamily;
	int		nRank;
	int		nProffer;
	int		nJoinDate;
	DWORD	dwAutoExercise;
};

class CMsgFamilyAttrInfo : public CNetMsg
{
public:
	CMsgFamilyAttrInfo();
	virtual ~CMsgFamilyAttrInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(const MK_FAMILYATTR_INFO* pInfo);
	bool	Create		(const MK_FAMILYATTR_BRIEF* pInfo);
	bool	Create		(USHORT usAction, OBJID idFamily, int nAmount, const OBJID* pId);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		USHORT		usPart66;
		union
		{
			struct
			{
				OBJID	idFamily;
				char	szFamilyName[_MAX_NAMESIZE];
				USHORT	usFamilyRank;
				char	szLeaderName[_MAX_NAMESIZE];
				USHORT	usPart69;
				DWORD	dwMoneyHigh;
				DWORD	dwMoneyLow;
				int		nRepute;
				int		nAmount;
				OBJID	idChallengeMap;
				OBJID	idFamilyMap;
				int		nFightMapAttr;
				int		nStarTower;
				USHORT	usRank;
				USHORT	usPart70;
				int		nProffer;
			} attr;
			MK_FAMILYATTR_BRIEF		brief;
			struct
			{
				OBJID	idFamily;
				OBJID	setId[5];
			} list;
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
