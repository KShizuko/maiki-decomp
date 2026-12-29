#include "UserData.h"
#include "I_mydb.h"
#include "UserManager.h"
#include "string.h"
#include "I_MDatabase.h"
extern I_MemDb*	g_pMemDb;
int*	QueryUserOnlineTime	(OBJID idUser);
void	AddUserOnlineTime	(OBJID idUser, int* pSecs);
DWORD	EmoneyChkSum		(OBJID idAccount, DWORD dwEmoney, DWORD dwEmoney2);
char	szUserTable[] = _TBL_USER;

CUserData::CUserData()
{
	memset(&m_Info, 0, sizeof(UserInfoStruct));
	m_pRes	= NULL;
}

CUserData::~CUserData()
{
	if(m_pRes)
		m_pRes->Release();
}

bool CUserData::Create(OBJID idUser)
{
	CHECKF(!m_pRes);

	IRecordset* pRes = g_pMemDb->GetRecordset(idUser, 0);
	if(pRes)
	{
		m_pRes = pRes->CreateNewRecord();
		pRes->Release();

		return LoadInfo();
	}
	return false;
}

DWORD CUserData::CalcEmoneyChkSum()
{
	return EmoneyChkSum(m_Info.idAccount, m_Info.dwEmoney, m_Info.dwEmoney2);
}

bool CUserData::CheckEmoney()
{
	if (m_Info.dwEmoney > 0 || m_Info.dwEmoney2 > 0)
	{
		if (m_Info.dwChk_sum != CalcEmoneyChkSum())
		{
			::MyLogSave("gmlog/emoneychksum", "UserName(%s) UserId(%d) AccountID(%u) emoney(%u) chksum(%u) checksum failed.",
				m_Info.szName, m_Info.id, m_Info.idAccount, m_Info.dwEmoney, m_Info.dwChk_sum);
			return false;
		}
	}
	return true;
}

