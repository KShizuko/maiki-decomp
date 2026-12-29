#include "AllMsg.h"
#include "NpcMercenaryMission.h"
#include "MapGroup.h"
#include "Npc.h"
#include "User.h"
#include "DBTblMission.h"
#include "DBTblMissionData.h"
#include "MsgNpcMercenaryMission.h"

MYHEAP_IMPLEMENTATION(CNpcMercenaryMission,s_heap)
CNpcMercenaryMission::CNpcMercenaryMission()		{ m_pDBTblMission = NULL; m_pOwner = NULL; m_idProcess = 0; }
CNpcMercenaryMission::~CNpcMercenaryMission()
{
	SAFE_RELEASE(m_pDBTblMission);
}
bool CNpcMercenaryMission::Create(PROCESS_ID idProcess, CNpc* pOwner)
{
	m_idProcess	= idProcess;
	m_pOwner	= pOwner;
	ASSERT(!m_pDBTblMission);
	m_pDBTblMission	= CDBTblMission::CreateNew();
	IF_NOT(m_pDBTblMission)
		return false;
	IF_NOT(m_pDBTblMission->Create(idProcess, pOwner->GetID()))
	{}
	return true;
}
bool CNpcMercenaryMission::SendMission(CUser* pUser)
{
	IF_NOT(m_pDBTblMission->GetRecordCount() == 1)
		return false;
	CDBTblMissionData* pDBTblMissionData = m_pDBTblMission->GetFirst();
	DWORD data = 0;
	IF_NOT(pDBTblMissionData)
	{
		CMsgNpcMercenaryMission	msg;
		IF_NOT(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_ONE_NOTIFY, &data, sizeof(data)))
			return false;
		pUser->SendMsg(&msg);
		return false;
	}
	data = pDBTblMissionData->GetInt(MISSION_FIELD_MISSION_ID);
	CMsgNpcMercenaryMission	msg;
	IF_NOT(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_ONE_NOTIFY, &data, sizeof(data)))
		return false;
	pUser->SendMsg(&msg);
	return true;
}
struct MISSION_LIST_INFO { int nCount; OBJID idMission[64]; };
#define	CALC_MISSION_LIST_PKG_SIZE(data)	((data).nCount * sizeof(OBJID) + sizeof(int))
bool CNpcMercenaryMission::SendMissionList(CUser* pUser)
{
	IF_NOT(m_pDBTblMission)
		return false;
	CDBTblMissionData* pDBTblMissionData = m_pDBTblMission->GetFirst();
	MISSION_LIST_INFO data;
	memset(data.idMission, 0, sizeof(data.idMission));
	data.nCount	= 0;
	IF_NOT(pDBTblMissionData)
	{
		CMsgNpcMercenaryMission	msg;
		IF_NOT(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_LIST_NOTIFY, &data, CALC_MISSION_LIST_PKG_SIZE(data)))
			return false;
		pUser->SendMsg(&msg);
		return false;
	}
	while(pDBTblMissionData)
	{
		if(!CheckMission(pUser, pDBTblMissionData))
			continue;
		if(data.nCount >= 64)
		{
			CMsgNpcMercenaryMission	msg;
			IF_NOT(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_LIST_NOTIFY, &data, CALC_MISSION_LIST_PKG_SIZE(data)))
				return false;
			pUser->SendMsg(&msg);
			data.nCount	= 0;
		}
		data.idMission[data.nCount]	= pDBTblMissionData->GetInt(MISSION_FIELD_MISSION_ID);
		data.nCount++;
		pDBTblMissionData	= m_pDBTblMission->GetNext();
	}
	if(data.nCount > 0)
	{
		CMsgNpcMercenaryMission	msg;
		IF_NOT(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_LIST_NOTIFY, &data, CALC_MISSION_LIST_PKG_SIZE(data)))
			return false;
		pUser->SendMsg(&msg);
	}
	return true;
}
bool CNpcMercenaryMission::AcceptMission(CUser* pUser, OBJID idMission)		{ return false; }
bool CNpcMercenaryMission::CheckMission(CUser* pUser, CDBTblMissionData* pDBTblMissionData)
{
	DWORD tNow	= (DWORD)::time(NULL);
	if(pUser->GetMercenaryRank() < pDBTblMissionData->GetInt(MISSION_FIELD_REQ_MERCENARY_LEVEL))
		return false;
	if(pDBTblMissionData->GetInt(MISSION_FIELD_STATUS) != 0)
		return false;
	DWORD tBegin	= pDBTblMissionData->GetInt(MISSION_FIELD_BEGIN_TIME);
	DWORD tEnd		= pDBTblMissionData->GetInt(MISSION_FIELD_END_TIME);
	if(tBegin > 0 && tBegin <= tEnd && tNow < tBegin)
		return false;
	if(tEnd > 0 && tBegin <= tEnd && tNow > tEnd)
		return false;
	return true;
}
