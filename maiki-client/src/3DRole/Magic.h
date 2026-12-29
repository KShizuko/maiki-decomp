#if !defined(AFX_MAGIC_H__9CC51658_212A_4D02_BD47_A2FA5B3378C3__INCLUDED_)
#define AFX_MAGIC_H__9CC51658_212A_4D02_BD47_A2FA5B3378C3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MagicData.h" 

class CMagic
{
public:
	CMagic();
	virtual OBJID GetIDType();
	virtual BOOL  TestTarget(DWORD dwMask);
	virtual DWORD GetCrime();
	virtual DWORD GetActionSort();
	virtual BOOL  GetSlot4();
	virtual ~CMagic();
private:
	BOOL m_bEnable;
	DWORD m_dwLastUse;
	DWORD m_dwData0C;
	USHORT m_usCoolDown;
public:
	DWORD m_dwExp;
	OBJID m_idOwner;
	MagicTypeInfo m_infoMagicType;
	static CMagicData s_objMagicData;
	DWORD m_dwTimeBegin;
private:
	DWORD m_dwCountDown;
	DWORD m_dwCountDownBegin;
public:
	BOOL Create(OBJID idType, DWORD dwLevel, DWORD dwExp);
	static CMagic* CreateNew(OBJID idType, DWORD dwLevel, DWORD dwExp);

	char* GetName();
	char* GetDescribe();
	DWORD GetExp();
	DWORD GetNextLevelExp();
	DWORD GetLevel();
	
	void  SetLastUse(DWORD dwTime);
	DWORD GetLastUse();
	void  SetCoolDown(USHORT usCoolDown);
	USHORT GetCoolDown();
	DWORD GetWeaponRequired	(void) { return m_infoMagicType.dwWeaponSubType; }	
	DWORD GetPower	(void) { return m_infoMagicType.dwPower; }
	BOOL  IsTransformMagic();
	BOOL  IsEnable(){return m_bEnable;}
	BOOL  Process();
	BOOL  PetMagicProcess();
	BOOL  HeroMagicProcess();
	void  StartBusy(){m_dwTimeBegin = ::TimeGet();}
	DWORD TestFlags(DWORD dwMask);
	DWORD GetData0C() {return m_dwData0C;}
	void  SetData0C(DWORD dwData) {m_dwData0C = dwData;}
	DWORD GetData5A8();
	BOOL  IsCountDown();
	void  SetCountDown(DWORD dwTime);
	DWORD GetCountDown();
	DWORD GetCountDownBegin();
	void  GetCountDownLeft(DWORD& dwMinute, DWORD& dwSecond);
};

#include <vector>
using namespace std;
typedef vector<CMagic* > VECTOR_MAGIC;
#endif
