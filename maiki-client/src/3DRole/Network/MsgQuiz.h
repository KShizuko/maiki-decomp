#if !defined(AFX_MSGQUIZ_H__INCLUDED_)
#define AFX_MSGQUIZ_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include "NetMsg.h"
#include "NetStringPacker.h"
#include "Quiz.h"

enum { MSGQUIZ_END = 8 };

class CMsgQuiz : public CNetMsg
{
	friend struct MsgQuizProbe;
public:
	CMsgQuiz();
	virtual ~CMsgQuiz();

public:
	BOOL			Create		(UCHAR ucAction, USHORT usData, DWORD dwData, UCHAR ucData);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData;
		USHORT		usData;
		USHORT		usFirstLen;
		USHORT		usSecondLen;
		UCHAR		ucAction;
		UCHAR		ucData;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
