#if !defined(MSGAINPC_HEAD)
#define MSGAINPC_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "protocol.h"

enum {
		MSGAINPCINFO_CREATENEW		= 1,
		MSGAINPCINFO_CREATEMORE		= 2,
};
struct GEN_INFO { OBJID id; USHORT usPosX; USHORT usPosY; };

class CMsgMonsterInfo  : public CNetMsg
{
public:
	CMsgMonsterInfo();
	virtual ~CMsgMonsterInfo();

	BOOL	Create	(const ST_CREATENEWNPC* pInfo);
public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pSocket);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID			id;
		OBJID			idMap;
		OBJID			idGen;
		OBJID			idOwner;
		int				nData;
		unsigned short	usPosX;
		unsigned short	usPosY;
		unsigned short	usAction;
		unsigned short	usType;
		unsigned short	ucOwnerType;
		UCHAR			ucUnknown1E;
		UCHAR			ucAiType;
		GEN_INFO		setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
