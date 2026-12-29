#include "MapGroup.h"
#include "User.h"
#include "GameActionUserAttribProc.h"
#include "MsgUserAttrib.h"
#include "NetStringPacker.h"
#include "MsgName.h"
#include "EudemonOfficial.h"
#include "UserHatchBatchPackage.h"
#include "SynAttr.h"
#include "FamilyMgr.h"
#include "CastleMgr.h"
#include "Castle.h"
#include "LevExp.h"
#include "GameConfig.h"
#include "GameLogicFunc.h"

CGameActionUserAttribProc::ATTRPROC_INFO	CGameActionUserAttribProc::s_setAttrProc[MAX_ATTRPROC] = {
	{ "life",				ProcessLife },
	{ "mana",				ProcessMana },
	{ "money",				ProcessMoney },
	{ "e_money",			ProcessEMoney },
	{ "exp",				ProcessExp },
	{ "pk",					ProcessPk },
	{ "profession",			ProcessProfession },
	{ "level",				ProcessLevel },
	{ "force",				ProcessForce },
	{ "speed",				ProcessSpeed },
	{ "dexterity",			ProcessDexterity },
	{ "health",				ProcessHealth },
	{ "soul",				ProcessSoul },
	{ "rank",				ProcessRank },
	{ "rankshow",			ProcessRankshow },
	{ "iterator",			ProcessIterator },
	{ "crime",				ProcessCrime },
	{ "gamecard",			ProcessGamecard },
	{ "gamecard2",			ProcessGamecard2 },
	{ "xp",					ProcessXp },
	{ "metempsychosis",		ProcessMetempsychosis },
	{ "nobility_rank",		ProcessNobilityRank },
	{ "mercenary_rank",		ProcessMercenaryRank },
	{ "mercenary_exp",		ProcessMercenaryExp },
	{ "exploit",			ProcessExploit },
	{ "maxlifepercent",		ProcessMaxlifepercent },
	{ "maxlifevalue",		ProcessMaxlifevalue },
	{ "tutor_exp",			ProcessTutorExp },
	{ "tutor_level",		ProcessTutorLevel },
	{ "syn_proffer",		ProcessSynProffer },
	{ "maxeudemon",			ProcessMaxeudemon },
	{ "eudemon_boord_size",	ProcessEudemonBoordSize },
	{ "medal_select",		ProcessMedalSelect },
	{ "totalbattlelev",		ProcessTotalbattlelev },
	{ "extrabattlelev",		ProcessExtrabattlelev },
	{ "cheat_time",			ProcessCheatTime },
	{ "bonuspoint",			ProcessBonuspoint },
	{ "LeaveFamilyTimes",	ProcessLeaveFamilyTimes },
	{ "wallow_state",		ProcessWallowState },
	{ "accu_wallow_time",	ProcessAccuWallowTime },
	{ "age_type",			ProcessAgeType },
	{ "token_emoney",		ProcessTokenEmoney },
	{ "wood",				ProcessWood },
	{ "stone",				ProcessStone },
	{ "coach",				ProcessCoach },
	{ "prompt_ver",			ProcessPromptVer },
	{ "castle_num",			ProcessCastleNum },
	{ "castle_lev",			ProcessCastleLev },
	{ "nob_rank_donate",	ProcessNobRankDonate },
	{ "batch_hatch_size",	ProcessBatchHatchSize },
	{ "storage_money",		ProcessStorageMoney },
	{ "shadiness_money",	ProcessShadinessMoney },
	{ "shadiness_emoney",	ProcessShadinessEmoney },
	{ "business",			ProcessBusiness },
	{ "exp_percent",		ProcessExpPercent },
	{ "type",				ProcessType },
	{ "punish_status",		ProcessPunishStatus },
};

CGameActionUserAttribProc::CGameActionUserAttribProc()
{
}

CGameActionUserAttribProc::~CGameActionUserAttribProc()
{
}