bool CUserData::LoadInfo(void)
{
	if (!m_pRes) 
		return false;

	if (m_Info.id != ID_NONE)
		return true;

	m_Info.sPk	= m_pRes->GetInt(USERDATA_PK);
	m_Info.dwLast_login	= m_pRes->GetInt(USERDATA_LAST_LOGIN);
	m_Info.dwLookface	= m_pRes->GetInt(USERDATA_LOOKFACE);
	m_Info.dwHair	= m_pRes->GetInt(USERDATA_HAIR);
	SafeCopy(m_Info.setMedal, m_pRes->GetStr(USERDATA_MEDAL), MEDAL_BUFSIZE);
	m_Info.dwMedal_select	= m_pRes->GetInt(USERDATA_MEDAL_SELECT);
	SafeCopy(m_Info.setTitle, m_pRes->GetStr(USERDATA_TITLE), TITLE_BUFSIZE);
	m_Info.dwTitle_select	= m_pRes->GetInt(USERDATA_TITLE_SELECT);
	m_Info.dwMoney	= m_pRes->GetInt(USERDATA_MONEY);
	m_Info.i64Money_saved	= m_pRes->GetInt64(USERDATA_MONEY_SAVED);
	m_Info.idRecordmap	= m_pRes->GetInt(USERDATA_RECORDMAP_ID);
	m_Info.usRecordX	= m_pRes->GetInt(USERDATA_RECORDX);
	m_Info.usRecordY	= m_pRes->GetInt(USERDATA_RECORDY);
	m_Info.id	= m_pRes->GetInt(USERDATA_ID);
	m_Info.idAccount	= m_pRes->GetInt(USERDATA_ACCOUNT_ID);
	m_Info.idSyndicate	= m_pRes->GetInt(USERDATA_SYNDICATE_ID);
	m_Info.nPotential	= m_pRes->GetInt(USERDATA_POTENTIAL);
	m_Info.i64Exp	= m_pRes->GetInt64(USERDATA_EXP);
	m_Info.ucLevel	= m_pRes->GetInt(USERDATA_LEVEL);
	m_Info.dwTaskMask	= m_pRes->GetInt(USERDATA_TASK_MASK);
	m_Info.idHome	= m_pRes->GetInt(USERDATA_HOME_ID);

	SafeCopy(m_Info.szMate, m_pRes->GetStr(USERDATA_MATE), _MAX_NAMESIZE);
	SafeCopy(m_Info.szName, m_pRes->GetStr(USERDATA_NAME), _MAX_NAMESIZE);

	m_Info.usAdditional_point	= m_pRes->GetInt(USERDATA_ADDITIONAL_POINT);
	m_Info.ucAuto_allot	= m_pRes->GetInt(USERDATA_AUTO_ALLOT);
	m_Info.usForce	= m_pRes->GetInt(USERDATA_POWER);
	m_Info.usConstitution	= m_pRes->GetInt(USERDATA_CONSTITUTION);
	m_Info.usHealth	= m_pRes->GetInt(USERDATA_HEALTH);
	m_Info.usLife	= m_pRes->GetInt(USERDATA_LIFE);
	m_Info.usMana	= m_pRes->GetInt(USERDATA_MANA);
	m_Info.dwSoul_value	= m_pRes->GetInt(USERDATA_SOUL_VALUE);
	m_Info.ucSoul_value_lev	= m_pRes->GetInt(USERDATA_SOUL_VALUE_LEV);
	m_Info.ucMetempsychosis	= m_pRes->GetInt(USERDATA_METEMPSYCHOSIS);
	m_Info.ucNobility	= m_pRes->GetInt(USERDATA_NOBILITY);
	m_Info.ucProfession	= m_pRes->GetInt(USERDATA_PROFESSION);
	m_Info.usSoul	= m_pRes->GetInt(USERDATA_SOUL);
	m_Info.usDexterity	= m_pRes->GetInt(USERDATA_DEXTERITY);
	m_Info.usSpeed	= m_pRes->GetInt(USERDATA_SPEED);

	m_Info.nTutorExp	= m_pRes->GetInt(USERDATA_TUTOR_EXP);
	m_Info.ucTutorLevel	= m_pRes->GetInt(USERDATA_TUTOR_LEVEL);
	m_Info.dwMaxlifePercent	= m_pRes->GetInt(USERDATA_MAXLIFE_PERCENT);

	m_Info.ucMercenaryRank	= m_pRes->GetInt(USERDATA_MERCENARY_RANK);
	m_Info.dwMercenaryExp	= m_pRes->GetInt(USERDATA_MERCENARY_EXP);
	m_Info.ucNobilityRank	= m_pRes->GetInt(USERDATA_NOBILITY_RANK);
	m_Info.dwExploit	= m_pRes->GetInt(USERDATA_EXPLOIT);

	m_Info.ucEud_pack_size	= m_pRes->GetInt(USERDATA_EUD_PACK_SIZE);
	m_Info.dwExpBallUsage	= m_pRes->GetInt(USERDATA_EXPBALLUSAGE);
	m_Info.dwExpCrystalUsage	= m_pRes->GetInt(USERDATA_EXPCRYSTALUSAGE);
	m_Info.usDisableFlag	= m_pRes->GetInt(USERDATA_DISABLEFLAG);
	m_Info.dwBrood_times	= m_pRes->GetInt(USERDATA_BROOD_TIMES);
	m_Info.dwEmoney	= m_pRes->GetInt(USERDATA_EMONEY);
	m_Info.dwChk_sum	= m_pRes->GetInt(USERDATA_CHK_SUM);
	SafeCopy(m_Info.szElock, m_pRes->GetStr(USERDATA_ELOCK), _MAX_NAMESIZE);
	m_Info.dwCheat_time	= m_pRes->GetInt(USERDATA_CHEAT_TIME);
	m_Info.dwOnline_time	= m_pRes->GetInt(USERDATA_ONLINE_TIME);
	m_Info.dwAuto_exercise	= m_pRes->GetInt(USERDATA_AUTO_EXERCISE);
	m_Info.dwHung_last_logout	= m_pRes->GetInt(USERDATA_HUNG_LAST_LOGOUT);
	m_Info.usBig_prize_fails	= m_pRes->GetInt(USERDATA_BIG_PRIZE_FAILS);
	m_Info.usSmall_prize_fails	= m_pRes->GetInt(USERDATA_SMALL_PRIZE_FAILS);
	m_Info.dwGod_status	= m_pRes->GetInt(USERDATA_GOD_STATUS);
	m_Info.dwBonus_points	= m_pRes->GetInt(USERDATA_BONUS_POINTS);
	m_Info.dwFlower	= m_pRes->GetInt(USERDATA_FLOWER);
	m_Info.i64Income	= m_pRes->GetInt64(USERDATA_INCOME);
	m_Info.i64Illu_ButterFly	= m_pRes->GetInt64(USERDATA_ILLU_BUTTERFLY);
	m_Info.i64Illu_Fish	= m_pRes->GetInt64(USERDATA_ILLU_FISH);
	m_Info.i64Illu_Shell	= m_pRes->GetInt64(USERDATA_ILLU_SHELL);
	m_Info.i64Illu_Herbal	= m_pRes->GetInt64(USERDATA_ILLU_HERBAL);
	m_Info.i64Illu_Ore	= m_pRes->GetInt64(USERDATA_ILLU_ORE);
	m_Info.dwFlower_w	= m_pRes->GetInt(USERDATA_FLOWER_W);
	m_Info.dwPassword_id	= m_pRes->GetInt(USERDATA_PASSWORD_ID);
	m_Info.dwQuiz_point	= m_pRes->GetInt(USERDATA_QUIZ_POINT);
	m_Info.ucProtect_state	= m_pRes->GetInt(USERDATA_PROTECT_STATE);
	m_Info.i64Donation	= m_pRes->GetInt64(USERDATA_DONATION);
	m_Info.ucPkMode	= 1;
	m_Info.dwLast_logout	= m_pRes->GetInt(USERDATA_LAST_LOGOUT);
	m_Info.dwAccu_online_time	= m_pRes->GetInt(USERDATA_ACCU_ONLINE_TIME);
	m_Info.dwAccu_offline_time	= m_pRes->GetInt(USERDATA_ACCU_OFFLINE_TIME);
	m_Info.dwWood	= m_pRes->GetInt(USERDATA_WOOD);
	m_Info.dwStone	= m_pRes->GetInt(USERDATA_STONE);
	m_Info.dwTodo_list_mask1	= m_pRes->GetInt(USERDATA_TODO_LIST_MASK1);
	m_Info.dwTodo_list1	= m_pRes->GetInt(USERDATA_TODO_LIST1);
	m_Info.dwTodo_list_hex1	= m_pRes->GetInt(USERDATA_TODO_LIST_HEX1);
	m_Info.usCoach	= m_pRes->GetInt(USERDATA_COACH);
	m_Info.usCoach_time	= m_pRes->GetInt(USERDATA_COACH_TIME);
	m_Info.usCoach_deed	= m_pRes->GetInt(USERDATA_COACH_DEED);
	m_Info.usCoach_date	= m_pRes->GetInt(USERDATA_COACH_DATE);
	m_Info.dwPrompt_ver	= m_pRes->GetInt(USERDATA_PROMPT_VER);
	m_Info.ucExtra_hatch_size	= m_pRes->GetInt(USERDATA_EXTRA_HATCH_SIZE);
	m_Info.dwReg_time	= m_pRes->GetInt(USERDATA_REG_TIME);
	m_Info.i64Shadiness_money	= m_pRes->GetInt64(USERDATA_SHADINESS_MONEY);
	m_Info.dwShadiness_emoney	= m_pRes->GetInt(USERDATA_SHADINESS_EMONEY);
	m_Info.dwBusiness	= m_pRes->GetInt(USERDATA_BUSINESS);
	m_Info.dwEmoney2	= m_pRes->GetInt(USERDATA_EMONEY2);
	m_Info.ucType	= m_pRes->GetInt(USERDATA_TYPE);

	if (!CheckEmoney())
		return false;
	m_tLoadTime	= time(NULL);

	return true;
}

