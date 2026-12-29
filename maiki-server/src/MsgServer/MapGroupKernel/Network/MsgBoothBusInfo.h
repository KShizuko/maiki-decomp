#if !defined(MSGBOOTHBUSINFO_H)
#define MSGBOOTHBUSINFO_H

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_BOOTHBUSINFO	=_MSG_GENERAL+129;

class CNpc;
class CMsgBoothBusInfo : public CNetMsg
{
public:
	CMsgBoothBusInfo();
	virtual ~CMsgBoothBusInfo();

	bool	Create	(CNpc* pNpc);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		DWORD			dwIncome;
		DWORD			dwInitialPrice;
		__int64			i64Value;
		__int64			i64Price;
		OBJID			idOwner;
		USHORT			usOwnerType;
		USHORT			usData0;
		char			szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
