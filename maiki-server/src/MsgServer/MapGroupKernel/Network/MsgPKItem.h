#if !defined(MK_MSGPKITEM_H)
#define MK_MSGPKITEM_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_PKITEM	=_MSG_GENERAL+142;

enum
{
	MSG_PK_ITEM_TYPE_NONE				= 0,
	MSG_PK_ITEM_TYPE_QUERY_ITEM			= 1,
	MSG_PK_ITEM_TYPE_QUERY_DESTROY		= 2,
	MSG_PK_ITEM_TYPE_QUERY_ITEM_EX		= 3,
	MSG_PK_ITEM_TYPE_QUERY_DESTROY_EX	= 4,
	MSG_PK_ITEM_TYPE_QUERY_SIZE			= 5,
	MSG_PK_ITEM_TYPE_REDEEM				= 6,
	MSG_PK_ITEM_TYPE_PRIZE				= 7,
	MSG_PK_ITEM_TYPE_TIMEOUT			= 8,
};

struct PKITEM_MSG_INFO
{
	OBJID	id;
	OBJID	idItem;
	DWORD	dwType;
	USHORT	usAmount;
	USHORT	usAmountLimit;
	UCHAR	ucIdent;
	UCHAR	ucGem1;
	UCHAR	ucGem2;
	UCHAR	ucMagic1;
	UCHAR	ucMagic2;
	UCHAR	ucMagic3;
	int		nData;
	DWORD	dwLocked;
	DWORD	dwWarGhostExp;
	DWORD	dwGemAtkType;
	DWORD	dwAvailabeTime;
	UCHAR	ucEudemonAttack1;
	UCHAR	ucEudemonAttack2;
	UCHAR	ucEudemonAttack3;
	UCHAR	ucEudemonAttack4;
	UCHAR	ucSpecialEffect;
	UCHAR	ucMonopoly;
	char	szForgeName[_MAX_NAMESIZE];
	char	szName[_MAX_NAMESIZE];
	OBJID	idBeHunter;
	char	szBeHunter[_MAX_NAMESIZE];
	int		nPassDays;
	int		nEMoney;
	int		nBonus;
};

class CMsgPKItem : public CNetMsg
{
public:
	CMsgPKItem();
	virtual ~CMsgPKItem();

public:
	BOOL	Create		(USHORT usAction, OBJID idUser, const PKITEM_MSG_INFO* buf, int nSize, DWORD dwData);
	BOOL	Create		(USHORT usAction, OBJID idUser, DWORD dwData, DWORD dwParam = 0);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID				idUser;
		USHORT				usAction;
		DWORD				dwData;
		union
		{
			USHORT			usAmount;
			DWORD			dwParam;
		};
		PKITEM_MSG_INFO		setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
