#if !defined(MK_EUDEMONOFFICIAL_H)
#define MK_EUDEMONOFFICIAL_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>
#include <map>

class CUser;
class CEudemon;

enum {
	OFFICIALEUD_TYPE_EXP	= 1,
	OFFICIALEUD_TYPE_2,
	OFFICIALEUD_TYPE_3,	OFFICIALEUD_TYPE_4,	OFFICIALEUD_TYPE_5,
	OFFICIALEUD_TYPE_6,
	OFFICIALEUD_TYPE_7,
	OFFICIALEUD_TYPE_8,
	OFFICIALEUD_TYPE_9,
	OFFICIALEUD_TYPE_10,
	OFFICIALEUD_TYPE_11,
	OFFICIALEUD_TYPE_LAST
};
const DWORD	OFFICIALEUD_MASK_ALL		= 0x7FF0;
const int	OFFICIALEUD_SORT_BASE		= 6000060;

struct EUDOFFICIAL_INFO
{
	OBJID	id;
	OBJID	idType;
	OBJID	idOwner;
	DWORD	dwRelationship;
	int		nRebornTimes;
	int		nStar;
	int		nPlunder;
	UCHAR	ucLevel;
	UCHAR	ucMeteLev;
	char	szName[_MAX_NAMESIZE];
};

struct OFFICIALEUD_ATTR
{
	int		nPart33;
	int		nPart43;
	int		nPart32;
	int		nPart21;
	int		nPart3;
	USHORT	usPart4;
	USHORT	usPart44;
	USHORT	usPart15;
	int		nPart16;
	int		nPart45;
	int		nPart46;
	int		nPart50;
	int		nPart14;
	int		nPart48;
	int		nPart47;
	int		nPart39;
	int		nPart49;
	int		nPart52;
	int		nPart51;

	OFFICIALEUD_ATTR()	{ Reset(); }
	void	Reset()		{ nPart21 = nPart3 = nPart32 = nPart43 = nPart33 = 0; usPart15 = usPart44 = usPart4 = 0; nPart46 = nPart45 = nPart16 = 0; nPart39 = nPart47 = nPart48 = nPart14 = 0; nPart51 = nPart52 = nPart49 = nPart50 = 0; }
};

struct OFFICIALEUD_JUMPDATA
{
	USHORT	usType;
	USHORT	usData0;
	USHORT	usBusinessMax;
	USHORT	usRegionMax;
	USHORT	usBusinessJumpCount;
	USHORT	usRegionJumpCount;

	OFFICIALEUD_JUMPDATA()	{ Reset(); }
	void	Reset()		{ usRegionMax = usBusinessMax = usData0 = usType = 0; usRegionJumpCount = usBusinessJumpCount = 0; }
};

class CEudemonOfficial
{
public:
	CEudemonOfficial();
	~CEudemonOfficial();	void Release() { delete this; }
	void	Create(CUser* pOwner);

public:
	bool	SendOfficialList();
	bool	SendEudList(int nOfficial, int nPage);
	bool	Appoint(OBJID idEudemon, int nOfficial);
	bool	DismissAll(OBJID idEudemon);
	void	AddEudemon(CEudemon* pEudemon);
	void	DelEudemon(OBJID idEudemon);
	void	ChangePackage(OBJID idEudemon, OBJID idOwner);
	void	SetEudName(OBJID idEudemon, LPCTSTR szName);
	void	UpdateEudemon(CEudemon* pEudemon);
	void	SetEudStarAndReborn(OBJID idEudemon, int nStar, int nReborn);