bool CUserData::SaveInfo(void)
{
	if (!m_pRes)
		return false;

	m_pRes->UpdateRecord();

	return true;
}

char* CUserData::GetMate()
{
	return m_Info.szMate;
}

void CUserData::SetMate(LPCTSTR szMate, BOOL bUpdate)
{
	SafeCopy(m_Info.szMate, szMate, _MAX_NAMESIZE);
	if (m_pRes)
	{
		m_pRes->SetString("mate", szMate, _MAX_NAMESIZE);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetLife(int nLife, BOOL bUpdate)
{
	m_Info.usLife	= nLife;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LIFE, nLife);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMana(int nPower, BOOL bUpdate)
{
	m_Info.usMana	= nPower;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_MANA, nPower);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetSoulValue(DWORD dwSoulValue, BOOL bUpdate)
{
	m_Info.dwSoul_value	= dwSoulValue;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_SOUL_VALUE, dwSoulValue);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetSoulValueLev(int nLev, BOOL bUpdate)
{
	m_Info.ucSoul_value_lev	= nLev;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_SOUL_VALUE_LEV, nLev);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMoney(int nMoney, BOOL bUpdate)
{
	m_Info.dwMoney	= nMoney;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_MONEY, nMoney);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMoneySaved(I64 i64Money, BOOL bUpdate)
{
	m_Info.i64Money_saved	= i64Money;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_MONEY_SAVED, i64Money);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetExp(__int64 i64Exp, BOOL bUpdate)
{
	m_Info.i64Exp	= i64Exp;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_EXP, i64Exp);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetPk(int nPk, BOOL bUpdate)
{
	m_Info.sPk	= nPk;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_PK, nPk);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetRecordPos(OBJID idMap, DWORD dwX, DWORD dwY, BOOL bUpdate)
{
	m_Info.idRecordmap	= idMap;
	m_Info.usRecordX	= dwX;
	m_Info.usRecordY	= dwY;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_RECORDMAP_ID, idMap);
		m_pRes->SetInt(USERDATA_RECORDX, dwX);
		m_pRes->SetInt(USERDATA_RECORDY, dwY);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetLastLogin()
{
	time_t	tNow	= time(NULL);
	OBJID	idUser	= m_Info.id;
	int		nSecs	= tNow - m_tLoadTime;
	int*	pSecs	= QueryUserOnlineTime(idUser);
	if (pSecs)
	{
		*pSecs	+= nSecs;
		nSecs	= *pSecs;
	}
	else
		AddUserOnlineTime(idUser, &nSecs);
	m_Info.dwLast_login	= (::TimeGet(TIME_MINUTE) / 100) * 100 + (nSecs + 1800) / 3600;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LAST_LOGIN, m_Info.dwLast_login);
	}
}

