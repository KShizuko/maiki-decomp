#if !defined(MSGAINPC_HEAD)
#define MSGAINPC_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "Npc.h"
#include <vector>

enum {
		MSGAINPCINFO_CREATENEW		= 1,
		MSGAINPCINFO_CREATEMORE		= 2,
};

const int	MAX_GENMORE	= 100;
struct GEN_INFO { OBJID id; USHORT usPosX; USHORT usPosY; };

class CMsgAiNpcInfo  : public CNetMsg
{
public:
	CMsgAiNpcInfo();
	virtual ~CMsgAiNpcInfo();

	BOOL	Create	(int nAction, OBJID idNpc, OBJID idGen, int nType, OBJID idMap, int nPosX, int nPosY, UCHAR ucUnknown1E, UCHAR ucAiType, int nData);
	BOOL	Create	(int nAction, OBJID idGen, int nType, OBJID idMap, int nNum, std::vector<GEN_INFO>& setInfo);
public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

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
