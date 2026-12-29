#include "AllMsg.h"
#include "GameLogicFunc.h"
#include "User.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "LevExp.h"
#include "GameConfig.h"
#include "GameMap.h"
#include "Enemy.h"
#include "Syndicate.h"
#include "FamilyAttr.h"
#include "Family.h"

bool IsLevGapEnough(int nLev, int nOtherLev)
{
	int nGap = nLev - nOtherLev;
	if (nLev < 50)
		return false;
	if (nLev < 90)
		return nGap >= 30;
	if (nLev < 100)
		return nGap >= 20;
	return nGap >= 10;
}

int GetBetrayalLevel(DWORD dwFlag)
{
	if (dwFlag == 0)
		return 0;
	int nLevel = ::MonthDayDiff(::DateStamp(0) % 10000, dwFlag) + 1;
	if (nLevel > 4)
		nLevel = 4;
	return nLevel;
}

__int64 ExpPointToExp(int nExpPoint, int nUserLev)
{
	CHECKF(nExpPoint >= 0);
	CHECKF(nUserLev >= 0 && nUserLev < 255);

	__int64 i64Exp = 0;
	CLevExpData* pData = LevExpSet()->QueryLevExp(0, nUserLev);
	IF_OK(pData)
		i64Exp = ::MulDivInt64(pData->GetInt64(LEVEXPDATA_USRUPLEVEXP), nExpPoint, pData->GetInt(LEVEXPDATA_UPLEVTIME) * 10);
	return i64Exp;
}

int ExpToUpLevTime(__int64 i64Exp, int nUserLev)
{
	CHECKF(i64Exp >= 0);
	CHECKF(nUserLev >= 0 && nUserLev < 255);

	int nTime = 0;
	CLevExpData* pData = LevExpSet()->QueryLevExp(0, nUserLev);
	IF_OK(pData)
		nTime = ::MulDivInt64(pData->GetInt(LEVEXPDATA_UPLEVTIME), i64Exp, pData->GetInt64(LEVEXPDATA_USRUPLEVEXP));
	return nTime;
}

float ExpToUpLevTimeF(__int64 i64Exp, int nUserLev)
{
	CHECKF(i64Exp >= 0);
	CHECKF(nUserLev >= 0 && nUserLev < 255);

	float fTime = 0;
	CLevExpData* pData = LevExpSet()->QueryLevExp(0, nUserLev);
	IF_OK(pData)
		return (float)((double)pData->GetInt(LEVEXPDATA_UPLEVTIME) * (double)i64Exp / (double)pData->GetInt64(LEVEXPDATA_USRUPLEVEXP));
	return fTime;
}

static bool CheckActionCode(DWORD idUser, int nCode, int nCheck)
{
	if (idUser % 12 == nCode % 12)
		return idUser == nCheck;
	return nCheck == 0;
}

void CheckActionCheat(CUser* pUser, int nCode, int nCheck)
{
	CHECK(pUser);

	OBJID idUser = pUser->GetID();
	if (pUser->IsGM())
		return;
	if (!::CheckActionCode(idUser, nCode, nCheck))
	{
		pUser->SetMk774Flag(0x10);
		pUser->QueryDataForAction()->SetCheatTime(::TimeGet(TIME_DAY, 0) - 1, true);
	}
}

int GetEffectByStatus(int nStatus)
{
	switch(nStatus)
	{
	case 4:	return 1;
	case 1:	return 2;
	case 60:	return 3;
	case 9:	return 4;
	case 2:	return 5;
	case 18:	return 8;
	case 3:	return 9;
	case 14:	return 10;
	case 27:	return 11;
	case 153:	return 12;
	case 17:	return 13;
	case 24: case 25: case 26:	return 14;
	case 133:	return 15;
	case 134:	return 16;
	case 12:	return 17;
	case 16:	return 18;
	case 15:	return 19;
	case 10:	return 20;
	case 13: case 19: case 109:	return 21;
	case 136:	return 22;
	case 38: case 39:	return 23;
	case 150:	return 24;
	case 167:	return 25;
	case 168:	return 26;
	case 169:	return 27;
	case 170:	return 28;
	case 171:	return 29;
	case 172:	return 30;
	case 173:	return 31;
	case 129:	return 32;
	case 154:	return 33;
	case 30:	return 34;
	case 40:	return 35;
	case 41:	return 36;
	case 43:	return 37;
	case 45:	return 38;
	case 46:	return 39;
	case 47:	return 40;
	case 48:	return 41;
	case 49:	return 42;
	case 50:	return 43;
	case 51:	return 44;
	case 52:	return 45;
	case 100:	return 46;
	case 101:	return 47;
	case 102:	return 48;
	case 103:	return 49;
	case 104:	return 50;
	case 105:	return 51;
	case 106: case 110:	return 52;
	case 107:	return 53;
	case 108:	return 54;
	case 159:	return 55;
	case 163:	return 56;
	case 174:	return 57;
	case 120:	return 58;
	case 155:	return 59;
	case 156:	return 60;
	case 158:	return 61;
	case 161:	return 62;
	case 164:	return 63;
	case 165:	return 64;
	case 175:	return 65;
	case 180:	return 66;
	case 181:	return 67;
	case 182:	return 68;
	case 183:	return 69;
	case 184:	return 70;
	default:
		if (nStatus >= 240 && nStatus <= 249)
			return nStatus - 122;
		break;
	}
	return 0;
}

