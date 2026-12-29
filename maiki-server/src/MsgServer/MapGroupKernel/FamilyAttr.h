#if !defined(MK_FAMILYATTR_H)
#define MK_FAMILYATTR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "AutoLink.h"
#include "Myheap.h"

enum FAMILYATTRDATA
{
	FAMILYATTRDATA_MIN = -1,
	FAMILYATTRDATA_id = 0,
	FAMILYATTRDATA_family_id,
	FAMILYATTRDATA_rank,
	FAMILYATTRDATA_proffer,
	FAMILYATTRDATA_join_date,
	FAMILYATTRDATA_auto_exercise,
	FAMILYATTRDATA_exp_date,
	FAMILYATTRDATA_MAX,
};
char	szFamilyAttrTable[];
typedef	CGameData<FAMILYATTRDATA, szFamilyAttrTable, szID>	CFamilyAttrData;

class CUser;	class CFamily;
class CFamilyAttr
{
public:
	CFamilyAttr();
	virtual ~CFamilyAttr();
	void	Release()				{ delete this; }
	static CFamilyAttr*	CreateNew	(OBJID idProcess, CUser* pUser);

public:
	bool	Create				();
	CFamily*	QueryFamily		();
	OBJID	GetFamilyID			()	{ return m_pData ? m_pData->GetInt(FAMILYATTRDATA_family_id) : ID_NONE; }
	int		GetInt				(FAMILYATTRDATA idx)	{ return m_pData ? m_pData->GetInt(idx) : 0; }
	bool	HaveFamily			();
	bool	SaveInfo			();
	bool	SyncFamilyInfo		(bool bAnnounce);
	bool	SendInfoToClient	();
	bool	JoinFamily			(OBJID idFamily, int nRank, int nProffer);
	bool	LeaveFamily			(bool bKick, bool bDelRole);
	bool	JoinFamilyAsMate	(OBJID idMember, OBJID idFamily, int nRank, int nProffer);
	bool	MateLeave			(OBJID idMember, bool bKick);
	bool	OnFamilyDismiss		();
	bool	AddInt				(FAMILYATTRDATA idx, int nData, bool bUpdate, bool bSync);
	bool	SetInt				(FAMILYATTRDATA idx, int nData, bool bUpdate, bool bSync);
	bool	GetInfoEx(struct MK_FAMILYATTR_INFO* pInfo);	bool	GetInfo(struct MK_FAMILYATTR_BRIEF* pInfo);	bool	GetMemberInfo(struct MK_FAMILY_MEMBER_INFO* pInfo);
	bool	ChangeFamily(OBJID idFamily, int nRank, int nProffer);	bool	DonateMoney(int nMoney, bool bUpdate, bool bSync);	bool	AddProffer(int nProffer, bool bUpdate, bool bSync);
	bool	SendFamilyInfo		();

protected:
	OBJID				m_idProcess;
	CFamilyAttrData*	m_pData;
	CAutoLink<CUser>	m_pUser;
	CAutoLink<CFamily>	m_pFamily;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
