#ifndef _MSGSCHOOLMEMBER_H
#define _MSGSCHOOLMEMBER_H

#include "NetMsg.h"
#include "NetStringPacker.h"
enum
{
		MESSAGEBOARD_DELMEMBER				= 1,
		MESSAGEBOARD_ADDMEMBER				= 2,
		MESSAGEBOARD_UPDATEMEMBER			= 3,
};

class CMsgSchoolMember : public CNetMsg 
{
public:
	CMsgSchoolMember();
	virtual ~CMsgSchoolMember();


public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);
	typedef struct
	{
		OBJID idMember;
		char szName[_MAX_NAMESIZE];
		char szMate[_MAX_NAMESIZE];
		UCHAR ucLevel;
		UCHAR ucProfession;
		UCHAR ucData26;
		USHORT usPkValue;
		USHORT usData2A;
		UCHAR ucNobilityRank;
		UCHAR ucRelation;
		UCHAR ucStatus;
		UCHAR ucData2F;
		DWORD dwSynID_Rank;
		DWORD dwData34;
		UCHAR ucData38;
		USHORT usData3A;
		DWORD dwData3C;
	} ST_MEMBERINFO;
	
	typedef struct
	{
		USHORT unMsgSize;
		USHORT unMsgType;
		
		UCHAR ucAction;
		UCHAR ucAmount;
		ST_MEMBERINFO setMember[1];
	}MSG_Info;
	MSG_Info*	m_pInfo;
};

#endif
