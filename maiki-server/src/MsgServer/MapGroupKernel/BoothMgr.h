#if !defined(MK_BOOTHMGR_H)
#define MK_BOOTHMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "Myheap.h"
#include <map>
#include <vector>

class CUser;

enum { BOOTH_STATUS_NONE = 0, NPC_OWNER_PERSON = 1, NPC_OWNER_SYN = 2 };

struct MK_BOOTH_ENTRY
{
	OBJID	id;
	BYTE	btFlags;
};

class CBoothOwnerInfo
{
public:
	CBoothOwnerInfo(BYTE btOwnerType, OBJID idOwner);
	virtual ~CBoothOwnerInfo();
	void	Release()		{ delete this; }
	MK_BOOTH_ENTRY*	Add(OBJID idNpc, BYTE btStatus);
	bool	Del(OBJID idNpc, BYTE btStatus, MK_BOOTH_ENTRY* pOut);
	bool	Clear();
	MK_BOOTH_ENTRY*	Find(OBJID idNpc);
	int		GetAmount()		{ return m_setEntry.size(); }
	void	SendInfo(CUser* pTarget);

protected:
	OBJID				m_idOwner;
	BYTE				m_btOwnerType;
	typedef std::vector<MK_BOOTH_ENTRY>		ENTRY_SET;
	ENTRY_SET			m_setEntry;
};

class CBoothMgr
{
public:
	CBoothMgr();
	virtual ~CBoothMgr();	void	Release()	{ delete this; }
	static CBoothMgr*	CreateNew()		{ return new CBoothMgr; }
	bool	AddBooth(int nOwnerType, OBJID idOwner, OBJID idNpc, BYTE btBoothStatus);	bool	SetOwnerFlag(int nOwnerType, OBJID idOwner, OBJID idNpc, BYTE btBoothStatus);	bool	ClrOwnerFlag(int nOwnerType, OBJID idOwner, OBJID idNpc, BYTE btBoothStatus);		void	DelSynBooth(OBJID idSyn);
	void	LeaveSyn(class CUser* pUser, OBJID idSyn);
	void	SendBoothInfo(CUser* pUser);

protected:
	MK_BOOTH_ENTRY*		AddUserEntry(OBJID idUser, OBJID idNpc, BYTE btStatus);
	bool				DelUserEntry(OBJID idUser, OBJID idNpc, BYTE btStatus, MK_BOOTH_ENTRY* pOut);
	MK_BOOTH_ENTRY*		AddSynEntry(OBJID idSyn, OBJID idNpc, BYTE btStatus);
	bool				DelSynEntry(OBJID idSyn, OBJID idNpc, BYTE btStatus, MK_BOOTH_ENTRY* pOut);
	CBoothOwnerInfo*	QueryUserInfo(OBJID idUser);
	CBoothOwnerInfo*	QuerySynInfo(OBJID idSyn);
	void				ReleaseAll();

protected:
	typedef std::map<OBJID, CBoothOwnerInfo*>	OWNER_SET;
	OWNER_SET		m_setUser;
	OWNER_SET		m_setSyn;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
