#if !defined(AFX_TASKDETAIL_H__0223CFB9_198C_474D_B3EF_39531B04F1CD__INCLUDED_)
#define AFX_TASKDETAIL_H__0223CFB9_198C_474D_B3EF_39531B04F1CD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#pragma warning(disable:4786)
#include "define.h"
#include <vector>
#include "TaskDetailData.h"
class IDatabase;
class IRole;
class IRecordset;
class CUser;

class CTaskDetail  
{
public:
	CTaskDetail();
	virtual ~CTaskDetail();
	bool	CreateByRes(CUser* pUser, IRecordset* pRes)	{ return Create(pUser, pRes); }
	static CTaskDetail* CreateNew(){return new CTaskDetail;}
	bool	CreateNewTaskDetailData(ST_TASKDETAILDATA * pInfo);
public:
	bool	Create(CUser* pUser, IRecordset* pRes);
	bool	Release()	{delete this; return true;}
public:
	CTaskDetailData* QueryData(OBJID idData);
	CTaskDetailData* QueryData(OBJID idUser,OBJID idTask);
	bool	DeleteData(OBJID idUser,OBJID idTask);

protected:
	typedef std::vector<CTaskDetailData*>	TASKDETAILDATA_SET;
	TASKDETAILDATA_SET	m_setData;

	MYHEAP_DECLARATION(s_heap)
};

#endif
