#if !defined(AFX_MSGITEMINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_)
#define AFX_MSGITEMINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

enum {	ITEMINFO_NONE=0,
		ITEMINFO_ADDITEM,
		ITEMINFO_TRADE,
		ITEMINFO_UPDATE,
		ITEMINFO_OTHERPLAYER_EQUIPMENT,
		ITEMINFO_AUCTION,
		ITEMINFO_FORGE_UPDATE		= 6,
		ITEMINFO_QUERY_OTHER		= 7,
		ITEMINFO_QUERY_IDCARD		= 8,
		ITEMINFO_QUERY_NULOCK_ITEM	= 10,
};

class CItem;
class CMsgItemInfo : public CNetMsg
{
public:
	CMsgItemInfo();
	virtual ~CMsgItemInfo();

	BOOL	Create		(CItem* pItem, int nAction = ITEMINFO_ADDITEM, OBJID idUser=ID_NONE, int nFlag=0);
	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		idUser;
		OBJID		id;
		DWORD		dwType;
		USHORT		usAmount;
		USHORT		usAmountLimit;
		UCHAR		ucAction;
		UCHAR		ucIdent;
		UCHAR		ucPosition;
		UCHAR		ucGem1;
		UCHAR		ucGem2;
		UCHAR		ucMagic1;
		UCHAR		ucMagic2;
		UCHAR		ucMagic3;
		int			nData;
		DWORD		dwLocked;
		DWORD		dwWarGhostExp;
		DWORD		dwGemAtkType;
		DWORD		dwAvailabeTime;
		UCHAR		ucEudemonAttack1;
		UCHAR		ucEudemonAttack2;
		UCHAR		ucEudemonAttack3;
		UCHAR		ucEudemonAttack4;
		UCHAR		ucSpecialEffect;
		UCHAR		ucMonopoly;
		UCHAR		ucFlag;

		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
