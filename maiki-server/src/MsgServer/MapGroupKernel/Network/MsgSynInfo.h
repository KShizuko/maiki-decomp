#if !defined(AFX_MSGSYNINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_)
#define AFX_MSGSYNINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "Syndicate.h"

enum { SYN_QUERY_NONE = 0, SYN_QUERY_OTHER = 1, SYN_QUERY_SNOOP = 2 };

class CMsgSynInfo : public CNetMsg
{
public:
	CMsgSynInfo();
	virtual ~CMsgSynInfo();

	BOOL	Create		(CSyndicate* pSyn, WORD wType);
	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

protected:
#pragma pack(push, 4)
	typedef struct {
		MSGHEAD_DEFINE

		USHORT		usType;
		USHORT		usPart66;
		OBJID		idSyn;
		OBJID		idFealty;
		__int64		i64SyndicateFund;
		DWORD		dwSyndicateEmoney;
		DWORD		dwSyndicatePopulation;
		UCHAR		ucRank;
		UCHAR		ucSaint;
		UCHAR		ucMemberTitle;
		char		szName[_MAX_NAMESIZE];
		char		szLeader[_MAX_NAMESIZE];
	}MSG_Info;
#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
