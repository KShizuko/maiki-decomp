#if !defined(AFX_LIFESKILL_H__INCLUDED_)
#define AFX_LIFESKILL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>

typedef struct
{
	OBJID	idType;
	DWORD	dwActionSort;
	char	szName[_MAX_NAMESIZE];
	DWORD	dwData18;
	DWORD	dwTarget;
	DWORD	dwLevel;
	DWORD	dwData24;
	DWORD	dwData28;
	DWORD	dwData2C;
	DWORD	dwData30;
	DWORD	dwData34;
	DWORD	dwData38;
	DWORD	dwData3C;
	DWORD	dwData40;
	DWORD	dwData44;
	DWORD	dwData48;
	DWORD	dwData4C;
	DWORD	dwData50;
	DWORD	dwData54;
	DWORD	dwData58;
	DWORD	dwData5C;
	DWORD	dwData60;
	char	szDisc[64];
	char	szIntoneEffect[64];
	char	szIntoneSound[_MAX_PATH];
	char	szSenderEffect[64];
	char	szSenderSound[_MAX_PATH];
	DWORD	dwTargetDelay;
	char	szTargetEffect[64];
	char	szTargetSound[_MAX_PATH];
	char	szGroundEffect[64];
	char	szTraceEffect[64];
	DWORD	dwData4F4;
	DWORD	dwData4F8;
	DWORD	dwData4FC;
	DWORD	dwDelay;
}LifeSkillInfo;

typedef std::vector<LifeSkillInfo*> VECTOR_LIFESKILLINFO;

class CLifeSkillData
{
public:
	CLifeSkillData();
	~CLifeSkillData();
	static BOOL GetLifeSkillInfo(OBJID idType, DWORD dwLevel, LifeSkillInfo& info);
private:
	void Create();
	void Destroy();
	static VECTOR_LIFESKILLINFO s_setLifeSkillInfo;
};

class CLifeSkill
{
public:
	CLifeSkill();
	~CLifeSkill();
	virtual OBJID	GetIDType()		{return m_idType;}
	virtual BOOL	TestTarget(DWORD dwMask);
	virtual DWORD	GetCrime()		{return 0;}
	virtual DWORD	GetActionSort()	{return m_infoLifeSkill.dwActionSort;}
	virtual BOOL	GetSlot4()		{return true;}
public:
	OBJID			m_idType;
	char			m_gap8[0x0C];
	DWORD			m_dwExp;
	char			m_gap18[4];
	LifeSkillInfo	m_infoLifeSkill;
public:
	BOOL Create(OBJID idType, DWORD dwLevel, DWORD dwExp);
	static CLifeSkill* CreateNew(OBJID idType, DWORD dwLevel, DWORD dwExp);

	char*	GetName();
	DWORD	GetExp();
	DWORD	GetLevel();
};

typedef std::vector<CLifeSkill*> VECTOR_LIFESKILL;

class CLifeSkillSet
{
public:
	CLifeSkillSet();
	~CLifeSkillSet();
public:
	void		AddLifeSkill(OBJID idType, DWORD dwLevel, DWORD dwExp);
	void		Destroy();
	int			GetLifeSkillAmount();
	CLifeSkill*	GetLifeSkillByIndex(int nIndex);
	CLifeSkill*	GetLifeSkill(OBJID idType);
	void		ClearData20();
	DWORD		GetData14()	{return m_dwData14;}
	void		EmptyCall(DWORD dwData, OBJID idRole);
private:
	VECTOR_LIFESKILL	m_setLifeSkill;
	DWORD				m_dwData10;
	DWORD				m_dwData14;
	DWORD				m_dwData18;
	DWORD				m_dwData1C;
	DWORD				m_dwData20;
};

#endif