DWORD* GetStatusEffect(int nStatus, DWORD* setEffect)
{
	CHECKF(setEffect);

	setEffect[0] = setEffect[1] = setEffect[2] = setEffect[3] = 0;
	int nEffect = ::GetEffectByStatus(nStatus);
	CHECKF(nEffect >= 0 && nEffect <= 128);
	if (nEffect == 0)
		return NULL;

	setEffect[(nEffect-1) / 32] |= 1 << ((nEffect-1) % 32);
	return setEffect;
}

void TokenTraceLog(int nType, OBJID idSource, OBJID idTarget, int nNumber)
{
	DWORD dwTime = ::TimeGet(TIME_MINUTE, 0);
	DWORD dwChkSum = (3 * nType + idSource + idTarget + 2 * nNumber) ^ dwTime;
	DWORD dwSourceEmoney = 0, dwTargetEmoney = 0;
	CUser* pSource = UserManager()->GetUser(idSource);
	if (pSource)
		dwSourceEmoney = pSource->GetEmoney2();
	CUser* pTarget = UserManager()->GetUser(idTarget);
	if (pTarget)
		dwTargetEmoney = pTarget->GetEmoney2();

	char szSQL[1024];
	sprintf(szSQL, "INSERT INTO %s SET type=%u, id_source=%u, id_target=%u, number=%d,time_stamp=%u,chk_sum=%u,source_emoney=%u,target_emoney=%u",
				"cq_token", nType, idSource, idTarget, nNumber, dwTime, dwChkSum, dwSourceEmoney, dwTargetEmoney);
	Database()->ExecuteSQL(szSQL, true);
}

int GetCard2Emoney()
{
	return 270;
}

int GetCardEmoney()
{
	return 1380;
}

int GetHatchSecs(CUser* pUser, int nPackType)
{
	CHECKF(pUser);

	int nSecs = 43200;
	if (nPackType == ITEMPOSITION_EUDEMON_BROODER_VIP)
		nSecs = 10800;
	else if (nPackType == ITEMPOSITION_EUDEMON_BROODER_BATCH)
	{
		CConfigData* pData = ConfigSet()->QueryConfig(3100 + pUser->GetVipLevel());
		if (pData)
			nSecs = pData->GetInt(CONFIGDATA_DATA1);
	}
	return nSecs;
}

int GetSortGrade(int nStarLev, int nRank)
{
	if (nRank >= 1 && nRank <= 3)
		return 10;
	if (nRank >= 4 && nRank <= 20)
		return 9;
	if (nRank >= 21 && nRank <= 50)
		return 8;

	if (nStarLev >= 50)
		return 7;
	if (nStarLev >= 40)
		return 6;
	if (nStarLev >= 30)
		return 5;
	if (nStarLev >= 20)
		return 4;
	if (nStarLev >= 15)
		return 3;
	if (nStarLev >= 10)
		return 2;
	if (nStarLev >= 5)
		return 1;
	return 0;
}

int GetRelation(CUser* pUser, CUser* pTarget)
{
	CHECKF(pUser && pTarget);

	if (pUser->GetID() == pTarget->GetID())
		return -1;
	if (pUser->IsMate(pTarget))
		return 1;
	if (pUser->GetFriend(pTarget->GetID()))
		return 2;
	CEnemy* pEnemy = pUser->QueryEnemy();
	if (pEnemy && pEnemy->IsEnemy(pTarget->GetID()))
		return 3;
	if (pUser->GetStudent(pTarget->GetID()) || pTarget->GetStudent(pTarget->GetID()))
		return 4;
	if (pUser->IsBizPartner(pTarget->GetID()))
		return 5;
	CFamily* pFamily = NULL;
	if (pUser->QueryFamilyAttr() && (pFamily = pUser->QueryFamilyAttr()->QueryFamily()) != NULL && pFamily->IsMember(pTarget->GetID()))
		return 6;
	CSyndicate* pSyn = pUser->GetSyndicate();
	if (pSyn && pSyn->IsMember(pTarget->GetID()))
		return 7;
	return 0;
}

bool IsVipEnough(CUser* pUser, int nLev)
{
	CGameMap* pMap = pUser->GetMap();
	if (pMap && (pMap->GetType() & 0x00100000) != 0)
		return false;
	return (int)pUser->GetVipLevel() >= nLev;
}
