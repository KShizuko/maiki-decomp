#if !defined(AFX_MSG1032_H__INCLUDED_)
#define AFX_MSG1032_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1032 : public CNetMsg
{
	friend struct Msg1032Probe;
public:
	CMsg1032();
	virtual ~CMsg1032();

	bool	Create	(USHORT usAction, OBJID idUser, USHORT unPosX, USHORT unPosY, USHORT unDir, DWORD dwData, DWORD dwData8);
	bool	Create	(USHORT usAction, DWORD dwData8, USHORT usData18, USHORT usData1A);
	bool	Create	(USHORT usAction, DWORD dwData, OBJID idUser);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwTimeStamp;
		DWORD		dwData8;
		OBJID		idUser;
		USHORT		unPosX;
		USHORT		unPosY;
		USHORT		unDir;
		USHORT		usAction;
		union {
			DWORD		dwData;
			struct {
				USHORT	usData18;
				USHORT	usData1A;
			};
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
