#if !defined(AFX_MSGITEMINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_)
#define AFX_MSGITEMINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

enum
{
	ITEMINFO_NONE=0,
	ITEMINFO_ADDITEM,
	ITEMINFO_TRADE,
	ITEMINFO_UPDATE,
	ITEMINFO_OTHERPLAYER_EQUIPMENT,
	ITEMINFO_AUCTION,
	ITEMINFO_UPDATE2,
	ITEMINFO_PLAYERDUMMY_PET,
	ITEMINFO_HERO1C00,
	ITEMINFO_HERO6714,
	ITEMINFO_ADDITEM2,
};

class CItem;
class CMsgItemInfo : public CNetMsg
{
	friend struct MsgItemInfoProbe;
public:
	CMsgItemInfo();
	virtual ~CMsgItemInfo();

	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

protected:
	typedef struct {
		USHORT		unMsgSize;
		USHORT		unMsgType;

		OBJID		idOwner;
		OBJID		id;
		DWORD		dwType;
		USHORT		usAmount;
		USHORT		usAmountLimit;
		UCHAR		ucAction;
		UCHAR		ucStatus;
		UCHAR		ucPosition;
		UCHAR		ucGem1;
		UCHAR		ucGem2;
		UCHAR		ucMagic1;
		UCHAR		ucMagic2;
		UCHAR		ucMagic3;
		int			nData;
		DWORD		dwData20;
		DWORD		dwWarGhostExp;
		DWORD		dwGemAtkType;
		DWORD		dwAvailabeTime;
		UCHAR		ucData2C[5];
		UCHAR		ucData35;
		UCHAR		ucData36;
		char szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
private:
	CNetStringPacker	m_StrPacker;
};

#endif
