#ifndef _MSGTALK_H
#define _MSGTALK_H

#include "NetMsg.h"
#include "NetStringPacker.h"
#include <string>

class CMsgTalk : public CNetMsg  
{
	friend struct MsgTalkProbe;
public:
	CMsgTalk();
	virtual ~CMsgTalk();
	
	BOOL	Create	(char* pszSpeaker, char* pszHearer, char* pszWords, char* pszEmotion=NULL, DWORD dwColor=0xffffff, USHORT unAttribute=_TXTATR_NORMAL, USHORT unStyle=_TXT_NORMAL, DWORD dwData10=0);

public:
	BOOL			Create		(char* pbufMsg, DWORD dwMsgSize);
	void			Process		(void *pInfo);

private:
	void			RemoveString	(std::string& str, std::string strFind, int nCount);

private:
	typedef struct {
		USHORT	unMsgSize;
		USHORT	unMsgType;
		DWORD	dwWordsColor;
		USHORT	unTxtAttribute;
		USHORT	unTxtStyle;
		DWORD	dwTime;
		DWORD	dwData10;
		DWORD	dwData14;
		char	szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;

};

inline void AppendTalkMark(char* pszText, DWORD dwData10)
{
	char szNum[16] = "";
	sprintf(szNum, "@%02d", dwData10);
	strcat(pszText, szNum);
}

#endif 
