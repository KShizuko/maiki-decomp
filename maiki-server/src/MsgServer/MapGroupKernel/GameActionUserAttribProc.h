#if !defined(AFX_GAMEACTIONUSERATTRIBPROC_H__MK0187_INCLUDED_)
#define AFX_GAMEACTIONUSERATTRIBPROC_H__MK0187_INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include <map>
#include <string>
#include "UserTable.h"

class CUser;

typedef bool (*PROCESS_USERATTRIB_FUNC)(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);

class CGameActionUserAttribProc
{
public:
	CGameActionUserAttribProc();
	virtual ~CGameActionUserAttribProc();
	void	Release()		{ delete this; }

public:
	bool	Create	();
	bool	Process	(CActionData* pAction, CUser* pUser, LPCTSTR pszAttr, LPCTSTR pszOpt, LPCTSTR pszData);

protected:
	void	Init	();

protected:
	struct ATTRPROC_INFO
	{
		char						szName[64];
		PROCESS_USERATTRIB_FUNC		pFunc;
	};
	enum { MAX_ATTRPROC = 57 };
	static ATTRPROC_INFO	s_setAttrProc[MAX_ATTRPROC];

	typedef std::map<std::string, PROCESS_USERATTRIB_FUNC>	PROC_MAP;
	PROC_MAP		m_setProc;

	struct MK_EXPAWARD_INFO { DWORD dwPart33; DWORD dwSource; __int64 i64Exp; __int64 i64Exp2; };

protected:
	static bool	ProcessLife                 (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMana                 (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMoney                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessEMoney               (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessExp                  (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessPk                   (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessProfession           (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessLevel                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessForce                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessSpeed                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessDexterity            (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessHealth               (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessSoul                 (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessRank                 (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessRankshow             (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessIterator             (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessCrime                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessGamecard             (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessGamecard2            (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessXp                   (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMetempsychosis       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessNobilityRank         (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMercenaryRank        (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMercenaryExp         (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessExploit              (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMaxlifepercent       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMaxlifevalue         (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessTutorExp             (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessTutorLevel           (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessSynProffer           (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMaxeudemon           (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessEudemonBoordSize     (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessMedalSelect          (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessTotalbattlelev       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessExtrabattlelev       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessCheatTime            (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessBonuspoint           (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessLeaveFamilyTimes     (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessWallowState          (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessAccuWallowTime       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessAgeType              (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessTokenEmoney          (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessWood                 (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessStone                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessCoach                (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessPromptVer            (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessCastleNum            (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessCastleLev            (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessNobRankDonate        (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessBatchHatchSize       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessStorageMoney         (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessShadinessMoney       (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessShadinessEmoney      (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessBusiness             (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessExpPercent           (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessType                 (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
	static bool	ProcessPunishStatus         (CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData);
};

#endif