#ifdef _DEBUG
void CUserData::SetName(const char* pszName)
{
	if (!pszName || strlen(pszName) >= _MAX_NAMESIZE)
		return;

	strcpy(m_Info.szName, pszName);
	if (m_pRes)
	{
		m_pRes->SetString("name", m_Info.szName, _MAX_NAMESIZE);
	}
}
#endif

int CUserData::GetLev()
{
	return m_Info.ucLevel;
}

int CUserData::GetAddPoint()
{
	return m_Info.usAdditional_point;
}

void CUserData::SetPotential(int nData, bool bUpdate)
{
	m_Info.nPotential	= nData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_POTENTIAL, nData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMedalSelect(int nData, BOOL bUpdate)
{
	m_Info.dwMedal_select	= nData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_MEDAL_SELECT, nData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetTitleSelect(int nData, BOOL bUpdate)
{
	m_Info.dwTitle_select	= nData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TITLE_SELECT, nData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

int CUserData::GetAutoAllot()
{
	return m_Info.ucAuto_allot;
}

void CUserData::SetLev(int nLev, BOOL bUpdate)
{
	m_Info.ucLevel	= nLev;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LEVEL, nLev);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetForce(int nForce, BOOL bUpdate)
{
	m_Info.usForce	= nForce;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_POWER, nForce);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetAddPoint(int nAddPoint, BOOL bUpdate)
{
	m_Info.usAdditional_point	= nAddPoint;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_ADDITIONAL_POINT, nAddPoint);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetDexterity(DWORD dwDex, BOOL bUpdate)
{
	m_Info.usDexterity	= dwDex;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_DEXTERITY, dwDex);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetSpeed(DWORD dwSpeed, BOOL bUpdate)
{
	m_Info.usSpeed	= dwSpeed;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_SPEED, dwSpeed);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetHealth(DWORD dwHealth, BOOL bUpdate)
{
	m_Info.usHealth	= dwHealth;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_HEALTH, dwHealth);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetSoul(DWORD dwSoul, BOOL bUpdate)
{
	m_Info.usSoul	= dwSoul;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_SOUL, dwSoul);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetLookFace(DWORD dwLookFace, BOOL bUpdate)
{
	m_Info.dwLookface	= dwLookFace;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LOOKFACE, dwLookFace);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetHair(DWORD dwHair, BOOL bUpdate)
{
	m_Info.dwHair	= dwHair;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_HAIR, dwHair);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetProfession(DWORD dwProfession, BOOL bUpdate)
{
	m_Info.ucProfession	= dwProfession;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_PROFESSION, dwProfession);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetTaskMask (DWORD dwTask)
{
	m_Info.dwTaskMask	= dwTask;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TASK_MASK, dwTask);
		m_pRes->UpdateRecord();
	}
}

void CUserData::SetNobilityRank(DWORD dwNobilityRank, BOOL bUpdate)
{
	m_Info.ucNobilityRank	= dwNobilityRank;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_NOBILITY_RANK, dwNobilityRank);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetConstitution(int nConstitution, BOOL bUpdate)
{
	m_Info.usConstitution	= nConstitution;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_CONSTITUTION, nConstitution);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetLength(int nLength, BOOL bUpdate)
{
	m_Info.cLength	= nLength;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LENGTH, nLength);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetFat(int nFat, BOOL bUpdate)
{
	m_Info.cFat	= nFat;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_FAT, nFat);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetTutorExp(int nExp, BOOL bUpdate)
{
	m_Info.nTutorExp	= nExp;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TUTOR_EXP, nExp);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetTutorLevel(UCHAR ucLevel, BOOL bUpdate)
{
	m_Info.ucTutorLevel	= ucLevel;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TUTOR_LEVEL, ucLevel);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMaxLifePercent(DWORD dwPercent, BOOL bUpdate)
{
	if (dwPercent > 1000)
		dwPercent = 1000;
	else if (dwPercent < 125)
		dwPercent = 125;
	m_Info.dwMaxlifePercent = dwPercent;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_MAXLIFE_PERCENT, dwPercent);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMercenaryRank(UCHAR ucRank, BOOL bUpdate)
{
	m_Info.ucMercenaryRank	= ucRank;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_MERCENARY_RANK, ucRank);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetMercenaryExp(DWORD dwExp, BOOL bUpdate)
{
	m_Info.dwMercenaryExp	= dwExp;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_MERCENARY_EXP, dwExp);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetExploit(DWORD dwExploit, BOOL bUpdate)
{
	m_Info.dwExploit	= dwExploit;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_EXPLOIT, dwExploit);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetEudPackSize(UCHAR ucSize, BOOL bUpdate)
{
	m_Info.ucEud_pack_size	= ucSize;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_EUD_PACK_SIZE, ucSize);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetExpBallUsage(int nData, int nTimes, BOOL bUpdate)
{
	CHECK(nTimes >= 0 && nTimes <= 9);
	m_Info.dwExpBallUsage	= nData * 10 + nTimes;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_EXPBALLUSAGE, m_Info.dwExpBallUsage);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetExpCrystalUsage(int nData, int nTimes, BOOL bUpdate)
{
	CHECK(nTimes >= 0 && nTimes <= 9);
	m_Info.dwExpCrystalUsage	= nData * 10 + nTimes;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_EXPCRYSTALUSAGE, m_Info.dwExpCrystalUsage);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetCheatTime(DWORD dwTime, BOOL bUpdate)
{
	m_Info.dwCheat_time	= dwTime;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_CHEAT_TIME, dwTime);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetBroodTimes(DWORD dwTimes, BOOL bUpdate)
{
	m_Info.dwBrood_times	= dwTimes;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_BROOD_TIMES, dwTimes);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
DWORD CUserData::GetLastLogin()
{
	return m_Info.dwLast_login;
}

void CUserData::SetDisableFlag(USHORT usFlag, bool bUpdate)
{
	m_Info.usDisableFlag	= usFlag;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_DISABLEFLAG, usFlag);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetEmoney(DWORD dwEmoney)
{
	m_Info.dwEmoney	= dwEmoney;
	m_Info.dwChk_sum	= CalcEmoneyChkSum();
	if (m_pRes)
	{
		m_pRes->SetUInt("emoney", m_Info.dwEmoney);
		m_pRes->SetUInt("chk_sum", m_Info.dwChk_sum);
		m_pRes->UpdateRecord();
	}
}

void CUserData::SetEmoney2(DWORD dwEmoney2)
{
	m_Info.dwEmoney2	= dwEmoney2;
	m_Info.dwChk_sum	= CalcEmoneyChkSum();
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_EMONEY2, m_Info.dwEmoney2);
		m_pRes->SetInt(USERDATA_CHK_SUM, m_Info.dwChk_sum);
		m_pRes->UpdateRecord();
	}
}

