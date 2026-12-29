#if !defined(AFX_MSG1118_H__INCLUDED_)
#define AFX_MSG1118_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1118 : public CNetMsg
{
	friend struct Msg1118Probe;
public:
	CMsg1118();
	virtual ~CMsg1118();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

	BOOL			Create		(USHORT usAction, OBJID idUser, OBJID idSkill);
	BOOL			Create		(USHORT usAction, OBJID idUser, OBJID idTarget, USHORT usPosX, USHORT usPosY, OBJID idSkill);
	BOOL			CreateSkill	(USHORT usAction, DWORD dwMagic0, DWORD dwMagic1, DWORD dwMagic2, DWORD dwMagic3, OBJID idSkill);
	static void		Encode		(OBJID idUser, OBJID* pSkill, OBJID* pTarget, USHORT* pPosX, USHORT* pPosY)
	{
		DWORD dw = (*pSkill + 0x65876EDD) ^ idUser ^ 0x92738439;
		*pSkill = (dw >> 21) | (dw << 11);
		dw = (*pTarget + 0x746F4AE6) ^ idUser ^ 0x5F2D2463;
		*pTarget = (dw >> 19) | (dw << 13);
		dw = (DWORD)(*pPosX - 0xDD12) & 0xFFFF;
		*pPosX = (USHORT)(((dw >> 1) | (dw << 15)) ^ idUser ^ 0x2ED6);
		dw = (DWORD)(*pPosY - 0x76DE) & 0xFFFF;
		*pPosY = (USHORT)(((dw >> 5) | (dw << 11)) ^ idUser ^ 0xB99B);
	}

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		idUser;
		USHORT		usAction;
		USHORT		usReserved;
		OBJID		idSkill;
		union
		{
			DWORD	dwMagic[4];
			struct
			{
				OBJID	idTarget;
				USHORT	usPosX;
				USHORT	usPosY;
				DWORD	dwTime;
				USHORT	usCheck;
				USHORT	usReserved2;
			};
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
