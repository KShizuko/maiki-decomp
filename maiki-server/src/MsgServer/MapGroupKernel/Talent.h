#if !defined(MK_TALENT_H)
#define MK_TALENT_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "MyHeap.h"
#include "MyArray.h"
#include <map>

class CUser;
class CEudemon;
class CTalentSub;
struct StatusInfoStruct;

const int	TALENT_AMOUNT		= 5;
const int	TALENTSTATUS_NONE	= 0x100;
const int	TALENTSORT_BEST		= 190;

struct TALENT_INFO
{
	OBJID		idType;
	int			nSort;
	int			nPower;
};

struct TALENT_EFFECT
{
	int			nPower;
	int			nMulti;
	int			nMode;
};

class CTalent
{
public:
	CTalent()				{ m_pOwner = NULL; m_pEudemon = NULL; m_idProcess = ID_NONE; }
	virtual ~CTalent()		{ Part86(); ClearTalentSub(); }
	virtual void	Release()		{ delete this; }

public:
	bool		Create				(PROCESS_ID idProcess, CUser* pUser, CEudemon* pEudemon);
	bool		AttachAllStatus		();
	bool		RefreshAllStatus	();
	bool		HasTalent			(OBJID idType, CEudemon* pEudemon);
	bool		CanTalentWork		(OBJID idType, CEudemon* pEudemon);
	int			TalentToStatus		(OBJID idType);
	bool		AttachTalentStatus	(OBJID idType);
	bool		RefreshTalentStatus	(OBJID idType);
	bool		GetTalentStatusInfo	(OBJID idType, StatusInfoStruct* pInfo);
	bool		UseTalent			(OBJID idType, DWORD dwData1, DWORD dwData2, DWORD dwData3);
	CTalentSub*	CreateTalentSub		();	bool		AddTalentSub		(OBJID idType, CTalentSub* pSub);	CTalentSub*	QueryTalentSub		(OBJID idType);
	bool		ClearTalentSub		();
	bool		Part86			();
	void		OnTimer				(DWORD dwTimeNow);
	bool		ForgetTalent		(OBJID idType);
	TALENT_INFO*	FindTalentInfo	(OBJID idType);
	void		ClearTalentInfo		(OBJID idType)	{ TALENT_INFO* pInfo = FindTalentInfo(idType); if(pInfo) { pInfo->idType = ID_NONE; pInfo->nSort = 0; pInfo->nPower = 0; } }
	TALENT_INFO*	GetTalentInfoBySort	(int nSort);
	TALENT_INFO*	GetTalentInfo		(int nIndex);
	void		SetTalent			(int nIndex, OBJID idType);

protected:
	CUser*			m_pOwner;
	CEudemon*		m_pEudemon;
	PROCESS_ID		m_idProcess;
	typedef std::map<OBJID, CTalentSub*>	TALENTSUB_MAP;
	TALENTSUB_MAP	m_mapTalentSub;
	typedef std::map<int, TALENT_EFFECT>	EFFECT_MAP;
	EFFECT_MAP		m_mapEffect;
	CMyArray<TALENT_INFO, TALENT_AMOUNT>	m_setInfo;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
