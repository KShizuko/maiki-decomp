#if !defined(AFX_MSG2065_H__INCLUDED_)
#define AFX_MSG2065_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum
{
	VTIME_LOGIN		=1,
	VTIME_UPDATE	=2,
	VTIME_SUNRISE	=3,
	VTIME_SUNSET	=4,
};

class CMsg2065 : public CNetMsg
{
	friend struct Msg2065Probe;
public:
	CMsg2065();
	virtual ~CMsg2065();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usData;
		USHORT		usYear;
		UCHAR		ucMonth;
		UCHAR		ucDay;
		UCHAR		ucData0C;
		UCHAR		ucReserved;
		USHORT		usSunrise;
		USHORT		usSunset;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
