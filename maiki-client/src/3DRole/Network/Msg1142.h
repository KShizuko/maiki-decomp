#if !defined(AFX_MSG1142_H__INCLUDED_)
#define AFX_MSG1142_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

inline DWORD Msg1142Question(BOOL bData0, BOOL bData1)
{
	return bData1 ? (DWORD)(bData0 != 0) : (DWORD)(bData0 != 0) + 2;
}

class CMsg1142 : public CNetMsg
{
	friend struct Msg1142Probe;
public:
	CMsg1142();
	virtual ~CMsg1142();

public:
	BOOL			Create		(USHORT usAction, DWORD dwData0C);
	BOOL			Create		(USHORT usAction, DWORD dwData10, DWORD dwData0C);
	BOOL			CreateQuery	(BOOL bData0, BOOL bData1);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwData0;
		OBJID		idItem;
		OBJID		idType;
		USHORT		usAmount;
		USHORT		usAmountLimit;
		UCHAR		ucData10;
		UCHAR		ucGem1;
		UCHAR		ucGem2;
		UCHAR		ucMagic1;
		UCHAR		ucMagic2;
		UCHAR		ucMagic3;
		UCHAR		ucData16[2];
		DWORD		dwGrow;
		DWORD		dwData1C;
		DWORD		dwWarGhostExp;
		DWORD		dwGemAtkType;
		DWORD		dwAvailabeTime;
		UCHAR		ucData2C[5];
		UCHAR		ucData31;
		char		szData32[16];
		char		szData42[16];
		UCHAR		ucData52[2];
		DWORD		dwData54;
		char		szName[16];
		DWORD		dwData68;
		DWORD		dwData6C;
		int			nData70;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData4;
		USHORT		usAction;
		USHORT		usReserved;
		DWORD		dwData0C;
		union
		{
			DWORD	dwData10;
			USHORT	usAmount;
		};
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
