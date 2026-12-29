#if !defined(AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_CD895F36A959__INCLUDED_)
#define AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_CD895F36A959__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CPlayer;
extern CPlayer*	g_pViewPlayer;
extern OBJID	g_idViewPlayer;

class CMsgPlayer : public CNetMsg
{
public:
	CMsgPlayer();
	virtual ~CMsgPlayer();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		unsigned short unMsgSize;
		unsigned short unMsgType;

		OBJID id;
		DWORD dwLookFace;
		union
		{
			DWORD dwStatus[4];
			struct
			{
				USHORT usStatuaryLife;
				USHORT usStatuaryFrame;
			};
		};

		union
		{
			DWORD dwSynID_Rank;
			OBJID idOwner;
		};

		DWORD dwArmorType;
		DWORD dwWeaponRType;
		union
		{
			DWORD dwMantleType;
			DWORD dwMonsterLife;
		};

		union
		{
			DWORD dwMountType;
			DWORD dwMonsterLevel;
		};

		USHORT usPosX, usPosY;
		USHORT usHair;

		char cLength;
		char cFat;

		UCHAR ucDir;
		UCHAR ucPose;
		UCHAR ucLevel;
		UCHAR ucProfession;

		union
		{
			struct
			{
				UCHAR ucActionSpeed;

				unsigned char ucTutorLevel;
				unsigned char ucMercenaryLevel;
				unsigned char ucNobilityRank;
			};
			DWORD dwMonsterType;
		};
		UCHAR ucData40;
		UCHAR ucData41;
		UCHAR ucData42;
		UCHAR ucData43, ucData44, ucData45, ucData46;
		UCHAR ucData47;
		DWORD dwMirrorLook;
		DWORD dwData4C;
		USHORT usData50;
		USHORT usSynRank;
		USHORT usData54;
		UCHAR ucData56;
		char szBuf[1];
	}MSG_Info;



	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
	friend struct MsgPlayerProbe;

};

#endif