	EUDOFFICIAL_INFO*	IsRankEnable(int nType);
	bool	IsOfficialRank(int nType);
	EUDOFFICIAL_INFO*	FindOfficial(OBJID idEudemon);
	int		GetOfficialType(DWORD dwRelationship);
	int		GetOfficialMax();
	int		GetOfficialCount();
	int		GetOfficialBonusTotal();
	int		GetOfficialSortRank(OBJID idEudemon);
	bool	CanJump(int x, int y);
	void	AddJumpCount(bool bSynchro);
	void	ClearRegionJumpCount(bool bSynchro);
	void	ClearBusinessJumpCount(bool bSynchro);
	void	SynchroJumpCount();
	OFFICIALEUD_JUMPDATA*	QueryJumpData()		{ return &m_objJumpData; }

public:
	int		GetPart33()				{ return m_objAttr.nPart33; }
	int		GetDamageReduction()	{ return m_objAttr.nPart43; }
	int		GetDamageAddition()		{ return m_objAttr.nPart32; }
	int		GetPart21()				{ return m_objAttr.nPart21; }
	int		GetPart3()				{ return m_objAttr.nPart3; }
	int		GetPart16()				{ return m_objAttr.nPart16; }
	int		GetPart45()				{ return m_objAttr.nPart45; }
	int		GetPart46()				{ return m_objAttr.nPart46; }
	int		GetPart50()				{ return m_objAttr.nPart50; }
	int		GetPart14()				{ return m_objAttr.nPart14; }
	int		GetPart48()				{ return m_objAttr.nPart48; }
	int		GetPart47()				{ return m_objAttr.nPart47; }
	int		GetPart39()				{ return m_objAttr.nPart39; }
	int		GetPart49()				{ return m_objAttr.nPart49; }
	int		GetPart52()				{ return m_objAttr.nPart52; }
	int		GetPart51()				{ return m_objAttr.nPart51; }
	int		GetPart41()				{ return m_nPart41; }
	int		GetPart42()				{ return m_nPart42; }
	USHORT	GetPart4()				{ return m_objAttr.usPart4; }		USHORT	GetPart44()	{ return m_objAttr.usPart44; }		USHORT	GetPart15()	{ return m_objAttr.usPart15; }
	int		GetOfficialAmount()		{ return m_setOfficial.size(); }

protected:
	bool	CanAppoint(OBJID idEudemon, int nOfficial, int nType, EUDOFFICIAL_INFO* pEudInfo);
	int		GetOfficialTypeIdByEud(OBJID idEudemon);
	EUDOFFICIAL_INFO*	FindEud(OBJID idEudemon);
	int		GetOfficialMask(int nType);
	void	SetEudRelationship(OBJID idEudemon, DWORD dwRelationship);
	void	UpdateEud(EUDOFFICIAL_INFO info);
	OBJID	EraseEud(OBJID idEudemon);
	EUDOFFICIAL_INFO*	FindOfficial2(OBJID idEudemon);
	bool	IsOfficialEudType(OBJID idType);
	void	EraseOfficial(OBJID idEudemon);
	void	AddOfficial(EUDOFFICIAL_INFO* pInfo);
	bool	SaveRelationship(OBJID idEudemon, DWORD dwRelationship);
	int		GetJumpWordSum();
	void	ApplyOfficial(EUDOFFICIAL_INFO* pEudInfo, int nTypeId);
	void	SetOfficialAttr(int nOfficial, int nData0, int nData1, int nData2, int nData3);
	void	ResetOfficialAttr(int nOfficial);
	int		GetOfficialTypeId(int nOfficial, OBJID idType);
	void	RefreshType8(int nOfficial);
	void	RefreshType9(int nOfficial);
	void	RefreshType11(int nOfficial);

protected:
	typedef std::vector<EUDOFFICIAL_INFO>	EUD_SET;
	typedef std::map<OBJID, DWORD>			RELATION_MAP;

	OFFICIALEUD_ATTR		m_objAttr;
	int						m_nPart41;
	int						m_nPart42;
	OFFICIALEUD_JUMPDATA	m_objJumpData;
	EUD_SET					m_setEud;
	EUD_SET					m_setOfficial;
	RELATION_MAP			m_mapRelation;
	CUser*					m_pOwner;
};

#endif