bool CUserData::SetElock(LPCTSTR szElock)
{
	if (!szElock)
		strcpy(m_Info.szElock, "");
	else if (strlen(szElock) >= _MAX_NAMESIZE)
		return false;
	else
		strcpy(m_Info.szElock, szElock);
	if (m_pRes)
	{
		m_pRes->SetString("elock", m_Info.szElock, _MAX_NAMESIZE);
		m_pRes->UpdateRecord();
	}
	return true;
}

bool CUserData::SetGodStatus(DWORD dwStatus, BOOL bUpdate)
{
	m_Info.dwGod_status	= dwStatus;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_GOD_STATUS, dwStatus);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
	return true; }
void CUserData::SetOnlineTime(DWORD dwTime, BOOL bUpdate)
{
	m_Info.dwOnline_time	= dwTime;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_ONLINE_TIME, dwTime);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetAutoExercise(DWORD dwData, BOOL bUpdate)
{
	m_Info.dwAuto_exercise	= dwData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_AUTO_EXERCISE, dwData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetHungLastLogout(DWORD dwTime, BOOL bUpdate)
{
	m_Info.dwHung_last_logout	= dwTime;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_HUNG_LAST_LOGOUT, dwTime);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetBigPrizeFails(int nFails, BOOL bUpdate)
{
	m_Info.usBig_prize_fails	= nFails;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_BIG_PRIZE_FAILS, nFails);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetSmallPrizeFails(int nFails, BOOL bUpdate)
{
	m_Info.usSmall_prize_fails	= nFails;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_SMALL_PRIZE_FAILS, nFails);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetBonusPoints(DWORD dwPoints, BOOL bUpdate)
{
	m_Info.dwBonus_points	= dwPoints;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_BONUS_POINTS, dwPoints);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetFlower(DWORD dwFlower, BOOL bUpdate)
{
	m_Info.dwFlower	= dwFlower;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_FLOWER, dwFlower);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetFlowerW(DWORD dwFlower, BOOL bUpdate)
{
	m_Info.dwFlower_w	= dwFlower;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_FLOWER_W, dwFlower);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetIncome(I64 i64Income, BOOL bUpdate)
{
	m_Info.i64Income	= i64Income;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_INCOME, i64Income);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetIlluButterFly(I64 i64Data, BOOL bUpdate)
{
	m_Info.i64Illu_ButterFly	= i64Data;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_ILLU_BUTTERFLY, i64Data);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetIlluFish(I64 i64Data, BOOL bUpdate)
{
	m_Info.i64Illu_Fish	= i64Data;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_ILLU_FISH, i64Data);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetIlluShell(I64 i64Data, BOOL bUpdate)
{
	m_Info.i64Illu_Shell	= i64Data;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_ILLU_SHELL, i64Data);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetIlluHerbal(I64 i64Data, BOOL bUpdate)
{
	m_Info.i64Illu_Herbal	= i64Data;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_ILLU_HERBAL, i64Data);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetIlluOre(I64 i64Data, BOOL bUpdate)
{
	m_Info.i64Illu_Ore	= i64Data;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_ILLU_ORE, i64Data);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetPasswordId(DWORD dwId, bool bUpdate)
{
	m_Info.dwPassword_id	= dwId;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_PASSWORD_ID, dwId);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetQuizPoint(DWORD dwPoint, bool bUpdate)
{
	m_Info.dwQuiz_point	= dwPoint;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_QUIZ_POINT, dwPoint);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

void CUserData::SetProtectState(int nState, bool bUpdate)
{
	m_Info.ucProtect_state	= nState;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_PROTECT_STATE, nState);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetDonation(I64 i64Donation, bool bUpdate)
{
	m_Info.i64Donation	= i64Donation;
	if (m_pRes)
	{
		m_pRes->SetInt64(USERDATA_DONATION, i64Donation);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetLastLogout(DWORD dwTime, bool bUpdate)
{
	m_Info.dwLast_logout	= dwTime;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LAST_LOGOUT, dwTime);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetAccuOnlineTime(DWORD dwTime, bool bUpdate)
{
	m_Info.dwAccu_online_time	= dwTime;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_ACCU_ONLINE_TIME, dwTime);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetAccuOfflineTime(DWORD dwTime, bool bUpdate)
{
	m_Info.dwAccu_offline_time	= dwTime;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_ACCU_OFFLINE_TIME, dwTime);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetWood(DWORD dwWood, bool bUpdate)
{
	m_Info.dwWood	= dwWood;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_WOOD, dwWood);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetStone(DWORD dwStone, bool bUpdate)
{
	m_Info.dwStone	= dwStone;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_STONE, dwStone);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetTodoListMask1(DWORD dwData, bool bUpdate)
{
	m_Info.dwTodo_list_mask1	= dwData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TODO_LIST_MASK1, dwData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetTodoList1(DWORD dwData, bool bUpdate)
{
	m_Info.dwTodo_list1	= dwData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TODO_LIST1, dwData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetTodoListHex1(DWORD dwData, bool bUpdate)
{
	m_Info.dwTodo_list_hex1	= dwData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_TODO_LIST_HEX1, dwData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetCoach(USHORT usData, bool bUpdate)
{
	m_Info.usCoach	= usData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_COACH, usData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetCoachTime(USHORT usData, bool bUpdate)
{
	m_Info.usCoach_time	= usData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_COACH_TIME, usData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetCoachDeed(USHORT usData, bool bUpdate)
{
	m_Info.usCoach_deed	= usData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_COACH_DEED, usData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetCoachDate(USHORT usData, bool bUpdate)
{
	m_Info.usCoach_date	= usData;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_COACH_DATE, usData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
void CUserData::SetPromptVer(DWORD dwVer, bool bUpdate)
{
	m_Info.dwPrompt_ver	= dwVer;
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_PROMPT_VER, dwVer);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}
int CUserData::GetFriendShare()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt(USERDATA_FRIEND_SHARE);
}

void CUserData::SetFriendShare(int nData, bool bUpdate)
{
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_FRIEND_SHARE, nData);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

int CUserData::GetLoginTime()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt(USERDATA_LOGIN_TIME);
}

int CUserData::GetLoginIp()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt(USERDATA_LOGIN_IP);
}

void CUserData::SetLoginInfo(int nTime, int nIp, bool bUpdate)
{
	if (m_pRes)
	{
		m_pRes->SetInt(USERDATA_LOGIN_TIME, nTime);
		m_pRes->SetInt(USERDATA_LOGIN_IP, nIp);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

UCHAR CUserData::GetExtraHatchSize()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt(USERDATA_EXTRA_HATCH_SIZE);
}

void CUserData::SetExtraHatchSize(UCHAR ucSize, bool bUpdate)
{
	if (m_pRes)
	{
		m_Info.ucExtra_hatch_size	= ucSize;
		m_pRes->SetInt(USERDATA_EXTRA_HATCH_SIZE, ucSize);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

I64 CUserData::GetShadinessMoney()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt64(USERDATA_SHADINESS_MONEY);
}

void CUserData::SetShadinessMoney(I64 i64Money, bool bUpdate)
{
	if (m_pRes)
	{
		m_Info.i64Shadiness_money	= i64Money;
		m_pRes->SetInt64(USERDATA_SHADINESS_MONEY, i64Money);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

DWORD CUserData::GetShadinessEmoney()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt(USERDATA_SHADINESS_EMONEY);
}

void CUserData::SetShadinessEmoney(DWORD dwEmoney, bool bUpdate)
{
	if (m_pRes)
	{
		m_Info.dwShadiness_emoney	= dwEmoney;
		m_pRes->SetInt(USERDATA_SHADINESS_EMONEY, dwEmoney);
		if (bUpdate)
			m_pRes->UpdateRecord();
	}
}

DWORD CUserData::GetBusiness()
{
	CHECKF(m_pRes);
	return m_pRes->GetInt(USERDATA_BUSINESS);
}
void CUserData::SetBusiness(DWORD dwBusiness, bool bUpdate)
{
	CHECK(m_pRes);
	m_Info.dwBusiness	= dwBusiness;
	m_pRes->SetInt(USERDATA_BUSINESS, dwBusiness);
	if (bUpdate)
		m_pRes->UpdateRecord();
}

void CUserData::SetType(UCHAR ucType, bool bUpdate)
{
	CHECK(m_pRes);
	m_Info.ucType	= ucType;
	m_pRes->SetInt(USERDATA_TYPE, ucType);
	if (bUpdate)
		m_pRes->UpdateRecord();
}
