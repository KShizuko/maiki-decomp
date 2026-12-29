#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#include "UserData.h"
#include "I_MDatabase.h"
#include "G_Common.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

int*	QueryUserOnlineTime	(OBJID idUser);
void	AddUserOnlineTime	(OBJID idUser, int* pSecs);

#ifdef	NDEBUG
static_assert(USERDATA_NAME == 0 && USERDATA_LIFE == 19 && USERDATA_LAST_LOGIN == 34 && USERDATA_FRIEND_SHARE == 57 && USERDATA_LOGIN_IP == 59
		&& USERDATA_EXPBALLUSAGE == 65 && USERDATA_SOUL_VALUE_LEV == 99 && USERDATA_BUSINESS == 100 && USERDATA_TYPE == 102, "");
#endif

struct CUserFakeRecord : public IRecord
{
	CUserFakeRecord()		{ for(int i = 0; i < 103; i++) { m_n[i] = 1000 + i; m_i64[i] = 0; } m_nUpdate = m_nRelease = 0; m_szName[0] = 0; strcpy(m_szStr, "SYN"); }
	virtual void	Release()								{ m_nRelease++; }
	virtual bool	UpdateRecord(bool bFlag)				{ m_nUpdate++; return true; }
	virtual void	SetUInt(LPCTSTR szField, UINT nData)	{ if(!strcmp(szField, "emoney")) m_n[USERDATA_EMONEY] = nData; else if(!strcmp(szField, "chk_sum")) m_n[USERDATA_CHK_SUM] = nData; }
	virtual void	SetString(LPCTSTR szField, LPCTSTR szData, int nSize)	{ strncpy(m_szName, szData, sizeof(m_szName) - 1); strcpy(m_szField, szField); }
	virtual int		GetInt(int nIdx)						{ return m_n[nIdx]; }
	virtual LPCTSTR	GetStr(int nIdx)						{ return m_szStr; }
	virtual void	SetInt(int nIdx, int nData)				{ m_n[nIdx] = nData; }
	virtual __int64	GetInt64(int nIdx)						{ return m_i64[nIdx]; }
	virtual void	SetInt64(int nIdx, __int64 nData)		{ m_i64[nIdx] = nData; }
	int		m_n[103];
	__int64	m_i64[103];
	char	m_szName[32], m_szField[32], m_szStr[16];
	int		m_nUpdate, m_nRelease;
};

struct CUserDataTest : public CUserData
{
	void	SetRes(IRecord* pRes)		{ m_pRes = pRes; }
	bool	Load()						{ return LoadInfo(); }
	time_t	LoadTime()					{ return m_tLoadTime; }
};

