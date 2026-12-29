#if !defined(AFX_MSGUSERINFO_H__DFC94B21_4F65_11D5_A212_0000E8E7F527__INCLUDED_)
#define AFX_MSGUSERINFO_H__DFC94B21_4F65_11D5_A212_0000E8E7F527__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsgUserInfo : public CNetMsg
{
public:
	CMsgUserInfo();
	virtual ~CMsgUserInfo();

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		unsigned short unMsgSize;
		unsigned short unMsgType;

		OBJID id;
		DWORD dwLookFace;
		USHORT usHair;
		char cLength;
		char cFat;

		DWORD dwMoney;
		DWORD dwEmoney;
		DWORD dwExp[2];

		int	  dwTutorExp;
		DWORD dwMercenaryExp;

		int	   nPotential;
		USHORT usForce;
		USHORT usConstitution;
		USHORT usDexterity;
		USHORT usSpeed;
		USHORT usHealth;
		USHORT usSoul;

		USHORT usAdditionalPoint;

		USHORT usLife;
		USHORT usMaxLife;
		USHORT usMana;
		DWORD dwData40;
		DWORD dwData44;
		SHORT  sPk;

		UCHAR ucLevel;
		UCHAR ucProfession;
		UCHAR ucNobility;
		UCHAR ucMetempsychosis;
		UCHAR ucAutoAllot;

		UCHAR ucTutorLevel;
		UCHAR ucMercenaryLevel;

		UCHAR ucNobilityRank;
		USHORT usMaxEudemon;
		DWORD dwExploit;
		DWORD dwData50;
		UCHAR ucData54;
		UCHAR ucData5D;
		UCHAR ucData5E[2];
		USHORT usData60;
		DWORD dwMask[5][2];
		DWORD dwData8C;
		DWORD dwData90;
		DWORD dwData94;
		DWORD dwData98;

		char szBuf[1];
	}MSG_Info;
	

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
	friend struct MsgUserInfoProbe;
};

#endif
