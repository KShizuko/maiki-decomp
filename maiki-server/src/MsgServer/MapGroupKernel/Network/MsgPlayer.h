#if !defined(AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_CD895F36A959__INCLUDED_)
#define AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_CD895F36A959__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const BYTE	PLAYERINFO_TYPE_OTHER_QUERY	= 1;
const DWORD	MASK_SYNID			= 0x00FFFFFF;
const DWORD	MASK_RANK_SHIFT		= 24;

class CUser;
class IRole;
class CMsgPlayer : public CNetMsg  
{
public:
	CMsgPlayer();
	virtual ~CMsgPlayer();

public:	
	BOOL			Create		(IRole* pRole, BYTE ucData = 0);

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID id;
		DWORD dwLookFace;
		union
		{
			DWORD	dwStatus[4];
			struct
			{
				USHORT usStatuaryLife;
				USHORT usStatuaryFrame;
			};
		};

		union
		{
			DWORD	dwSynID_Rank;
			OBJID	idOwner;
		};
		
		DWORD dwArmorType;
		DWORD dwWeaponRType;
		
		union
		{
			DWORD	dwMantleType;
			struct {
				USHORT	usMaxLife;
				USHORT	usMonsterLife;
			};
		};

		union
		{
			DWORD dwMountType;
			struct
			{
				USHORT usLife;
				USHORT usLevel;
			};
		};

		USHORT usPosX, usPosY;
		USHORT usHair;

		char cLength;
		char cFat;
		
		UCHAR ucDir;
		UCHAR ucPose;
		UCHAR ucLevel;
		UCHAR ucProfession;

		union {
			struct {
				UCHAR ucActionSpeed;
				UCHAR ucTutorLevel;
				UCHAR ucMercenaryRank;
				UCHAR ucNobilityRank;
			};
			OBJID	idMonsterType;
		};
		UCHAR	ucData;
		UCHAR	ucTeamStatus;
		UCHAR	ucTeamMemberAmount;
		UCHAR	ucFlowerRank[4];
		UCHAR	ucSynMemberTitle;
		DWORD	dwBusinessType;
		OBJID	idFamily;
		USHORT	usFamilyRank;
		union {
			USHORT	usSynRankFlag;
			struct {
				USHORT	usSynRank : 15;
				USHORT	usSynMapOccupier : 1;
			};
		};
		USHORT	usCoach;
		UCHAR	ucWingLev;
		char szBuf[1];
	}MSG_Info;
	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;

};

#endif
