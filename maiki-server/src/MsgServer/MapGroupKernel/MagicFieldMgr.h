#if !defined(MK_MAGICFIELDMGR_H)
#define MK_MAGICFIELDMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include "Myheap.h"
#include <map>
#include <vector>

enum { MAGICFIELD_SYN = 201, MAGICFIELD_FAMILY = 202, MAGICFIELD_TEAM = 203, MAGICFIELD_REGION = 204, MAGICFIELD_MAP = 205 };
enum { FIELD_RANGE_NONE = 0, FIELD_RANGE_MAP = 1, FIELD_RANGE_REGION = 2 };
enum { FIELD_OWNER_NONE = 0, FIELD_OWNER_ALL = 1, FIELD_OWNER_SYN = 2, FIELD_OWNER_FAMILY = 3, FIELD_OWNER_TEAM = 4 };

struct MK_MAGICFIELD_INFO
{
	OBJID		idMap;
	OBJID		idField;
	USHORT		usFieldType;
	USHORT		usMagicType;
	int			nPosX;
	int			nPosY;
	OBJID		idOwner;
	int			nLevel;
	int			nSecs;
	int			nPower;
	OBJID		idGroup;
	char		szOwnerName[16];
	char		szGroupName[16];
};

class CFieldConvert
{
public:
	static int		ToRangeType		(int nType);
	static int		IsValidType		(int nType);
	static int		ToOwnerType		(int nType);
};

class CUser;
class IRole;
class CMagicFieldMgr
{
public:
	CMagicFieldMgr();
	virtual ~CMagicFieldMgr();	void	Release()	{ delete this; }

public:
	bool	Create		();
	void	OnTimer		();

protected:
	typedef std::vector<MK_MAGICFIELD_INFO*>		FIELD_SET;
	typedef std::map<OBJID, FIELD_SET>				FIELD_MAP;

public:
	bool	AddField			(OBJID idUser, USHORT usFieldType, USHORT usMagicType, int nSecs, int nPosX, int nPosY, int nPower);
	void	OnUserEnterMap		(CUser* pUser);
	void	DelFieldByUser		(CUser* pOwnerUser, int nReason, IRole* pRole);
	int		GetFieldEffect		(CUser* pUser);

protected:
	bool	CheckAdd			(MK_MAGICFIELD_INFO* pNewInfo);
	bool	CheckAddMapField	(MK_MAGICFIELD_INFO* pNewInfo);
	bool	CheckAddRegionField	(MK_MAGICFIELD_INFO* pNewInfo);
	bool	IsPrior				(MK_MAGICFIELD_INFO* pNewInfo, MK_MAGICFIELD_INFO* pOldInfo);
	bool	InsertField			(FIELD_MAP& mapField, MK_MAGICFIELD_INFO* pInfo);
	bool	InsertSorted		(FIELD_SET& setField, MK_MAGICFIELD_INFO* pInfo);
	void	CollectUserFields	(OBJID idOwner, OBJID idMap, int nReason, FIELD_MAP& mapField, FIELD_SET& setOut);
	void	ClearAll			();
	void	ClearMap			(FIELD_MAP& mapField);
	void	ProcessTimeOutAll	();
	void	DecTimeAll			();
	void	ProcessTimeOut		(FIELD_MAP& mapField);
	void	DecTime				(FIELD_MAP& mapField);
	int		CountUserFields		(OBJID idMap, OBJID idOwner);
	int		CountUserFieldsInMap(FIELD_MAP& mapField, OBJID idMap, OBJID idOwner);
	int		CountOverlap		(MK_MAGICFIELD_INFO* pInfo, bool bAnyType);
	bool	IsOverlap			(MK_MAGICFIELD_INFO* pInfoA, MK_MAGICFIELD_INFO* pInfoB);
	bool	IsInField			(MK_MAGICFIELD_INFO* pInfo, int nPosX, int nPosY);
	void	BroadcastField		(MK_MAGICFIELD_INFO* pInfo, int nAction);
	void	SendFieldsToUser	(CUser* pUser, OBJID idMap);
	void	SendFieldList		(OBJID idMap, FIELD_SET& setField, CUser* pUser, bool bDel);
	bool	ReplaceField		(MK_MAGICFIELD_INFO* pEraseInfo, MK_MAGICFIELD_INFO* pNewInfo);
	void	SumMapFields		(CUser* pUser, int* pNegative, int* pPositive);
	void	SumRegionFields		(CUser* pUser, int* pNegative, int* pPositive);
	bool	IsFieldMember		(CUser* pUser, MK_MAGICFIELD_INFO* pInfo);
	bool	CanCreateField		(CUser* pUser, USHORT usFieldType);

protected:
	FIELD_MAP		m_mapMapField;
	FIELD_MAP		m_mapRegionField;
	CTimeOut		m_tTimer;
	OBJID			m_idNextField;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
