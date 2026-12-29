#if !defined(AFX_MSGDIR_H__950C0770_DB2D_4D79_970C_E2863ECE9614__INCLUDED_)
#define AFX_MSGDIR_H__950C0770_DB2D_4D79_970C_E2863ECE9614__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {
		actionNone				=0,
		actionEnterMap			=0x2545,
		actionGetItemSet		=0x2546,
		actionGetGoodFriend		=0x2547,
		actionGetWeaponSkillSet	=0x2552,
		actionGetMagicSet		=0x2553,
		actionChgDir			=0x2538,
		actionEmotion			=0x253A,
		actionChgMap			=0x253E,
		actionFlyMap			=0x253F,
		actionUplev				=0x254E,
		actionXpCLear			=0x254F,
		actionReborn			=0x2550,
		actionDelRole			=0x2551,
		actionSetPkMode			=0x2554,
		actionGetSynAttr		=0x2555,
		actionMine				=0x255B,
		actionTeamMemeberPos	=0x255C,
		actionQueryPlayer		=0x255D,
		actionAbortMagic		=0x255E,
		actionMapARGB			=0x255F,
		actionQueryTeamMember	=0x2561,
		actionKickBack			=0x2570,
		actionDropSkill			=0x2572,
		actionDropMagic			=0x2571,
		actionCreateBooth		=0x2562,
		actionResumeBooth		=0x2564,
		actionDestroyBooth		=0x2565,
		actionPostCmd			=0x2567,
		actionQueryEquipment	=0x2568,
		actionAbortTransform	=0x2569,
		actionLanding			=0x256B,
		actionGetMoney			=0x256C,
		actionQueryEnemyInfo	=0x256E,
		actionSoundEffect		=0x2573,
		actionOpenDialog		=0x257C,
		actionDisappear			=0x2598,
		actionLeaveMap			=0x2549,
		actionJump				=0x254A,
		actionEquip				=0x254C,
		actionUnequip			=0x254D,
		actionGhost				=0x2556,
		actionSynchro			=0x2557,
		actionQueryFriendInfo	=0x2558,
		actionQueryLeaveWord	=0x2559,
		actionChangeFace		=0x255A,
		actionCombineSubSyn		=0x256A,
		actionStudentApply		=0x257F,
		actionTeacherApply		=0x2580,
		actionAgreeStudentApply	=0x2581,
		actionAgreeTeacherApply	=0x2582,
		actionDismissStudent	=0x2583,
		actionLeaveTeacher		=0x2584,
		actionQuerySchoolMember	=0x2585,
		actionTeacherRequest	=0x2586,
		actionQueryStudentsOfStudent	=0x2595,
		actionQueryPlayerTaskAcceptedList	=0x2587,
		actionQueryPlayerTaskUnacceptedList	=0x2588,
		actionQueryPlayerMyTaskList			=0x258A,
		actionQueryPlayerTaskDetail			=0x258B,
		actionAcceptPlayerTask				=0x258F,
		actionCancelPlayerTask				=0x2591,
		actionLockUser			=0x2592,
		actionUnLockUser		=0x2593,
		actionMagicTrack		=0x2594,
		actionBurstXp			=0x2596,
		action25E1				=0x25E1,
		action25E2				=0x25E2,
		action25E3				=0x25E3,
		action25E4				=0x25E4,
		action2624				=0x2624,
		action263B				=0x263B,
		actionChangeToRandomPos	=0x2597,
		action259A				=0x259A,
		action259D				=0x259D,
		action259E				=0x259E,
		actionQueryCharmSort	=0x25A3,
		actionQuerySkillSet		=0x25A4,
		actionQueryPwdState		=0x25A6,
		actionQueryCard			=0x25A7,
		action25CC				=0x25CC,
		actionGetFamilyAttr		=0x266A,
		action261B				=0x261B,
		action263C				=0x263C,
		action263D				=0x263D,
		action2645				=0x2645,
		action2646				=0x2646,
		action266C				=0x266C,
		action2673				=0x2673,
		action2674				=0x2674,
		action2675				=0x2675,
		action267B				=0x267B,
		action267D				=0x267D,
		action267E				=0x267E,
		action2680				=0x2680,
		action2681				=0x2681,
		action25CD				=0x25CD,
		actionStampParity		=0x25CE,
		action25CF				=0x25CF,
		action25D2				=0x25D2,
		action25D8				=0x25D8,
		action25D9				=0x25D9,
		action25DA				=0x25DA,
		actionCheckCarryStatus	=0x25F4,
		actionMotionCheck	=0x25D7,
		action2609				=0x2609,
		action260E				=0x260E,
		action2611				=0x2611,
		action2612				=0x2612,
		action2613				=0x2613,
		action2614				=0x2614,
		action2615				=0x2615,
		action2616				=0x2616,
		action2617				=0x2617,
		action2618				=0x2618,
		action2619				=0x2619,
		action261A				=0x261A,
		actionTableClear		=0x261F,
		action2620				=0x2620,
		actionProbeResult		=0x2621,
		action2622				=0x2622,
		action2625				=0x2625,
		action2628				=0x2628,
		action2629				=0x2629,
		action262A				=0x262A,
		action262D				=0x262D,
		action262E				=0x262E,
		action2663				=0x2663,
		action2664				=0x2664,
		actionTableRequest		=0x261D,
		actionTableAct			=0x261E,
};

class CMsgAction : public CNetMsg
{
public:
	CMsgAction();
	virtual ~CMsgAction();

	BOOL	Create	(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData=0);
	BOOL	Create	(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY, DWORD dwTimeStamp=0);
	BOOL	Create	(DWORD dwFirst, OBJID idUser, DWORD dwData, USHORT usAction);
	BOOL	Create	(OBJID idUser, USHORT usAction);
	BOOL	Create	(DWORD dwFirst, OBJID idUser, USHORT usAction);
	BOOL	CreatePos	(DWORD dwFirst, OBJID idUser, int nPosX, int nPosY, USHORT usAction);
	BOOL	CreateDir	(OBJID idUser, DWORD dwFirst, DWORD dwData, USHORT usDir, USHORT usAction);
	BOOL	CreateStamp	(DWORD dwFirst, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData);
	BOOL	CreateData	(DWORD dwFirst, OBJID idUser, DWORD dwData, USHORT usAction);

protected:
	DWORD	EncodeData	(USHORT usAction, DWORD dwData);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwTimeStamp;

		OBJID		idUser;
		USHORT		unPosX, unPosY;
		USHORT		unDir;
		union {
			OBJID		idTarget;
			DWORD		dwData;
			INT			iData;
			BOOL		bSucDone;
			struct {
				USHORT usTargetPosX;
				USHORT usTargetPosY;
			};
		};

		USHORT		usAction;
	}MSG_Info;

	MSG_Info*	m_pInfo;

};

#endif
