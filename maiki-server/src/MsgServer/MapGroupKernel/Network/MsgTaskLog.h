#if !defined(MK_MSGTASKLOG_H)
#define MK_MSGTASKLOG_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CUser;
class CMsgTaskLog : public CNetMsg
{
public:
	enum {
		ACTION_MIN									= 0,
		ACTION_TASK_GOING_ON_QUERY					= 1,
		ACTION_TASK_GOING_ON_QUERY_RESPONSE			= 2,
		ACTION_TASK_COMPLETE_QUERY					= 3,
		ACTION_TASK_COMPLETE_QUERY_RESPONSE			= 4,
		ACTION_TASK_COMPLETE_DETAIL_QUERY			= 5,
		ACTION_TASK_COMPLETE_DETAIL_QUERY_RESPONSE	= 6,
		ACTION_TASK_GIVE_UP_REQUEST					= 7,
		ACTION_TASK_GIVE_UP_REQUEST_RESPONSE		= 8,
		ACTION_9									= 9,
		ACTION_TASK_DONE_NOTIFY						= 10,
		ACTION_TASK_PHASE_CHANGE_NOTIFY				= 11,
		ACTION_MAX									= 12,
	};

public:
	CMsgTaskLog();
	virtual ~CMsgTaskLog();

	void	Process(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		USHORT	usAction;
		char	setData[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
