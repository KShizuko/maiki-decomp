#if !defined(AFX_MSGEUDPACKAGE_H__INCLUDED_)
#define AFX_MSGEUDPACKAGE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgEudPackage : public CNetMsg
{
	friend struct MsgEudPackageProbe;
public:
	CMsgEudPackage();
	virtual ~CMsgEudPackage();

public:
	BOOL			Create		(UCHAR ucAction, UCHAR ucType, OBJID id, DWORD dwData, DWORD dwData0A = 0);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	void			AddItem		(int nIndex);
	void			SetHeroData62A0	();
	void			SetHeroItem6714	();

#pragma pack(push, 1)
	typedef struct
	{
		OBJID		idItem;
		DWORD		dwType;
		USHORT		usMinAttack;
		USHORT		usMaxAttack;
		USHORT		usMagicAttackModify;
		USHORT		usMagicAttack;
		USHORT		usDefense;
		USHORT		usMagicDefence;
		USHORT		usWarGhostExp;
		USHORT		usOriginalAmountLimit;
		USHORT		usAmount;
		USHORT		usData274;
		DWORD		dwUnknown1C;
		DWORD		dwData30;
		DWORD		dwData34;
		UCHAR		ucData31C;
		UCHAR		ucAmountLimit;
		UCHAR		ucStatus;
		UCHAR		ucData04;
		USHORT		usLuck;
		UCHAR		ucGem1;
		UCHAR		ucMagic1;
		UCHAR		ucMagic2;
		UCHAR		ucMagic3;
		UCHAR		ucData2B4;
		UCHAR		ucData2B5;
		USHORT		usData2C4;
		USHORT		usData2C0;
		USHORT		usData2B8;
		USHORT		usData2BC;
		DWORD		dwData2AC;
		DWORD		dwData2B0;
		DWORD		dwAvailabeTime;
		USHORT		usData14;
		USHORT		usData0B4;
		DWORD		dwData390;
		char		szName[16];
	}EudItemInfo;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		id;
		UCHAR		ucAction;
		UCHAR		ucType;
		DWORD		dwData0A;
		union
		{
			DWORD	dwData;
			struct
			{
				USHORT		usAmount;
				EudItemInfo	setItem[10];
			};
		};
	}MSG_Info;
#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
