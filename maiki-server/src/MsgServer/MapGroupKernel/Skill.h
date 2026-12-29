#if !defined(MK_SKILL_H)
#define MK_SKILL_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include "MyHeap.h"
#include "T_SingleObjSet2.h"
#include "SkillData.h"

typedef	ISingleObjSet2<CSkillData>		ISkillSet;
typedef	CSingleObjSet2<CSkillData>		CSkillSet;

class CUser;
class IRecordset;

const int	SKILLTYPE_TRAIN_FIRST		= 500;
const int	SKILLTYPE_TRAIN_LAST		= 600;
const int	TRAINSKILL_LEVEL_MAX		= 99;

class CSkill
{
public:
	CSkill(PROCESS_ID idProcess, CUser* pUser);
	virtual ~CSkill();
	virtual void	Release()		{ delete this; }

public:
	bool		LoadInfo			(IRecordset* pRes);
	bool		SendInfo			(CUser* pUser);
	void		SaveInfo			();
	bool		CheckSkillLevel		(OBJID idSkillType, int nLevel);
	bool		UpLevel				(OBJID idSkillType);
	CSkillData*	QueryTrainSkill		(DWORD nData, bool bCreate);
	CSkillData*	QuerySkill			(OBJID idSkillType);
	bool		AddExpSub			(int nExp);
	bool		CheckUpLevel		(bool bSend);
	bool		AddTrainExp			(int nExp);
	bool		ClaimReward			(DWORD nData, int nRewardLev, bool bTest);
	void		ClearReward			(DWORD dwMask);
	int			CalcTrainSkillLev	(int nLev, int nExp);
	bool		CheckTrainLev		(bool bSend);
	bool		IsTrainSkill		(int nType);
	bool		AddExp				(int nType, int nExp);
	OBJID		AwardSkill			(OBJID idSkillType, int nLevel, bool bInsert, bool bSend);
	bool		DropSkill			(OBJID idSkillType, bool bDelete, bool bSend);

	bool		SendInfo			()		{ CHECKF(m_pOwner); return SendInfo(m_pOwner); }

public:
	ISkillSet*		m_setSkill;
	CSkillData*		m_pSkill;
	CTimeOutMS		m_tPart76;
	CTimeOutMS		m_tPart18;
	CTimeOutMS		m_tPart77;
	int				m_nPart75;
	OBJID			m_idPart78;
	PROCESS_ID		m_idProcess;
	CUser*			m_pOwner;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
