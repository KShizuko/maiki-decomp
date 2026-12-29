#if !defined(AFX_MSGSYNATTRINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_)
#define AFX_MSGSYNATTRINFO_H__683B9A1E_9C3D_41E1_B90D_8DF5ABE79632__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "User.h"
#include "SynAttr.h"

class CMsgSynAttrInfo : public CNetMsg
{
public:
	CMsgSynAttrInfo();
	virtual ~CMsgSynAttrInfo();

	BOOL	Create		(SynAttrInfoStruct* pInfo, CSyndicate* pSyn);
	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

protected:
#pragma pack(push, 4)
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		idSyn;
		int 		nProffer;
		__int64		i64SyndicateFund;
		DWORD		dwSyndicateEmoney;
		DWORD		dwSyndicatePopulation;
		DWORD		dwSyndicateRepute;
		USHORT		usMantle;
		USHORT		usRankShow;
		UCHAR		ucSynRank;
		UCHAR		ucLevel;
		UCHAR		ucMemberTitle;
		char		szLeader[_MAX_NAMESIZE];
	}MSG_Info;
#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
