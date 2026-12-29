#if !defined(MK_MSGQUIZ_H)
#define MK_MSGQUIZ_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_QUIZ	=_MSG_GENERAL+21;

enum
{
	MSGQUIZ_START					= 1,
	MSGQUIZ_QUESTION				= 2,
	MSGQUIZ_ANSWER					= 3,
	MSGQUIZ_USER_RESULT				= 4,
	MSGQUIZ_USER_RESULT2			= 5,
	MSGQUIZ_ANSWER_RESULT			= 6,
	MSGQUIZ_SORT_ONE				= 7,
	MSGQUIZ_END						= 8,
	MSGQUIZ_QUIT					= 10,
	MSGQUIZ_AdvertStart				= 11,
	MSGQUIZ_SCORE					= 12,
	MSGQUIZ_SORT_END				= 13,
	MSGQUIZ_HISTORYSCORE			= 14,
	MSGQUIZ_EXPBALL_QUESTION		= 15,
	MSGQUIZ_EXPBALL_ANSWER			= 16,
	MSGQUIZ_ANSWER_EXPBALL_RESULT	= 17,
	MSGQUIZ_EXPBALL_END				= 18,
	MSGQUIZ_EXPBALL_MK20			= 20,
	MSGQUIZ_QUIZ_ANSWER_NUM			= 21,
};

class CMsgQuiz : public CNetMsg
{
public:
	CMsgQuiz();
	virtual ~CMsgQuiz();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	BOOL	CreateHead	(int nType);
	BOOL	CreateHead	(int nType, DWORD dwData);
	BOOL	CreateHead	(int nType, DWORD dwData, USHORT usData, UCHAR ucParam);
	BOOL	AppendStr	(LPCTSTR pszStr, USHORT usData);
	bool	AppendBuf	(const char* pBuf, int nLen);
	bool	AppendBuf2	(const char* pBuf, int nLen);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD		dwData;
		USHORT		usData;
		USHORT		usBufLen;
		USHORT		usBufLen2;
		UCHAR		ucType;
		UCHAR		ucParam;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
