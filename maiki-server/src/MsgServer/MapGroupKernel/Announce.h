#if !defined(AFX_ANNOUNCE_H__9444E2C3_297A_482E_B31C_43A7B288E0C2__INCLUDED_)
#define AFX_ANNOUNCE_H__9444E2C3_297A_482E_B31C_43A7B288E0C2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#pragma warning(disable:4786)
#include "define.h"
#include <deque>
#include "AnnounceData.h"
class IDatabase; class IRecordset;
class IRole; class CUser;
class CAnnounce
{
public:
	CAnnounce(PROCESS_ID idProcess)  ;
	virtual ~CAnnounce();
public:
	void	Release()						{ delete this; }
	static CAnnounce*	CreateNew(PROCESS_ID idProcess)		{ return new CAnnounce(idProcess); }
    virtual bool Create(IDatabase* pDb);
	virtual bool Create(IRecordset* pRes,OBJID id);

	bool	CreateNewAnnounce(const ST_ANNOUNCE_DATA* pInfo, IDatabase* pDb);
    virtual bool	DeleteAnnounceByObjID(OBJID idAnnounce);
    virtual bool    DeleteAnnounceByUserID(OBJID id, bool isDelete);
	int		GetAnnounceAmount()					{ return m_setData.size(); }
	CAnnounceData*	QueryAnnounceDataByIndex(int nIdx);
	CAnnounceData*	QueryAnnounceDataByID(OBJID idAnnounce);
	CAnnounceData*	QueryAnnounceDataByOwner(OBJID idUser);

public:
	bool	SendAnnounceList(CUser* pUser, UCHAR usType, int nIndexBegin);
	bool	SendAnnounceInfo(CUser* pUser, OBJID idAnnounce);
	bool    SendAnnounceSelf(CUser* pUser );
protected:
	typedef std::deque<CAnnounceData*>	ANNOUNCEDATA_SET;
	ANNOUNCEDATA_SET	m_setData;
	PROCESS_ID	m_idProcess;
};

#endif
