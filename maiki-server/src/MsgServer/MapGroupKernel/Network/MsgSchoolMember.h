#if !defined(AFX_MSGSCHOOLMEMBER_H__82E6220E_E387_4CA2_A66E_51466E54A627__INCLUDED_)
#define AFX_MSGSCHOOLMEMBER_H__82E6220E_E387_4CA2_A66E_51466E54A627__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {
	MESSAGEBOARD_DELMEMBER		= 1,
	MESSAGEBOARD_ADDMEMBER		= 2,
	MESSAGEBOARD_UPDATEMEMBER	= 3,
};

enum {
	RELATION_TEACHER = 1,
	RELATION_STUDENT,
	RELATION_STUDENTOFSTUDENT,
};

enum {
	MEMBERSTATUS_OFFLINE = 0,
	MEMBERSTATUS_ONLINE,
};

typedef struct
{
	OBJID	idMember;
	char	szName[_MAX_NAMESIZE];
	char	szMate[_MAX_NAMESIZE];
	UCHAR	ucLevel;
	UCHAR	ucProfession;
	UCHAR	ucBetrayalLevel;
	UCHAR	ucPart71;
	USHORT	usPkValue;
	USHORT	usSynRank;
	UCHAR	ucNobilityRank;
	UCHAR	ucRelation;
	UCHAR	ucStatus;
	UCHAR	ucMemberTitle;
	DWORD	dwSynID;
	DWORD	dwLookFace;
	USHORT	usStatus152;
	USHORT	usLevTotal;
	DWORD	dwJoinDate;
} ST_MEMBERINFO;
struct TutorInfoStruct;

class CMsgSchoolMember : public CNetMsg  
{
public:
	CMsgSchoolMember();
	virtual ~CMsgSchoolMember();

public:	
	BOOL	Create	(UCHAR ucAction, ST_MEMBERINFO* pMember, UCHAR ucAmount);
	BOOL	Append	(UCHAR ucRelation, UCHAR ucStatus, OBJID idMember, const char* pszName = NULL);
	bool	AppendStudent	(UCHAR ucRelation, UCHAR ucStatus, TutorInfoStruct* pTutorInfo);
	bool	AppendTutor		(UCHAR ucRelation, UCHAR ucStatus, TutorInfoStruct* pTutorInfo);
	BOOL	Append	(UCHAR ucRelation, UCHAR ucStatus, CUser* pUser, TutorInfoStruct* pTutorInfo = NULL);
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(CGameSocket* pSocket);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		UCHAR		ucAction;
		UCHAR		ucAmount;
		ST_MEMBERINFO	setMember[1];
	}MSG_Info;
	MSG_Info* m_pInfo;
};

#endif
