#if !defined(MSG_NPCMERCENARYMISSION_HEAD)
#define MSG_NPCMERCENARYMISSION_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsgNpcMercenaryMission : public CNetMsg
{
public:
	enum {	ACTION_MIN = 0,
			ACTION_MISSION_LIST_QUERY = 1,
			ACTION_MISSION_LIST_NOTIFY = 2,
			ACTION_MISSION_ACCEPT = 3,
			ACTION_MISSION_ACCEPT_STATUS = 4,
			ACTION_MISSION_ONE_QUERY = 5,
			ACTION_MISSION_ONE_NOTIFY = 6,
			ACTION_MAX = 7, };

	CMsgNpcMercenaryMission();
	virtual ~CMsgNpcMercenaryMission();

public:
	bool	Create	(USHORT usAction, const void* pData, USHORT usSize);
	void	Process	(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		USHORT	usAction;
		char	setData[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