bool CGameActionUserAttribProc::Create()
{
	Init();
	return true;
}

void CGameActionUserAttribProc::Init()
{
	m_setProc.clear();
	for(int i = 0; i < MAX_ATTRPROC; i++)
	{
		char* pszName = _strlwr(s_setAttrProc[i].szName);
		if(m_setProc.find(pszName) == m_setProc.end())
			m_setProc[pszName] = s_setAttrProc[i].pFunc;
	}
}

bool CGameActionUserAttribProc::Process(CActionData* pAction, CUser* pUser, LPCTSTR pszAttr, LPCTSTR pszOpt, LPCTSTR pszData)
{
	CHECKF(pUser);
	CHECKF(pszAttr);

	char	szAttr[64] = "";
	SafeCopy(szAttr, pszAttr, sizeof(szAttr));
	PROC_MAP::iterator iter = m_setProc.find(_strlwr(szAttr));
	if(iter == m_setProc.end() || !iter->second)
	{
		::DataLogSave("ACTION_USER_ATTR %u %s", pAction->GetKey(), szAttr);
		return false;
	}

	return (iter->second)(pAction, pUser, pszOpt, pszData);
}

bool CGameActionUserAttribProc::ProcessLife(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->AddAttrib(_USERATTRIB_LIFE, nData, SYNCHRO_TRUE);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetLife() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetLife() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMana(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->AddAttrib(_USERATTRIB_MANA, nData, SYNCHRO_TRUE);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMana() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMana() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMoney(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nFlag = pAction->GetInt(ACTIONDATA_DATA);
	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		if(nFlag == 1 && ConfigSet()->IsOpen(6005))
		{
			if(pUser->GetFatigueState() == 1)
				nData /= 2;
			else if(pUser->GetFatigueState() == 2)
				return true;
		}
		return pUser->AddAttrib(_USERATTRIB_MONEY, nData, SYNCHRO_TRUE);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMoney() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMoney() < nData);
	}
	else if(strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_MONEY, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessEMoney(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData || !pAction)
		return false;

	int nFlag = pAction->GetInt(ACTIONDATA_DATA);
	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		if(nFlag == 1 && ConfigSet()->IsOpen(6005))
		{
			if(pUser->GetFatigueState() == 1)
				nData /= 2;
			else if(pUser->GetFatigueState() == 2)
				return true;
		}
		if(!pUser->AddAttrib(_USERATTRIB_EMONEY, nData, SYNCHRO_TRUE))
			return false;
		::EmoneyTraceLog(nData > 0 ? 1 : 0x10, nData > 0 ? ID_NONE : pUser->GetID(), nData > 0 ? pUser->GetID() : ID_NONE, abs(nData));
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetEmoney() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetEmoney() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessExp(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	__int64 i64Data = _atoi64(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		__int64 i64Bonus = 0;
		CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
		if(pOfficial && pOfficial->GetPart45() == 1)
			i64Bonus = pOfficial->GetPart33() * i64Data / 1000;

		__int64 i64Exp = i64Data + i64Bonus;
		MK_EXPAWARD_INFO info = { 0, 5, i64Exp, i64Exp };
		pUser->AwardTeamXPExp(i64Exp, (int)&info);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetExp() == i64Data);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetExp() < i64Data);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessExpPercent(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(nData > 10000 || nData < 0)
		return false;

	CLevExpData* pLevExp = LevExpSet()->QueryLevExp(pUser->GetEudemonQueryA(), pUser->GetLev());
	if(!pLevExp)
	{
		::DataLogSave("Level experience table: type[%u] level[%u] wrong.", pUser->GetEudemonQueryA(), pUser->GetLev());
		return false;
	}

	__int64 i64Exp = ::MulDivInt64(pLevExp->GetInt64(LEVEXPDATA_USRUPLEVEXP), nData, 10000);
	if(strcmp(pszOpt, "+=") == 0)
	{
		MK_EXPAWARD_INFO info = { 0, 5, i64Exp, i64Exp };
		pUser->AwardTeamXPExp(i64Exp, (int)&info);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetExp() == i64Exp);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetExp() < i64Exp);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessPk(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddPk(nData);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		if(pUser->GetPk() == nData)
			return true;
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		if(pUser->GetPk() < nData)
			return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessProfession(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetProfession() == nData);
	}
	else if(strcmp(pszOpt, ">=") == 0)
	{
		return (pUser->GetProfession() >= nData);
	}
	else if(strcmp(pszOpt, "<=") == 0)
	{
		return (pUser->GetProfession() <= nData);
	}
	else if(strcmp(pszOpt, "set") == 0)
	{
		pUser->QueryDataForAction()->SetProfession(nData, true);
		pUser->SetAttrib(_USERATTRIB_PORFESSION, nData, SYNCHRO_BROADCAST);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessLevel(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		if((int)(pUser->GetLev() + nData) >= ConfigSet()->GetType2001())
			nData = ConfigSet()->GetType2001() - pUser->GetLev();
		if(nData <= 0)
			return false;

		for(int i = 0; i < nData; i++)
			pUser->UpLevelOne();
		pUser->BroadcastUpLevel(nData);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		if(pUser->GetLev() == nData)
			return true;
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		if(pUser->GetLev() < nData)
			return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessForce(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_FORCE, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return ((int)pUser->QueryDataForAction()->GetForce() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return ((int)pUser->QueryDataForAction()->GetForce() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessSpeed(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_SPEED, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return ((int)pUser->GetSpeed() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return ((int)pUser->GetSpeed() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessDexterity(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_DEX, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return ((int)pUser->GetDex() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return ((int)pUser->GetDex() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessHealth(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_HEALTH, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return ((int)pUser->QueryDataForAction()->GetHealth() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return ((int)pUser->QueryDataForAction()->GetHealth() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessSoul(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_SOUL, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return ((int)pUser->QueryDataForAction()->GetSoul() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return ((int)pUser->QueryDataForAction()->GetSoul() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessRank(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(pUser->GetSynID() == ID_NONE)
		return false;

	if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetSynRank() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetSynRank() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessRankshow(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(pUser->GetSynID() == ID_NONE)
		return false;

	if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetSynRankShow() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetSynRankShow() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessIterator(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "=") == 0)
	{
		pUser->TaskIterator() = nData;
		return true;
	}
	else if(strcmp(pszOpt, "<=") == 0)
	{
		if (pUser->TaskIterator() <= nData)
			return true;
	}
	else if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->TaskIterator() += nData;
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		if (pUser->TaskIterator() == nData)
			return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessCrime(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		if (nData == 0)
			return (pUser->QueryStatus(STATUS_CRIME) == NULL);
		else
			return (pUser->QueryStatus(STATUS_CRIME) != NULL);
	}
	else if (strcmp(pszOpt, "set") == 0)
	{
		if (nData == 0)
		{
			pUser->QueryRole()->DetachStatus(STATUS_CRIME);
			return true;
		}
		else
		{
			pUser->SetCrimeStatus(STATUS_CRIME, CRIME_KEEP_SECS);
			return true;
		}
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessGamecard(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->CountCard() == nData);
	}
	else if(strcmp(pszOpt, ">=") == 0)
	{
		return (pUser->CountCard() >= nData);
	}
	else if(strcmp(pszOpt, "<=") == 0)
	{
		return (pUser->CountCard() <= nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessGamecard2(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->CountCard2() == nData);
	}
	else if(strcmp(pszOpt, ">=") == 0)
	{
		return (pUser->CountCard2() >= nData);
	}
	else if(strcmp(pszOpt, "<=") == 0)
	{
		return (pUser->CountCard2() <= nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessXp(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddXp(nData);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMetempsychosis(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMetempsychosis() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMetempsychosis() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessNobilityRank(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetNobilityRank() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetNobilityRank() < nData);
	}
	else if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_NOBILITYRANK, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_NOBILITYRANK, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMercenaryRank(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMercenaryRank() == nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMercenaryRank() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_MERCENARYRANK, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMercenaryExp(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMercenaryExp() == nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMercenaryExp() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_MERCENARYEXP, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessExploit(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetExploit() == nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetExploit() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_EXPLOIT, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMaxlifepercent(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_MAXLIFEPERCENT, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetMaxLifePercent() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QueryDataForAction()->GetMaxLifePercent() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMaxlifevalue(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		int nBase = (int)pUser->QueryDataForAction()->GetHealth() * 10;
		int nPercent = nData * 1000 / nBase + ((nData * 1000 % nBase) ? 1 : 0);
		pUser->AddAttrib(_USERATTRIB_MAXLIFEPERCENT, nPercent, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetHealth() * pUser->QueryDataForAction()->GetMaxLifePercent() * 10 / 1000 == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return ((int)(pUser->QueryDataForAction()->GetHealth() * pUser->QueryDataForAction()->GetMaxLifePercent() * 10 / 1000) < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessTutorExp(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetTutorExp() == nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetTutorExp() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_TUTOR_EXP, nData, SYNCHRO_TRUE);
		return true;
	}
	else if (strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_TUTOR_EXP, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessTutorLevel(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetTutorLevel() == nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetTutorLevel() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_TUTOR_LEVEL, nData, SYNCHRO_TRUE);
		return true;
	}
	else if (strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_TUTOR_LEVEL, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessSynProffer(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QuerySynProffer() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		CSynAttr* pSynAttr = pUser->QuerySynAttr();
		if(pSynAttr)
			pSynAttr->AddProffer(nData);
		return true;
	}
	else if (strcmp(pszOpt, "=") == 0)
	{
		CSynAttr* pSynAttr = pUser->QuerySynAttr();
		if(pSynAttr)
			pSynAttr->SetProffer(nData);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMaxeudemon(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMedalSelect() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_MAXEUDEMON, nData, SYNCHRO_TRUE);
		return true;
	}
	else if (strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_MAXEUDEMON, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessEudemonBoordSize(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetEudBroodPackSize() < nData);
	}
	else if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetEudBroodPackSize() == nData);
	}
	else if (strcmp(pszOpt, "=") == 0)
	{
		if(nData > pUser->GetEudBroodPackSize())
			return pUser->SetEudBroodPackSize(nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		if(nData > 0)
			return pUser->SetEudBroodPackSize(pUser->GetEudBroodPackSize() + nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessMedalSelect(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_MAXEUDEMON, nData, SYNCHRO_TRUE);
		return true;
	}
	else if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMedalSelect() == nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMedalSelect() < nData);
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		if(nData > 0)
		{
			pUser->SetAttrib(_USERATTRIB_MAXEUDEMON, (int)pUser->GetMedalSelect() + nData, SYNCHRO_TRUE);
			return true;
		}
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessTotalbattlelev(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetLevTotal(0) == nData);
	}
	else if (strcmp(pszOpt, ">=") == 0)
	{
		return (pUser->GetLevTotal(0) >= nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessExtrabattlelev(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetLevAddition(0) == nData);
	}
	else if (strcmp(pszOpt, ">=") == 0)
	{
		return (pUser->GetLevAddition(0) >= nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessCheatTime(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "=") == 0)
	{
		pUser->QueryDataForAction()->SetCheatTime(nData, true);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessBonuspoint(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().dwBonus_points == nData);
	}
	else if (strcmp(pszOpt, ">=") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().dwBonus_points >= nData);
	}
	else if (strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_BONUSPOINT, nData, SYNCHRO_TRUE);
		return true;
	}
	else if (strcmp(pszOpt, "+=") == 0)
	{
		pUser->AddAttrib(_USERATTRIB_BONUSPOINT, nData, SYNCHRO_TRUE);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessLeaveFamilyTimes(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	int nTimes = FamilyMgr()->GetLeaveTimes(pUser->GetID());
	if (strcmp(pszOpt, "==") == 0)
	{
		return (nTimes == nData);
	}
	else if (strcmp(pszOpt, ">") == 0)
	{
		return (nTimes > nData);
	}
	else if (strcmp(pszOpt, ">=") == 0)
	{
		return (nTimes >= nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (nTimes < nData);
	}
	else if (strcmp(pszOpt, "<=") == 0)
	{
		return (nTimes <= nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessWallowState(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	CHECKF(pUser && pszOpt && pszData);

	int nData = atoi(pszData);
	int nState = pUser->GetFatigueState();
	if (strcmp(pszOpt, "==") == 0)
	{
		return (nState == nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessAccuWallowTime(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	CHECKF(pUser && pszOpt && pszData);

	int nData = atoi(pszData);
	int nTime = 0;
	if (pUser->GetAgeType() == 1)
		nTime = pUser->GetFatigueMinutes();
	if (strcmp(pszOpt, "==") == 0)
	{
		return (nTime == nData);
	}
	else if (strcmp(pszOpt, ">=") == 0)
	{
		return (nTime >= nData);
	}
	else if (strcmp(pszOpt, "<") == 0)
	{
		return (nTime < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessAgeType(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	CHECKF(pUser && pszOpt && pszData);

	int nData = atoi(pszData);
	if (strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetAgeType() == nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessTokenEmoney(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData || !pAction)
		return false;

	int nFlag = pAction->GetInt(ACTIONDATA_DATA);
	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		if(nFlag == 1 && ConfigSet()->IsOpen(6005))
		{
			if(pUser->GetFatigueState() == 1)
				nData /= 2;
			else if(pUser->GetFatigueState() == 2)
				return true;
		}
		if(!pUser->AddAttrib(_USERATTRIB_TOKEN_EMONEY, nData, SYNCHRO_TRUE))
			return false;
		::TokenTraceLog(nData > 0 ? 1 : 0x10, nData > 0 ? ID_NONE : pUser->GetID(), nData > 0 ? pUser->GetID() : ID_NONE, abs(nData));
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetEmoney2() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetEmoney2() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessWood(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->AddAttrib(_USERATTRIB_WOOD, nData, SYNCHRO_TRUE);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().dwWood == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().dwWood < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessStone(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->AddAttrib(_USERATTRIB_STONE, nData, SYNCHRO_TRUE);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().dwStone == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().dwStone < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessCoach(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		if(nData < 0)
			nData = 0;
		if(pUser->QueryDataForAction()->GetInfo().usCoach + nData >= 0xFFFF)
			return false;
		return pUser->AddAttrib(_USERATTRIB_COACH, nData, SYNCHRO_TRUE);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().usCoach == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QueryDataForAction()->GetInfo().usCoach < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessPromptVer(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	int nVer = pUser->QueryDataForAction()->GetInfo().dwPrompt_ver;
	if(strcmp(pszOpt, "==") == 0)
	{
		if(nVer == nData)
			return true;
	}
	else if(strcmp(pszOpt, ">") == 0)
	{
		if(nVer > nData)
			return true;
	}
	else if(strcmp(pszOpt, ">=") == 0)
	{
		if(nVer >= nData)
			return true;
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		if(nVer < nData)
			return true;
	}
	else if(strcmp(pszOpt, "<=") == 0)
	{
		if(nVer <= nData)
			return true;
	}
	else if(strcmp(pszOpt, "=") == 0)
	{
		pUser->QueryDataForAction()->SetPromptVer(nData, true);
		return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessCastleNum(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	int nAmount = CastleMgr()->GetCastleAmount(pUser->GetID());
	if(strcmp(pszOpt, "==") == 0)
	{
		if(nAmount == nData)
			return true;
	}
	else if(strcmp(pszOpt, ">") == 0)
	{
		if(nAmount > nData)
			return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessCastleLev(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	CCastle* pCastle = CastleMgr()->QueryCastleByType(pUser->GetID(), 0);
	if(!pCastle)
		return false;

	int nLev = pCastle->GetInt(CASTLEDATA_Level);
	if(strcmp(pszOpt, "==") == 0)
	{
		if(nLev == nData)
			return true;
	}
	else if(strcmp(pszOpt, ">=") == 0)
	{
		if(nLev >= nData)
			return true;
	}
	else if(strcmp(pszOpt, "<=") == 0)
	{
		if(nLev <= nData)
			return true;
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessNobRankDonate(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->UpdateDonationSort(nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessBatchHatchSize(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
		CHECKF(pPackage);

		int nOldSize = pPackage->GetLimit();
		if(nOldSize >= 40)
			return false;
		int nNewSize = nOldSize + nData;
		if(nNewSize >= 40)
			nNewSize = 40;

		CUserData* pData = pUser->QueryDataForAction();
		if(!pData)
			return false;
		pData->SetExtraHatchSize(pData->GetExtraHatchSize() + nNewSize - nOldSize, false);

		if(nNewSize < pPackage->GetAmount())
			nNewSize = pPackage->GetAmount();

		CMsgName msg;
		IF_OK(msg.CreateHead(NAMEACT_USER_BATCHHATCH_TOTALSIZE, nNewSize))
			pUser->SendMsg(&msg);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
		CHECKF(pPackage);
		return (pPackage->GetLimit() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
		CHECKF(pPackage);
		return (pPackage->GetLimit() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessStorageMoney(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		if(nData >= 0)
		{
			pUser->GainMoneySaved(nData, true);
			return true;
		}
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetMoneySaved() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->GetMoneySaved() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessShadinessMoney(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->AddShadinessMoney(nData, true);
	}
	else if(strcmp(pszOpt, "-=") == 0)
	{
		return pUser->SpendShadinessMoney(nData, true);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetShadinessMoney() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QueryDataForAction()->GetShadinessMoney() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessShadinessEmoney(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "+=") == 0)
	{
		return pUser->AddShadinessEmoney(nData, true);
	}
	else if(strcmp(pszOpt, "-=") == 0)
	{
		return pUser->SpendShadinessEmoney(nData, true);
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->QueryDataForAction()->GetShadinessEmoney() == nData);
	}
	else if(strcmp(pszOpt, "<") == 0)
	{
		return (pUser->QueryDataForAction()->GetShadinessEmoney() < nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessBusiness(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(stricmp(pszOpt, "=") == 0)
	{
		if(stricmp(pszData, "date") == 0)
			return pUser->ApplyBusiness();

		if(nData == 0 || nData == 0xFF)
		{
			pUser->SetBusiness(nData, true);
			return true;
		}
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		if(stricmp(pszData, "date") == 0)
		{
			DWORD dwBusiness = pUser->QueryDataForAction()->GetBusiness();
			if(dwBusiness == 0 || dwBusiness == 0xFF)
				return false;
			return (::TimeGet(TIME_MINUTE) / 10000 >= dwBusiness);
		}

		if(nData == 0 || nData == 0xFF)
			return (pUser->QueryDataForAction()->GetBusiness() == nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessType(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "=") == 0)
	{
		pUser->SetAttrib(_USERATTRIB_USERTYPE, nData, SYNCHRO_TRUE);
		return true;
	}
	else if(strcmp(pszOpt, "==") == 0)
	{
		return (pUser->GetType() == nData);
	}

	return false;
}

bool CGameActionUserAttribProc::ProcessPunishStatus(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)
{
	if(!pUser || !pszOpt || !pszData)
		return false;

	int nData = atoi(pszData);
	if(strcmp(pszOpt, "==") == 0)
	{
		return ((pUser->GetStatusMask() & nData) != 0);
	}

	return false;
}
