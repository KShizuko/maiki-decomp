#if !defined(AFX_MSGSYNDICATEINFO_H__B5C77080_A52F_4E64_91B5_9F5ADCF073B2__INCLUDED_)
#define AFX_MSGSYNDICATEINFO_H__B5C77080_A52F_4E64_91B5_9F5ADCF073B2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "NetMsg.h"

class CMsgSyndicateInfo : public CNetMsg
{
	friend struct MsgSyndicateInfoProbe;
public:
	CMsgSyndicateInfo();
	virtual ~CMsgSyndicateInfo();

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);
protected:
	typedef struct {
		USHORT	unMsgSize;
		USHORT	unMsgType;

		USHORT		usAction;
		OBJID		idSyn;
		OBJID		idFealty;
		DWORD		dwSyndicateFund[2];
		DWORD		dwSyndicateEmoney;
		DWORD		dwSyndicatePopulation;
		UCHAR		ucRank;
		UCHAR		ucSaint;
		UCHAR		ucData1E;
		char		szName[_MAX_NAMESIZE];
		char		szLeader[_MAX_NAMESIZE];
	} MSG_Info;
	
	MSG_Info*	m_pInfo;
	
};

#endif
