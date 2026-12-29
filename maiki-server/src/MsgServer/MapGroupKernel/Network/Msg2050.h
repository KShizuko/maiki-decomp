#if !defined(_MSG2050_H_)
#define _MSG2050_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_2050	=_MSG_GENERAL+1050;

struct SCORE_INFO;
class CMsg2050 : public CNetMsg
{
public:
	CMsg2050();
	virtual ~CMsg2050();

public:
	void	Create	(OBJID idEudemon, const SCORE_INFO* pScore);
	void	Create	(OBJID idEudemon, DWORD dwData, const SCORE_INFO* pScore);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idEudemon;
		DWORD		dwData;
		DWORD		setScore[21];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
