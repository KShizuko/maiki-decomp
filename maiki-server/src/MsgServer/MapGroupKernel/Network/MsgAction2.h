#if !defined(MK_MSGACTION2_H)
#define MK_MSGACTION2_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_ACTION2	=_MSG_GENERAL+32;

enum
{
	action2_MapPoint				= 1,
	action2_QueryCastleBuild		= 2,
	action2_QueryCastleItem			= 3,
	action2_PurchaseLand			= 5,
	action2_DropLand				= 6,
	action2_FetchLandIncome			= 7,
	action2_AddLandDeposit			= 8,
	action2_FetchLandDeposit		= 9,
	action2_QueryLandIncome			= 11,
	action2_PointLandToCastle		= 12,
	action2_CastleBuildUpLev		= 14,
	action2_EnterOwnCastle			= 15,
	action2_QueryLandInfo			= 16,
	action2_QueryMainCastle			= 17,
	action2_EnterNpcCastle			= 18,
	action2_PlaceCastleItem			= 20,
	action2_RemoveCastleItem		= 21,
	action2_MoveCastleItem			= 22,
	action2_TurnCastleItem			= 23,
	action2_CastleUplev				= 25,
	action2_CastleUplevToday		= 26,
	action2_LeaveCastle				= 27,
	action2_QueryCastleAmount		= 28,
	action2_QueryWhoInCastle		= 29,
	action2_TransTo					= 40,
	action2_CastleBuildAction		= 42,
	action2_DirectLottery			= 50,
	action2_ExchangeTutorExpBall	= 100,
	action2_QueryTutorExp			= 101,
	action2_FetchStudentRebornAward	= 102,
	action2_QueryStudentAwardList	= 103,
	action2_QueryStudentAward		= 104,
	action2_QueryFellowStudent		= 105,
	action2_TutorUplev				= 106,
	action2_QueryTutorExpData		= 107,
	action2_QueryUserLev			= 120,
	action2_XpLookFace				= 130,
	action2_BroadcastRoom			= 131,
	action2_AbortMagic				= 132,
	action2_QueryFee				= 140,
};

class CMsgAction2 : public CNetMsg
{
public:
	CMsgAction2();
	virtual ~CMsgAction2();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usAction, OBJID idUser, USHORT usData0, USHORT usData1, USHORT usData2, DWORD dwData = 0, DWORD dwData2 = 0);
	bool	CreateHead	(USHORT usAction, DWORD dwData);
	bool	CreateHead2	(USHORT usAction, OBJID idUser, DWORD dwData);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD		dwTimeStamp;
		DWORD		dwData2;
		OBJID		idUser;
		USHORT		usData0;
		USHORT		usData1;
		USHORT		usData2;
		USHORT		usAction;
		DWORD		dwData;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
