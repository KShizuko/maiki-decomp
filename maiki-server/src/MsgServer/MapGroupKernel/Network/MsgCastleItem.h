#if !defined(MK_MSGCASTLEITEM_H)
#define MK_MSGCASTLEITEM_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_CASTLEITEM	=_MSG_GENERAL+137;

class CCastleItem;
class CMsgCastleItem : public CNetMsg
{
public:
	CMsgCastleItem();
	virtual ~CMsgCastleItem();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(CCastleItem* pItem, USHORT usOperType);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idMap;
		OBJID		idItem;
		USHORT		usOperType;
		USHORT		usBuildType;
		USHORT		usPosX;
		USHORT		usPosY;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
