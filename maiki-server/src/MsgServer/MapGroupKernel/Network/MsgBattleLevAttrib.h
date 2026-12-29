#if !defined(MK_MSGBATTLELEVATTRIB_H)
#define MK_MSGBATTLELEVATTRIB_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_BATTLELEVATTRIB	=_MSG_GENERAL+1061;

enum
{
	actionBattleLevNone			= 0,
	actionBattleLevList			= 1,
	actionBattleLevExtraList	= 2,
};

class CMsgBattleLevAttrib : public CNetMsg
{
public:
	CMsgBattleLevAttrib();
	virtual ~CMsgBattleLevAttrib();

public:
	BOOL	Create		(BYTE btAction, OBJID idUser);
	BOOL	SetAttrib	(int nIndex, DWORD dwData1, DWORD dwData2);
	BOOL	AppendValue	(int nKind, int nData1, int nData2);
	BOOL	AppendName	(int nKind, const char* pszName, int nData);
	BOOL	AppendValue3(int nKind, int nData1, int nData2, int nData3);
	BOOL	AppendEudemon(const char* pszEudName, int nStarLev, bool bAlive, bool bReborn, int nStar);
	BOOL	AppendEudemonEx(const char* pszEudName, int nType, int nRank, int nRankValue, int nPower);
	BOOL	AppendUser	(const char* pszUserName, int nData);
	BOOL	AppendString(const char* pcszStr);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		BYTE		btAction;
		OBJID		idUser;
		union
		{
			struct
			{
				UCHAR	setData[14];
				USHORT	usTotal;
			}infoList;
			struct
			{
				USHORT	usSynRank;
				UCHAR	ucTotemShare;
				UCHAR	ucNobilityRank;
				UCHAR	ucNobilityValue;
				UCHAR	ucXpAdd;
				USHORT	usBitten;
				USHORT	usMagicField;
				UCHAR	ucCastleLev;
			}infoExtra;
		};
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

protected:
	CNetStringPacker	m_StrPacker;
};

#endif