TEST_CLASS(MapGroupGroup3UserDataTests)
{
public:
	TEST_METHOD(LoadInfoReadsByColumnIndex)
	{
		CUserFakeRecord rec;
		rec.m_n[USERDATA_EMONEY] = 0;	rec.m_n[USERDATA_EMONEY2] = 0;
		rec.m_i64[USERDATA_EXP] = 0x123456789LL;	rec.m_i64[USERDATA_SHADINESS_MONEY] = 0x200000001LL;
		CUserDataTest data;
		data.SetRes(&rec);
		time_t tBefore = time(NULL);
		Assert::IsTrue(data.Load());
		UserInfoStruct& info = data.GetInfo();
		Assert::AreEqual((OBJID)(1000 + USERDATA_ID), info.id);
		Assert::AreEqual((int)(USHORT)(1000 + USERDATA_LIFE), (int)info.usLife);
		Assert::AreEqual((int)(UCHAR)(1000 + USERDATA_LEVEL), (int)info.ucLevel);
		Assert::AreEqual((DWORD)(1000 + USERDATA_LAST_LOGIN), info.dwLast_login);
		Assert::AreEqual((DWORD)(1000 + USERDATA_BUSINESS), info.dwBusiness);
		Assert::AreEqual((int)(UCHAR)(1000 + USERDATA_TYPE), (int)info.ucType);
		Assert::IsTrue(info.i64Exp == 0x123456789LL);
		Assert::IsTrue(info.i64Shadiness_money == 0x200000001LL);
		Assert::AreEqual(std::string("SYN"), std::string(info.szName));
		Assert::AreEqual(1, (int)info.ucPkMode);
		Assert::IsTrue(data.LoadTime() >= tBefore);
		rec.m_n[USERDATA_LIFE] = 1;
		Assert::IsTrue(data.Load());
		Assert::AreEqual((int)(USHORT)(1000 + USERDATA_LIFE), (int)info.usLife);
		data.SetRes(NULL);
	}

	TEST_METHOD(EmoneyChecksumGatesTheLoad)
	{
		CUserFakeRecord rec;
		rec.m_n[USERDATA_ACCOUNT_ID] = 70;	rec.m_n[USERDATA_EMONEY] = 300;	rec.m_n[USERDATA_EMONEY2] = 0;
		rec.m_n[USERDATA_CHK_SUM] = (int)EmoneyChkSum(70, 300, 0);
		CUserDataTest data;
		data.SetRes(&rec);
		Assert::IsTrue(data.Load());
		data.SetEmoney(450);
		Assert::AreEqual(450, rec.m_n[USERDATA_EMONEY]);
		Assert::AreEqual((int)EmoneyChkSum(70, 450, 0), rec.m_n[USERDATA_CHK_SUM]);
		Assert::AreEqual(1, rec.m_nUpdate);
		data.SetEmoney2(25);
		Assert::AreEqual(25, rec.m_n[USERDATA_EMONEY2]);
		Assert::AreEqual((int)EmoneyChkSum(70, 450, 25), rec.m_n[USERDATA_CHK_SUM]);
		Assert::AreEqual(2, rec.m_nUpdate);
		data.SetRes(NULL);
	}

	TEST_METHOD(SettersWriteTheirColumns)
	{
		CUserFakeRecord rec;
		rec.m_n[USERDATA_EMONEY] = 0;	rec.m_n[USERDATA_EMONEY2] = 0;
		CUserDataTest data;
		data.SetRes(&rec);
		Assert::IsTrue(data.Load());
		data.SetLife(321, false);
		Assert::AreEqual(321, rec.m_n[USERDATA_LIFE]);		Assert::AreEqual(0, rec.m_nUpdate);
		data.SetLev(70);
		Assert::AreEqual(70, rec.m_n[USERDATA_LEVEL]);		Assert::AreEqual(1, rec.m_nUpdate);
		data.SetSoulValueLev(0x105, FALSE);
		Assert::AreEqual(0x105, rec.m_n[USERDATA_SOUL_VALUE_LEV]);	Assert::AreEqual(5, (int)data.GetInfo().ucSoul_value_lev);
		data.SetMaxLifePercent(2000, FALSE);
		Assert::AreEqual(1000, rec.m_n[USERDATA_MAXLIFE_PERCENT]);
		data.SetMaxLifePercent(10, FALSE);
		Assert::AreEqual(125, rec.m_n[USERDATA_MAXLIFE_PERCENT]);
		data.SetExpBallUsage(12, 3, FALSE);
		Assert::AreEqual(123, rec.m_n[USERDATA_EXPBALLUSAGE]);
		data.SetMoneySaved(0x300000002LL, TRUE);
		Assert::IsTrue(rec.m_i64[USERDATA_MONEY_SAVED] == 0x300000002LL);	Assert::AreEqual(2, rec.m_nUpdate);
		data.SetConstitution(44, FALSE);
		Assert::AreEqual(44, rec.m_n[USERDATA_CONSTITUTION]);
		data.SetRecordPos(1002, 300, 400, FALSE);
		Assert::AreEqual(1002, rec.m_n[USERDATA_RECORDMAP_ID]);	Assert::AreEqual(300, rec.m_n[USERDATA_RECORDX]);	Assert::AreEqual(400, rec.m_n[USERDATA_RECORDY]);
		data.SetTaskMask(0x11);
		Assert::AreEqual(0x11, rec.m_n[USERDATA_TASK_MASK]);	Assert::AreEqual(3, rec.m_nUpdate);
		Assert::IsFalse(data.SetElock("0123456789ABCDEF"));
		Assert::IsTrue(data.SetElock("lock1"));
		Assert::AreEqual(std::string("lock1"), std::string(rec.m_szName));	Assert::AreEqual(std::string("elock"), std::string(rec.m_szField));
		Assert::IsTrue(data.SetElock(NULL));
		Assert::AreEqual(std::string(""), std::string(data.GetInfo().szElock));
		rec.m_n[USERDATA_FRIEND_SHARE] = 61;
		Assert::AreEqual(61, data.GetFriendShare());
		data.SetLoginInfo(1711, 0x0100007F, false);
		Assert::AreEqual(1711, data.GetLoginTime());	Assert::AreEqual(0x0100007F, data.GetLoginIp());
		data.SetExtraHatchSize(0x1F2, false);
		Assert::AreEqual(0xF2, rec.m_n[USERDATA_EXTRA_HATCH_SIZE]);	Assert::AreEqual(0xF2, (int)data.GetExtraHatchSize());
		data.SetBusiness(61117, false);
		Assert::AreEqual((DWORD)61117, data.GetBusiness());	Assert::AreEqual((DWORD)61117, data.GetInfo().dwBusiness);
		data.SetType(2, true);
		Assert::AreEqual(2, rec.m_n[USERDATA_TYPE]);
		data.SetRes(NULL);
	}

	TEST_METHOD(LastLoginCarriesTheOnlineHours)
	{
		CUserFakeRecord rec;
		rec.m_n[USERDATA_EMONEY] = 0;	rec.m_n[USERDATA_EMONEY2] = 0;
		CUserDataTest data;
		data.SetRes(&rec);
		Assert::IsTrue(data.Load());
		OBJID idUser = data.GetInfo().id;
		int nKnown = 2 * 3600 + 600;
		AddUserOnlineTime(idUser, &nKnown);
		data.SetLastLogin();
		Assert::AreEqual(2, (int)(data.GetInfo().dwLast_login % 100));
		Assert::AreEqual((int)data.GetInfo().dwLast_login, rec.m_n[USERDATA_LAST_LOGIN]);
		Assert::AreEqual(0, rec.m_nUpdate);
		int* pSecs = QueryUserOnlineTime(idUser);
		Assert::IsNotNull(pSecs);
		Assert::IsTrue(*pSecs >= 2 * 3600 + 600);
		data.SetRes(NULL);
	}
};
